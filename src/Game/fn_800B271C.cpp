// Game:World file: loads a world and its sectors, runs its per-frame passes and frees it (docs/controller.md row 2).

// The end of the previous file's .rodata; the claim starts 8-aligned.
__asm__(".section .rodata\n\t.long 0\n\t.text");

#define ALIGN32(x) (((x) + 31) & ~31)

struct World;

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
    Vector &operator=(const Vector &o) __asm__("Vector_Copy");
} __attribute__((aligned(8)));

struct Sector { // 0x1C0 bytes
    char pad0[8];
    int index; // +0x8
    char padC[0xD4];
    int fE0; // +0xE0
    char padE4[0x2C];
    struct SectorObject *objects; // +0x110
    struct SectorObject *f114; // +0x114
    char pad118[0xA8];
};

struct SectorObject {
    int object;
    SectorObject *prev;
    SectorObject *next;
};

class Xform
{
public:
    Vector m[4]; // +0x0
    Vector a; // +0x40
    Vector b; // +0x50
    int sector; // +0x60
    char pad64[0xC];
    Xform();
};

class XformEx
{
public:
    Vector m[4]; // +0x0
    Vector a; // +0x40
    Vector b; // +0x50
    union {
        int sectorIndex; // on disk
        Sector *sector;
    }; // +0x60
    char pad64[0x1C];
    XformEx();
};

class Shader
{
public:
    char pad0[0x58];
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
};

struct EnvMap;

class Entity
{
public:
    char pad0[0x198];
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
};

class WorldObject
{
public:
    char pad0[0x6C];
    virtual ~WorldObject();
};

struct PlayerStart { // 0x50 bytes
    char pad0[8];
    int id; // +0x8
    char padC[0x44];
};

struct InterestSpot {
    char pad0[0x54];
};

struct World { // 0x170 bytes
    int f0;
    unsigned int bytes; // allocated
    unsigned int shaderCount;
    unsigned int sectorCount;
    unsigned int startCount;
    unsigned int spotCount;
    unsigned int start2Count;
    unsigned short envMapCount;
    unsigned short f1E; // of f14C
    int f20;
    int f24;
    int f28;
    unsigned int xformCount;
    char path[0x80]; // +0x30
    char fB0[0x60]; // +0xB0
    char f110[0x10]; // +0x110
    void *scene; // +0x120
    void *scene2; // +0x124
    Shader **shaders; // +0x128
    Sector *sectors; // +0x12C
    Entity *entities[3]; // +0x130
    PlayerStart *starts; // +0x13C
    InterestSpot *spots; // +0x140
    PlayerStart *starts2; // +0x144
    EnvMap **envMaps; // +0x148
    WorldObject **f14C; // +0x14C
    char pad150[0xC];
    XformEx *xforms; // +0x15C
    char pad160[0x10];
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
void Physics_CreateWorlds(World *self);
void fn_80089A64(World *self, void *file, int a);
void fn_800B2E14(World *self, void *file);
int fn_800B3D1C(World *self);
int fn_800B2FA0(World *self, char *path);
void *memcpy(void *dst, const void *src, unsigned n);
void Mem_Free(void *p);
void Mem_FreeVM(void *p);
void *fn_800A4DF8(const char *name, World *world, int a);
void fn_800A6B28(void *scene);
Entity *fn_800B1AC4(Entity *e);
void gameThing_Remove(Entity *e, int a, int b);
void fn_800A90F4(Sector *s);
void fn_800A91E4(Sector *s);
void fn_800A925C(Sector *s);
void fn_800A92D4(Sector *s);
void fn_800A9320(Sector *s);
int fn_800A9524(Sector *s);
int fn_80215464(Sector *s, void *file, unsigned int *bytes, Shader **shaders);
void fn_802164B4(Sector *s);
void fn_80445CDC(Sector *s, World *world);
void fn_801A7020(World *self);
void fn_8006593C(World *self);
void fn_8009B31C(World *self);
void fn_802368C4(Shader *s);
void fn_80232B78(EnvMap *e);
void *fn_8042FA34();
void fn_80445D04(void *self, int a, const char *s);
void fn_80432A38(void *self, World *world);
}

extern GameFlow lbl_80552920;
extern char lbl_8052F060[]; // the level object
extern int lbl_8066B9FC;
extern int lbl_8066D61C;
extern int lbl_8066C600;
extern float lbl_8066BA10, lbl_8066BA14;
extern float lbl_8066D69C, lbl_8066D6A0, lbl_8066D6A4, lbl_8066D6A8;

extern "C" World *World_Load(char *path, int flags)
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
    world->bytes = sizeof(World);
    memset(world, 0, sizeof(World));
    fn_801B41B4(world->path, 0x80, path);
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
    if (!stdFile_Read(&world->shaderCount, 4, 1, file)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.3f);
    if (world->shaderCount) {
        world->shaders = (Shader **)Mem_AllocVM(world->shaderCount * sizeof(Shader *), "Game:WorldShader", 0xBF);
        if (!world->shaders) {
            goto alloc_error;
        }
        world->bytes += ALIGN32(world->shaderCount * sizeof(Shader *));
        for (i = 0; i < world->shaderCount; i++) {
            if (!stdFile_Read(item, 1, 0x20, file)) {
                goto read_error;
            }
            item[0x1F] = 0;
            world->shaders[i] = fn_80234628(item, 0);
            lbl_80552920.SetLoadProgress((float)i / world->shaderCount, 1);
        }
    }
    if (!stdFile_Read(&world->envMapCount, 2, 1, file)) {
        goto read_error;
    }
    fn_80432D50(&lbl_80552920, 0.35f);
    if (world->envMapCount) {
        world->envMaps = (EnvMap **)Mem_AllocVM(world->envMapCount * sizeof(EnvMap *), "Game:WorldEnvMap", 0xDD);
        if (!world->envMaps) {
            goto alloc_error;
        }
        world->bytes += ALIGN32(world->envMapCount * sizeof(EnvMap *));
        for (i = 0; i < world->envMapCount; i++) {
            if (!stdFile_Read(item, 1, 0x20, file)) {
                goto read_error;
            }
            item[0x1F] = 0;
            world->envMaps[i] = fn_80232A20(item, 0x40, 0, 0, 1);
            lbl_80552920.SetLoadProgress((float)i / world->envMapCount, 1);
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
    Physics_CreateWorlds(world);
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

inline int sn_return_decl(int a) { return a; }

extern "C" void fn_800B2E14(register World *self, void *file)
{
    self->xformCount = 0;
    stdFile_Read(&self->xformCount, 4, 1, file);
    if (self->xformCount) {
        self->xforms = new XformEx[self->xformCount];
        Xform x;
        XformEx *dst;
        for (unsigned int i = 0; i < self->xformCount; i++) {
            dst = &self->xforms[i];
            stdFile_Read(&x, sizeof(Xform), 1, file);
            dst->sectorIndex = x.sector;
            memcpy(dst, &x, 0x40);
            dst->a = x.a;
            dst->b = x.b;
        }
    } else {
        self->xforms = 0;
    }
}

extern "C" int fn_800B2FA0(register World *self, char *path)
{
    self->scene = fn_800A4DF8(path, self, 1);
    if (!self->scene) {
        return 0;
    }
    return 1;
}

extern "C" void fn_800B3008(register World *self)
{
    unsigned int i;
    Entity *e;
    Entity *next;

    for (i = 0; i < self->sectorCount; i++) {
        fn_800A9320(&self->sectors[i]);
    }
    for (i = 0; i < self->shaderCount; i++) {
        if (self->shaders[i]) {
            self->shaders[i]->v50();
        }
    }
    for (e = self->entities[0]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v20();
    }
    for (e = self->entities[1]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v20();
    }
    for (e = self->entities[2]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v20();
    }
}

extern "C" void fn_800B3268(register World *self)
{
    unsigned int i;
    Entity *e;
    Entity *next;

    for (i = 0; i < self->sectorCount; i++) {
        fn_800A90F4(&self->sectors[i]);
    }
    for (e = self->entities[0]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v28();
    }
    for (e = self->entities[1]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v28();
    }
    for (e = self->entities[2]; e; e = next) {
        next = fn_800B1AC4(e);
        e->v28();
    }
}

extern "C" void fn_800B3420(register World *self, int keep)
{
    Entity *e;
    Entity *next;
    unsigned int i;

    fn_8006593C(self);
    if (self->scene) {
        fn_800A6B28(self->scene);
        self->scene = 0;
    }
    if (self->scene2) {
        fn_800A6B28(self->scene2);
        self->scene2 = 0;
    }
    fn_8009B31C(self);
    for (e = self->entities[0]; e; e = next) {
        next = fn_800B1AC4(e);
        gameThing_Remove(e, 1, 0);
        e->v10();
    }
    self->entities[0] = 0;
    for (e = self->entities[1]; e; e = next) {
        next = fn_800B1AC4(e);
        gameThing_Remove(e, 1, 0);
        e->v10();
    }
    self->entities[1] = 0;
    for (e = self->entities[2]; e; e = next) {
        next = fn_800B1AC4(e);
        gameThing_Remove(e, 1, 0);
        e->v10();
    }
    self->entities[2] = 0;
    for (i = 0; i < self->sectorCount; i++) {
        Sector *sector = &self->sectors[i];
        if (sector) {
            fn_800A92D4(sector);
        }
    }
    if (keep) {
        return;
    }
    if (self->shaders) {
        for (i = 0; i < self->shaderCount; i++) {
            if (self->shaders[i]) {
                fn_802368C4(self->shaders[i]);
                self->shaders[i] = 0;
            }
        }
        Mem_FreeVM(self->shaders);
        self->shaders = 0;
        self->bytes -= ALIGN32(self->shaderCount * sizeof(Shader *));
    }
    if (self->envMaps) {
        for (i = 0; i < self->envMapCount; i++) {
            if (self->envMaps[i]) {
                fn_80232B78(self->envMaps[i]);
            }
        }
        Mem_FreeVM(self->envMaps);
        self->envMaps = 0;
        self->bytes -= ALIGN32(self->envMapCount * sizeof(EnvMap *));
    }
    if (self->sectors) {
        for (i = 0; i < self->sectorCount; i++) {
            fn_802164B4(&self->sectors[i]);
        }
        Mem_Free(self->sectors);
        self->sectors = 0;
        self->bytes -= ALIGN32(self->sectorCount * sizeof(Sector));
    }
    if (self->starts) {
        if (self->startCount) {
            self->bytes -= ALIGN32(self->startCount * sizeof(PlayerStart));
        }
        Mem_Free(self->starts);
        self->starts = 0;
        self->startCount = 0;
    }
    if (self->spots) {
        if (self->spotCount) {
            self->bytes -= ALIGN32(self->spotCount * sizeof(InterestSpot));
        }
        Mem_Free(self->spots);
        self->spots = 0;
        self->spotCount = 0;
    }
    if (self->starts2) {
        if (self->start2Count) {
            self->bytes -= ALIGN32(self->start2Count * sizeof(PlayerStart));
        }
        Mem_Free(self->starts2);
        self->starts2 = 0;
        self->start2Count = 0;
    }
    if (self->f14C) {
        for (i = 0; i < self->f1E; i++) {
            delete self->f14C[i];
        }
        Mem_Free(self->f14C);
        self->f14C = 0;
    }
    if (self->xforms) {
        delete[] self->xforms;
        self->xforms = 0;
    }
    Mem_Free(self);
}

extern "C" PlayerStart *fn_800B3A74(register World *self, int id, int a, int b)
{
    unsigned int i;
    PlayerStart *last = 0;

    for (i = 0; i < self->startCount; i++) {
        PlayerStart *rec = &self->starts[i];
        if (rec->id == id) {
            return rec;
        }
        last = rec;
    }
    return last;
}

extern "C" int fn_800B3B1C(register World *self, void *file)
{
    unsigned int i;

    if (!stdFile_Read(&self->sectorCount, 4, 1, file)) {
        goto error;
    }
    if (!self->sectorCount) {
        goto error;
    }
    self->sectors = (Sector *)Mem_AllocEx(self->sectorCount * sizeof(Sector), "Game:WorldSector", 0x42C, 2, 0x10, 0);
    if (!self->sectors) {
        goto alloc_error;
    }
    memset(self->sectors, 0, self->sectorCount * sizeof(Sector));
    self->bytes += ALIGN32(self->sectorCount * sizeof(Sector));
    for (i = 0; i < self->sectorCount; i++) {
        Sector *sector = &self->sectors[i];
        sector->index = i;
        if (!fn_80215464(sector, file, &self->bytes, self->shaders)) {
        }
        lbl_80552920.SetLoadProgress((float)i / self->sectorCount, 1);
    }
    return 1;

error:
    return 0;
alloc_error:
    return 0;
}

extern "C" int fn_800B3D1C(register World *self)
{
    unsigned int i;

    for (i = 0; i < self->sectorCount; i++) {
        Sector *sector = &self->sectors[i];
        fn_80445CDC(sector, self);
        sector->index = i;
        sector->fE0 = 0;
        if (!fn_800A9524(sector)) {
            goto error;
        }
    }
    for (i = 0; i < self->xformCount; i++) {
        self->xforms[i].sector = &self->sectors[self->xforms[i].sectorIndex];
    }
    fn_801A7020(self);
    return 1;

error:
    return 0;
}

extern "C" void fn_800B3E68(register World *self, int object)
{
    unsigned int i;
    SectorObject *node;
    SectorObject *next;

    if (!object) {
        return;
    }
    for (i = 0; i < self->sectorCount; i++) {
        for (node = self->sectors[i].f114; node; node = next) {
            next = node->next;
            if (node->object == object) {
                if (node->prev) {
                    node->prev->next = node->next;
                }
                if (node->next) {
                    node->next->prev = node->prev;
                }
                if (!node->prev) {
                    self->sectors[i].f114 = node->next;
                }
                self->bytes -= 0x20;
                Mem_Free(node);
            }
        }
    }
}

extern "C" void fn_800B3FD4(register World *self, int object)
{
    unsigned int i;
    SectorObject *node;
    SectorObject *next;

    if (!object) {
        return;
    }
    for (i = 0; i < self->sectorCount; i++) {
        for (node = self->sectors[i].objects; node; node = next) {
            next = node->next;
            if (node->object == object) {
                if (node->prev) {
                    node->prev->next = node->next;
                }
                if (node->next) {
                    node->next->prev = node->prev;
                }
                if (!node->prev) {
                    self->sectors[i].objects = node->next;
                }
                self->bytes -= 0x20;
                Mem_Free(node);
            }
        }
    }
}

extern "C" void fn_800B4140(register World *self)
{
    for (unsigned int i = 0; i < self->sectorCount; i++) {
        fn_800A90F4(&self->sectors[i]);
    }
}

extern "C" void fn_800B41C8(register World *self)
{
    for (unsigned int i = 0; i < self->sectorCount; i++) {
        fn_800A91E4(&self->sectors[i]);
    }
}

extern "C" void fn_800B4250(register World *self)
{
    for (unsigned int i = 0; i < self->sectorCount; i++) {
        fn_800A925C(&self->sectors[i]);
    }
}

// Static initializer
extern "C" void fn_800B42D8(int init, int priority)
{
    if (priority == 0xFFFF && init) {
        lbl_8066D69C = 320.0f - lbl_8066BA10 * 0.5f;
        lbl_8066D6A0 = lbl_8066D69C + lbl_8066BA10 * 0.5f;
        lbl_8066D6A4 = 240.0f - lbl_8066BA14 * 0.5f;
        lbl_8066D6A8 = lbl_8066BA14 * 0.5f + lbl_8066D6A4 - 12.0f;
    } else {
    }
}

extern "C" void fn_800B43AC(void)
{
    fn_800B42D8(1, 65535);
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800B43AC;
