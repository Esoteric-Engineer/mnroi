// Game:World file: loads a world and its sectors, runs its per-frame passes and frees it (docs/controller.md row 2).

// The end of the previous file's .rodata; the claim starts 8-aligned.
__asm__(".section .rodata\n\t.long 0\n\t.text");

#define ALIGN32(x) (((x) + 31) & ~31)

struct Shader;
struct EnvMap;

struct World { // 0x170 bytes
    int f0;
    unsigned int f4; // bytes allocated
    unsigned int f8; // shaders
    unsigned int fC; // sectors
    char pad10[0xC];
    unsigned short f1C; // environment maps
    unsigned short f1E;
    int f20;
    int f24;
    int f28;
    int f2C;
    char f30[0x80]; // +0x30, path
    char fB0[0x60]; // +0xB0
    char f110[0x10]; // +0x110
    void *f120; // +0x120
    void *f124; // +0x124
    Shader **f128; // +0x128
    char pad12C[0x1C];
    EnvMap **f148; // +0x148
    char pad14C[0x24];
};

class GameFlow
{
public:
    void SetLoadProgress(float progress, int redraw);
    char pad[0x300]; // size is a placeholder; > 8 keeps the instance out of .sdata
};

extern "C" {
char *strncpy(char *dst, const char *src, unsigned n);
void *memset(void *dst, int c, unsigned n);
void *Mem_AllocEx(unsigned size, const char *tag, int line, int align, int a, int b);
void *Mem_AllocVM(unsigned size, const char *tag, int line);
void Path_SetExt(char *path, const char *ext);
void *stdFile_OpenByType(const char *path, const char *mode, int flags);
int stdFile_Read(void *dst, int size, int count, void *file);
void stdFile_Close(void *file);
void fn_801A953C(void *file);
void fn_801A9564(int a);
void fn_801B41B4(char *dst, int n, const char *src);
void fn_80432D50(void *p, float a);
Shader *fn_80234628(char *name, int flags);
EnvMap *fn_80232A20(char *name, int a, int b, int c, int d);
int fn_800B3B1C(World *self, void *file);
int fn_801A6E90(World *self, void *file, int a);
void fn_80089AF4(void *file);
void fn_8006185C(World *self);
void fn_80089A64(World *self, void *file, int a);
void fn_800B2E14(World *self, void *file);
int fn_800B3D1C(World *self);
void *fn_8042FA34();
void fn_80445D04(void *self, int a, const char *s);
void fn_80432A38(void *self, World *world);
int fn_800B2FA0(World *self, char *path);
}

extern GameFlow lbl_80552920;
extern char lbl_8052F060[]; // the level object
extern int lbl_8066B9FC;
extern int lbl_8066D61C;
extern int lbl_8066C600;

extern "C" World *fn_800B271C(char *path, int flags)
{
    void *file;
    World *world;
    int version;
    unsigned int i;
    int magic;
    char name[0x200];
    char item[0x20];

    strncpy(name, path, 0x200);
    name[0x1FF] = 0;
    world = (World *)Mem_AllocEx(sizeof(World), "Game:World", 0x84, 2, 0x10, 0);
    if (!world) {
        goto alloc_error;
    }
    world->f4 = sizeof(World);
    memset(world, 0, sizeof(World));
    fn_801B41B4(world->f30, 0x80, path);
    file = stdFile_OpenByType(name, "rb", 3);
    if (!file) {
        return 0;
    }
    fn_801A953C(file);
    if (!stdFile_Read(&magic, 4, 1, file)) {
        goto read_error;
    }
    if (!stdFile_Read(&version, 4, 1, file)) {
        goto read_error;
    }
    if (version != 0x24) {
        goto error;
    }
    if (!stdFile_Read(world->fB0, 0x60, 1, file)) {
        goto read_error;
    }
    if (!stdFile_Read(world->f110, 0x10, 1, file)) {
        goto read_error;
    }
    if (!stdFile_Read(&world->f8, 4, 1, file)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.3f);
    if (world->f8) {
        world->f128 = (Shader **)Mem_AllocVM(world->f8 * sizeof(Shader *), "Game:WorldShader", 0xBF);
        if (!world->f128) {
            goto alloc_error;
        }
        world->f4 += ALIGN32(world->f8 * sizeof(Shader *));
        for (i = 0; i < world->f8; i++) {
            if (!stdFile_Read(item, 1, 0x20, file)) {
                goto read_error;
            }
            item[0x1F] = 0;
            world->f128[i] = fn_80234628(item, 0);
            lbl_80552920.SetLoadProgress((float)i / world->f8, 1);
        }
    }
    if (!stdFile_Read(&world->f1C, 2, 1, file)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.35f);
    if (world->f1C) {
        world->f148 = (EnvMap **)Mem_AllocVM(world->f1C * sizeof(EnvMap *), "Game:WorldEnvMap", 0xDD);
        if (!world->f148) {
            goto alloc_error;
        }
        world->f4 += ALIGN32(world->f1C * sizeof(EnvMap *));
        for (i = 0; i < world->f1C; i++) {
            if (!stdFile_Read(item, 1, 0x20, file)) {
                goto read_error;
            }
            item[0x1F] = 0;
            world->f148[i] = fn_80232A20(item, 0x40, 0, 0, 1);
            lbl_80552920.SetLoadProgress((float)i / world->f1C, 1);
        }
    }
    fn_80432D50(&lbl_80552920, 0.4f);
    if (!fn_800B3B1C(world, file)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.5f);
    if (!fn_801A6E90(world, file, 0)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.6f);
    fn_80089AF4(file);
    fn_8006185C(world);
    fn_80089A64(world, file, 0);
    fn_800B2E14(world, file);
    stdFile_Close(file);
    lbl_8066C600 = 1;
    fn_801A9564(0x120000);
    if (!fn_800B3D1C(world)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.8f);
    fn_80432D50(&lbl_80552920, 0.85f);
    fn_80445D04(fn_8042FA34(), 0xC, "Changed level");
    world->f20 = lbl_8066B9FC;
    world->f24 = lbl_8066D61C;
    fn_80432D50(&lbl_80552920, 0.9f);
    fn_80432A38(lbl_8052F060, world);
    if (!(flags & 3)) {
        Path_SetExt(name, "NSD");
        fn_800B2FA0(world, name);
    }
    return world;

read_error:
    goto error;
alloc_error:
    goto error;
error:
    if (file) {
        stdFile_Close(file);
    }
    return 0;
}
