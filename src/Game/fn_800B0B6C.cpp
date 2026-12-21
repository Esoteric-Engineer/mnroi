// The entity class: static initializer, accessors and virtuals (docs/entity.md row 2).

typedef unsigned char u8;

struct Vector;
struct Entity;

struct Row {
    int w[4];
};

struct Entity {
    u8 kind;
    u8 moveType;
    void *world; // +0x04
    int listId;
    Entity *listNext;
    Entity *listPrev;
    void *sector; // +0x14
    Entity *sectorNext;
    Entity *sectorPrev;
    Entity *pendingNext; // +0x20
    void *handle;
    int timer; // +0x28
    unsigned int thingFlags;
    unsigned int renderFlags;
    char pad34[0xC];
    int collideType; // +0x40
    float radius;
    float proxRadius;
    float height;
    char pad50[0x28];
    Row mtx[4]; // +0x78
    char padB8[0xB4];
    char *tuning; // +0x16C
    int tuningSlot;
    char pad174[4];
    unsigned int physFlags; // +0x178
    unsigned int physFlags2;
    void *body; // +0x180
    float f184;
};

extern int lbl_805528F0[];
extern int lbl_80593BE8[];

inline int sn_return_decl(int a) { return a; } // no function-end pair (prodg.md)

extern "C" {

void List_Init(void *list, int capacity, float grow);
void List_Destroy(void *list, int flags);
void Matrix_Copy(void *dst, void *src);
void fn_8043432C(void *a, void *b);
void Vector_Set(Vector *v, float x, float y, float z);
unsigned int Clock_GetGameMs(void *clock);
float fn_80433D20(char *record, int id, int slot);
int fn_80433D70(char *record, int id, int slot);
int fn_800AF774(Entity *self, int list);

void fn_800B0B6C(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            List_Init(lbl_805528F0, 0x40, 1.0f);
        } else {
            List_Destroy(lbl_805528F0, 2);
        }
    }
}

// 0x8048BA54-0x8048BA68: inline functions' pools no code reads
__asm__(".section .rodata\n\t.float 1.0\n\t.float 1.0\n\t.float 1.0\n\t.float 0.0\n\t.float 1.0\n\t.text");

int fn_800B0BEC(register Entity *self)
{
    return self->kind;
}

int fn_800B0C1C(register Entity *self)
{
    return self->kind == 7;
}

int fn_800B0C58(register Entity *self)
{
    return self->kind == 0 || fn_800B0C1C(self);
}

int fn_800B0CC0(register Entity *self)
{
    return self->kind == 2;
}

int fn_800B0CFC(register Entity *self)
{
    return self->kind == 16 || fn_800B0CC0(self);
}

int fn_800B0D64(register Entity *self)
{
    return self->kind == 3;
}

int fn_800B0DA0(register Entity *self)
{
    return self->kind == 4;
}

int fn_800B0DDC(register Entity *self)
{
    return self->kind == 8;
}

int fn_800B0E18(register Entity *self)
{
    return self->kind == 12;
}

int fn_800B0E54(register Entity *self)
{
    return self->kind == 15 || fn_800B0C58(self) || fn_800B0CC0(self) || fn_800B0DA0(self) || fn_800B0DDC(self) || fn_800B0E18(self);
}

int fn_800B0F0C(register Entity *self)
{
    return self->kind == 14 || fn_800B0E54(self) || fn_800B0D64(self);
}

int fn_800B0F88(register Entity *self)
{
    return self->thingFlags & 0x80;
}

int fn_800B0FB8(register Entity *self)
{
    return self->thingFlags & 0x8;
}

int fn_800B0FE8(register Entity *self)
{
    return self->thingFlags & 0x400;
}

int fn_800B1018(register Entity *self)
{
    return self->thingFlags & 0x2000;
}

int fn_800B1048(register Entity *self)
{
    return self->thingFlags & 0x4000;
}

int fn_800B1078(register Entity *self)
{
    return self->thingFlags & 0x1000000;
}

int fn_800B10A8(register Entity *self)
{
    return self->thingFlags & 0x10000;
}

int fn_800B10D8(register Entity *self)
{
    return self->thingFlags & 0x2000000;
}

int fn_800B1108(register Entity *self)
{
    return self->thingFlags & 0x4000000;
}

int fn_800B1138(register Entity *self)
{
    return self->thingFlags & 0x20000;
}

int fn_800B1168(register Entity *self)
{
    return self->thingFlags & 0x40000;
}

int fn_800B1198(register Entity *self)
{
    return self->thingFlags & 0x80000;
}

int fn_800B11C8(register Entity *self)
{
    return self->thingFlags & 0x800000;
}

int fn_800B11F8(register Entity *self)
{
    return self->thingFlags & 0x40000000;
}

int fn_800B1228(register Entity *self)
{
    return self->thingFlags & 0x400000;
}

int fn_800B1258(register Entity *self)
{
    return self->thingFlags & 0x40;
}

int fn_800B1288(register Entity *self)
{
    return self->renderFlags & 0x4000;
}

int fn_800B12B8(register Entity *self)
{
    return self->renderFlags & 0x2000000;
}

int fn_800B12E8(register Entity *self)
{
    return self->renderFlags & 0x1000000;
}

int fn_800B1318(register Entity *self)
{
    return self->collideType;
}

int fn_800B1344(register Entity *self)
{
    return self->collideType == 8 || self->collideType == 9 || self->collideType == 10 || self->collideType == 11;
}

int fn_800B13A8(register Entity *self)
{
    return self->thingFlags & 0x200;
}

void *fn_800B13D8(register Entity *self)
{
    if (self)
        return self->handle;
    else
        return 0;
}

void fn_800B1418(register Entity *self)
{
}

void fn_800B1438(register Entity *self)
{
}

void fn_800B1458(register Entity *self)
{
}

void *fn_800B1478(register void *self)
{
    return self;
}

void *fn_800B14A0(register void *self)
{
    return self;
}

void *fn_800B14C8(register void *self)
{
    return self;
}

void *fn_800B14F0(register void *self)
{
    return self;
}

void *fn_800B1518(register void *self)
{
    return self;
}

void *fn_800B1540(register void *self)
{
    return self;
}

void *fn_800B1568(register void *self)
{
    return self;
}

void *fn_800B1590(register void *self)
{
    return self;
}

void *fn_800B15B8(register void *self)
{
    return self;
}

void fn_800B15E0(register Entity *self, register void *mtx)
{
    Matrix_Copy(&self->mtx, mtx);
}

void fn_800B1624(register Entity *self, register void *mtx)
{
    Matrix_Copy(mtx, &self->mtx);
}

void *fn_800B1668(register Entity *self)
{
    return &self->mtx;
}

void fn_800B1694(register Entity *self, register void *mtx)
{
    fn_8043432C(&self->mtx, mtx);
}

void fn_800B16D8(register Entity *self, register Row *out)
{
    *out = self->mtx[3];
}

void *fn_800B1724(register Entity *self)
{
    return &self->mtx[3];
}

void *fn_800B1750(register Entity *self)
{
    return &self->mtx[1];
}

void *fn_800B177C(register Entity *self)
{
    return &self->mtx[2];
}

void *fn_800B17A8(register Entity *self)
{
    return &self->mtx;
}

void *fn_800B17D4(register Entity *self)
{
    return &self->mtx[3];
}

void *fn_800B1800(register Entity *self)
{
    return &self->mtx[3];
}

Entity *fn_800B182C(register Entity *self)
{
    return self->pendingNext;
}

char *fn_800B1858(register Entity *self)
{
    return self->tuning;
}

float fn_800B1884(register Entity *self, register int id)
{
    if (self->tuning == 0)
        return 0.0f;
    return fn_80433D20(self->tuning, id, self->tuningSlot);
}

int fn_800B18EC(register Entity *self, register int id)
{
    if (self->tuning == 0)
        return 0;
    return fn_80433D70(self->tuning, id, self->tuningSlot);
}

void fn_800B1950(register Entity *self, register int slot)
{
    self->tuningSlot = slot;
}

int fn_800B1978(register Entity *self)
{
    return self->renderFlags & 0x8;
}

int fn_800B19A8(register Entity *self)
{
    return self->renderFlags & 0x10;
}

int fn_800B19D8(register Entity *self)
{
    return self->renderFlags & 0x2;
}

int fn_800B1A08(register Entity *self)
{
    return self->renderFlags & 0x1000;
}

int fn_800B1A38(register Entity *self)
{
    return self->renderFlags & 0x40;
}

int fn_800B1A68(register Entity *self)
{
    return self->renderFlags & 0x200000;
}

void *fn_800B1A98(register Entity *self)
{
    return self->world;
}

Entity *fn_800B1AC4(register Entity *self)
{
    return self->listNext;
}

void fn_800B1AF0(register Entity *self, register int list)
{
    self->listId = list;
}

int fn_800B1B18(register Entity *self)
{
    return 0;
}

int fn_800B1B40(register Entity *self)
{
    return 0;
}

void fn_800B1B68(register Entity *self)
{
}

float fn_800B1B88(register Entity *self, register int a1, register float f1, register int a2, register int a3)
{
    return 3.4028235e38f;
}

int fn_800B1BC4(register Entity *self)
{
    return self->listId;
}

int fn_800B1BF0(register Entity *self)
{
    return fn_800AF774(self, 1);
}

int fn_800B1C38(register Entity *self)
{
    return fn_800AF774(self, 2);
}

int fn_800B1C80(register Entity *self)
{
    return fn_800AF774(self, 3);
}

void *fn_800B1CC8(register Entity *self)
{
    return self->sector;
}

Entity *fn_800B1CF4(register Entity *self)
{
    return self->sectorNext;
}

void fn_800B1D20(register Entity *self)
{
    self->moveType = 0;
}

int fn_800B1D48(register Entity *self)
{
    return self->moveType;
}

int fn_800B1D78(register Entity *self)
{
    return self->moveType == 0;
}

int fn_800B1DB4(register Entity *self)
{
    return self->moveType == 2;
}

int fn_800B1DF0(register Entity *self)
{
    return 0;
}

int fn_800B1E18(register Entity *self, register void *mtx)
{
    Matrix_Copy(mtx, &self->mtx);
    return 1;
}

void fn_800B1E64(register Entity *self, register Vector *a, register Vector *b)
{
    if (a)
        Vector_Set(a, 0.0f, 255.0f, 0.0f);
    if (b)
        Vector_Set(b, 0.0f, 255.0f, 0.0f);
}

int fn_800B1EEC(register Entity *self)
{
    return 0;
}

void fn_800B1F14(register Entity *self)
{
}

void fn_800B1F34(register Entity *self)
{
}

int fn_800B1F54(register Entity *self)
{
    return self->timer;
}

void fn_800B1F80(register Entity *self)
{
    self->timer = 0;
}

void fn_800B1FA8(register Entity *self, register int ms)
{
    self->timer = Clock_GetGameMs(lbl_80593BE8) + ms;
    fn_800B1BF0(self);
}

void fn_800B1FFC(register Entity *self, register int a1, register int a2)
{
}

int fn_800B2024(register Entity *self)
{
    return self->physFlags & 0x400;
}

int fn_800B2054(register Entity *self)
{
    return self->physFlags & 0x20000;
}

int fn_800B2084(register Entity *self)
{
    return self->physFlags & 0x40000;
}

int fn_800B20B4(register Entity *self)
{
    return self->physFlags & 0x2000000;
}

int fn_800B20E4(register Entity *self)
{
    return self->physFlags & 0x80000000;
}

int fn_800B2114(register Entity *self)
{
    return self->physFlags & 0x40000000;
}

int fn_800B2144(register Entity *self)
{
    return self->physFlags & 0x1;
}

int fn_800B2174(register Entity *self)
{
    return self->physFlags & 0x40;
}

int fn_800B21A4(register Entity *self)
{
    return self->physFlags & 0x10000000;
}

int fn_800B21D4(register Entity *self)
{
    return self->physFlags & 0x20000000;
}

int fn_800B2204(register Entity *self)
{
    return self->physFlags2 & 0x1;
}

int fn_800B2234(register Entity *self)
{
    return self->physFlags2 & 0x2;
}

int fn_800B2264(register Entity *self)
{
    return self->physFlags2 & 0x4;
}

int fn_800B2294(register Entity *self)
{
    return self->physFlags2 & 0x8;
}

int fn_800B22C4(register Entity *self)
{
    return self->physFlags2 & 0x10;
}

int fn_800B22F4(register Entity *self)
{
    return self->physFlags2 & 0x40;
}

int fn_800B2324(register Entity *self)
{
    return self->physFlags2 & 0x80 || fn_800B1228(self);
}

int fn_800B238C(register Entity *self)
{
    return self->physFlags2 & 0x100;
}

int fn_800B23BC(register Entity *self)
{
    return self->physFlags2 & 0x8200;
}

int fn_800B23EC(register Entity *self)
{
    return self->physFlags2 & 0x8000;
}

int fn_800B241C(register Entity *self)
{
    return self->physFlags2 & 0x400;
}

int fn_800B244C(register Entity *self)
{
    return self->physFlags2 & 0x1000;
}

int fn_800B247C(register Entity *self)
{
    return self->physFlags2 & 0x2000;
}

void *fn_800B24AC(register Entity *self)
{
    return self->body;
}

float fn_800B24D8(register Entity *self)
{
    return self->f184;
}

void *fn_800B2504(register Entity *self)
{
    return fn_800B24AC(self);
}

void fn_800B2548(register Entity *self, register int on)
{
    if (on)
        self->physFlags2 |= 0x2000;
    else
        self->physFlags2 |= 0x2000;
}

void fn_800B2590(register Entity *self, register int on)
{
    if (on)
        self->physFlags2 |= 0x800;
    else
        self->physFlags2 &= ~0x800;
}

void fn_800B25D8(register Entity *self, register int a1, register int a2)
{
}

void fn_800B2600(register Entity *self)
{
}

float fn_800B2620(register Entity *self)
{
    if (self->height != 0.0f)
        return self->height;
    else
        return self->radius;
}

inline void sn_label_decl() { clear:; } // the pair on this one only

float fn_800B2670(register Entity *self)
{
    return self->radius;
}

inline int sn_return_decl2(int a) { return a; }

void fn_800B26A4(void)
{
    fn_800B0B6C(1, 65535);
}

void fn_800B26E0(void)
{
    fn_800B0B6C(0, 65535);
}

}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800B26A4;
static void (*const sDtorEntry)(void) __attribute__((section(".dtors"))) = fn_800B26E0;
