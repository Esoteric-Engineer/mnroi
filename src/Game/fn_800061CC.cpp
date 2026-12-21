// HUD overlays: fills the overlay records (both players' template names, without plr_/plr_alt, in 3 and 4) and packs each record's ovr_<name><lang> image into its overlay texture; see docs/versus.md section 4.4.

inline int sn_return_decl(int a) { return a; }

class Hud
{
public:
    char pad[0x340];
    char res[0x418C - 0x340]; // +0x340 image bank
    int versus;               // +0x418C
};

struct Vec2
{
    float x;
    float y;
};

struct OverlayInfo
{
    signed char modes; // +0x0, ANDed with both mode masks
    const char *name;  // +0x4 overlay texture
    char buf[0x50];    // +0x8 image name, without ovr_ and the language
    Vec2 offset;       // +0x58
    Vec2 uv0;          // +0x60
    Vec2 uv1;          // +0x68
    float width;       // +0x70
    float height;      // +0x74
};

struct Image;

struct List
{
    char pad[0x28];
};

struct PadState
{
    char pad[0x7E];
    unsigned short buttons; // +0x7E
};

extern "C" {
char *strcpy(char *dst, const char *src);
char *strstr(const char *s, const char *find);
char *fn_80131060(int player);
void Str_ToLower(char *name);
void fn_80006450(Hud *self, const char *name);
int strcmp(const char *a, const char *b);
int sprintf(char *buf, const char *fmt, ...);
int fn_802CD41C(void *image, int x, int y, int level);
void fn_802CD5D8(void *image, int x, int y, int level, int color);
int Loc_Instance();
char *fn_8012EB48(int lang);
Image *fn_80017FB0(void *res, const char *name);
int Image_GetWidth(void *image);
int Image_GetHeight(void *image);
int fn_80426BA4(void *image);
int fn_80426BF4(void *image);
void Vec2_Set(Vec2 *v, float x, float y);
int fn_801308C0();
int fn_8013156C();
void *Hashtable_Create(int capacity, const char *name);
void Hashtable_AddInt(void *registry, void *key, void *value);
void *Hashtable_FindInt(void *registry, void *key);
void Hashtable_Destroy(void *registry, int a);
void List_Init(List *list, int capacity, float grow);
void List_Destroy(List *list, int flags);
int List_Count(List *list);
Image *List_Get(List *list, int i);
void List_Add(List *list, void *item);
void List_Remove(List *list, void *item);
}

extern OverlayInfo lbl_8050F820[13];
extern char *lbl_804BFA00[];
extern char lbl_8057E430[];
extern const int lbl_8066FB70;

extern "C" void fn_800061CC(register Hud *self)
{
    int i;
    char *name0;
    char *name1;

    for (i = 0; i <= 12; i++) {
        strcpy(lbl_8050F820[i].buf, lbl_8050F820[i].name);
    }
    name0 = fn_80131060(0);
    name1 = fn_80131060(1);
    if (strstr(name0, "plr_alt")) {
        name0 += 7;
    } else {
        name0 += 4;
    }
    if (strstr(name1, "plr_alt")) {
        name1 += 7;
    } else {
        name1 += 4;
    }
    strcpy(lbl_8050F820[3].buf, name0);
    strcpy(lbl_8050F820[4].buf, name1);
    Str_ToLower(lbl_8050F820[3].buf);
    Str_ToLower(lbl_8050F820[4].buf);
    fn_80006450(self, "overlay1");
    if (self->versus) {
        fn_80006450(self, "overlay2");
    }
}

// Copies a w x h block of pixels from src (sx, sy) to dst (dx, dy).
extern "C" void fn_8000634C(void *dst, void *src, int dx, int dy, int sx, int sy, int w, int h)
{
    int x;
    int y;

    for (x = 0; x < w; x++) {
        for (y = 0; y < h; y++) {
            fn_802CD5D8(dst, dx + x, dy + y, 0, fn_802CD41C(src, sx + x, sy + y, 0));
        }
    }
}

// Packs the images of the overlay records that use `name` and match the mode into that texture, in rows,
// widest first, 2 pixels apart, and records each one's place and size in its record.
extern "C" void fn_80006450(register Hud *self, const char *name)
{
    register int unused = 2;
    int lang = Loc_Instance();
    const char *suffix = fn_8012EB48(lang);
    void *dst = fn_80017FB0(self->res, name);
    if (dst == 0) {
        return;
    }
    float w = Image_GetWidth(dst);
    float h = Image_GetHeight(dst);
    int xoff = (((PadState *)lbl_8057E430)->buttons & 4) ? lbl_8066FB70 / 2 : 0;
    void *reg = Hashtable_Create(13, "SOverlayInfo");
    char buf[0x50];
    List list;
    List_Init(&list, 13, 1.0f);
    const int mode = self->versus ? (fn_801308C0() ? 4 : 2) : 1;
    const int mode2 = self->versus ? (fn_8013156C() ? 8 : 16) : -1;
    int i;
    for (i = 0; i <= 12; i++) {
        if (strcmp(lbl_804BFA00[i], name) == 0 && (lbl_8050F820[i].modes & mode) && (lbl_8050F820[i].modes & mode2)) {
            sprintf(buf, "ovr_%s%s", lbl_8050F820[i].buf, suffix);
            Image *image = fn_80017FB0(self->res, buf);
            if (image) {
                List_Add(&list, image);
                Hashtable_AddInt(reg, image, &lbl_8050F820[i]);
            }
        }
    }
    OverlayInfo *info = 0;
    int y = 0;
    while (List_Count(&list) > 0) {
        int x = 0;
        int n = List_Count(&list);
        void *best = List_Get(&list, 0);
        int j;
        for (j = 1; j < n; j++) {
            void *e = List_Get(&list, j);
            if (Image_GetWidth(e) > Image_GetWidth(best)) {
                best = e;
            }
        }
        fn_8000634C(dst, best, x, y, 0, 0, Image_GetWidth(best), Image_GetHeight(best));
        info = (OverlayInfo *)Hashtable_FindInt(reg, best);
        info->width = Image_GetWidth(best);
        info->height = Image_GetHeight(best);
        Vec2_Set(&info->offset, fn_80426BA4(best) + xoff, fn_80426BF4(best));
        Vec2_Set(&info->uv0, x / w, y / h);
        Vec2_Set(&info->uv1, (Image_GetWidth(best) + x) / w, (Image_GetHeight(best) + y) / h);
        x += Image_GetWidth(best) + 2;
        List_Remove(&list, best);
        int rowHeight = Image_GetHeight(best);
        int more = 1;
        while (more) {
            void *fit = 0;
            n = List_Count(&list);
            int k;
            for (k = 0; k < n; k++) {
                void *e = List_Get(&list, k);
                if (Image_GetWidth(e) <= Image_GetWidth(dst) - x && (fit == 0 || Image_GetWidth(e) > Image_GetWidth(fit))) {
                    fit = e;
                }
            }
            if (fit) {
                fn_8000634C(dst, fit, x, y, 0, 0, Image_GetWidth(fit), Image_GetHeight(fit));
                info = (OverlayInfo *)Hashtable_FindInt(reg, fit);
                info->width = Image_GetWidth(fit);
                info->height = Image_GetHeight(fit);
                Vec2_Set(&info->offset, fn_80426BA4(fit) + xoff, fn_80426BF4(fit));
                Vec2_Set(&info->uv0, x / w, y / h);
                Vec2_Set(&info->uv1, (Image_GetWidth(fit) + x) / w, (Image_GetHeight(fit) + y) / h);
                x += Image_GetWidth(fit) + 2;
                if (Image_GetHeight(fit) > rowHeight) {
                    rowHeight = Image_GetHeight(fit);
                }
                List_Remove(&list, fit);
                more = 1;
            } else {
                more = 0;
            }
        }
        y += rowHeight + 2;
    }
    Hashtable_Destroy(reg, 0);
    List_Destroy(&list, 2);
}

// Read by fn_80007168 (unmatched); defined here so the .rodata claim ends 8-aligned.
extern const float lbl_80482C0C __attribute__((section(".rodata"))) = 30.0f;
