// The entity class: constructor, registry, handles, spawn, factory, release and common properties (docs/entity.md row 3).

typedef unsigned char u8;

struct Row {
    float x, y, z, w;
};

struct Bounds {
    Row min;
    Row max;
};

struct Property {
    unsigned int id;
    union {
        int i;
        float f;
        char s[0x20];
    } v;
};

struct World {
    char pad0[0xC];
    unsigned int count; // +0xC
    char pad10[0x11C];
    char *sectors; // +0x12C, 0x1C0-byte records
};

struct PendingRef {
    char pad0[0x194];
    int *slots; // +0x194
};

struct Entity;

class Effect
{
public:
    char pad0[0x78];
    Effect *next; // +0x78
    char pad7C[0x4C];
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
    virtual void vD8();
    virtual void vE0();
    virtual void vE8();
    virtual void vF0();
    virtual void vF8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150(int handle);
    virtual void v158();
    virtual void v160(Entity *owner);
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual void v180();
    virtual void v188();
    virtual void v190();
    virtual void v198();
    virtual void v1A0();
    virtual void v1A8();
    virtual void v1B0();
    virtual void v1B8();
    virtual void v1C0();
    virtual void v1C8();
    virtual void v1D0(int on);
};

class Controller
{
public:
    char pad0[0x3AC];
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
};

struct Actor;

class ActorController : public Controller
{
public:
    char pad3B0[0x5B0];
    ActorController(Actor *actor) __asm__("fn_800B9854");
    ~ActorController();
};

struct Entity {
    u8 kind;
    u8 moveType;
    World *world; // +0x04
    int listId;
    Entity *listNext;
    Entity *listPrev;
    void *sector; // +0x14
    Entity *sectorNext;
    Entity *sectorPrev;
    Entity *pendingNext; // +0x20
    int handle;
    int timer; // +0x28
    unsigned int thingFlags;
    unsigned int renderFlags;
    char pad34[0xC];
    int collideType; // +0x40
    float radius;
    float proxRadius;
    float height;
    Bounds bounds; // +0x50
    PendingRef *refList; // +0x70
    unsigned int refIndex;
    Row mtx[4]; // +0x78
    int fB8;
    char name[0x20]; // +0xBC
    char castId[0x20];
    char description[0x20]; // +0xFC
    int f11C;
    int f120;
    int f124[4];
    int f134[4];
    int f144; // +0x144
    void *f148;
    void *script; // +0x14C
    int f150;
    Effect *effects; // +0x154
    int f158;
    void *touched; // +0x15C
    u8 touchedCount;
    float farZDist; // +0x164
    int f168;
    void *tuning;
    int tuningSlot; // +0x170
    int physModel;
    unsigned int physFlags; // +0x178
    unsigned int physFlags2;
    void *body; // +0x180
    char pad184[0x14];
    int Handle() __asm__("fn_800B13D8");
    virtual ~Entity();
    virtual void Release();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void vA0();
    virtual void vA8();
    virtual void vB0();
    virtual void vB8();
    virtual void vC0();
    virtual void vC8();
    virtual void vD0();
};

struct ModelInst;

struct Model : Entity {
};

struct Actor : Entity {
    char pad19C[0x1B0];
    int f34C; // +0x34C
    char pad350[0x8C];
    Controller *controller; // +0x3DC
    char pad3E0[0x20];
    Actor() __asm__("fn_800840F8");
    ~Actor();
};

struct Prop : Entity {
    char pad19C[0x114];
    int f2B0; // +0x2B0
    char pad2B4[0x10];
    ModelInst *f2C4; // +0x2C4
    char pad2C8[0x28];
    Prop() __asm__("fn_800A1170");
    ~Prop();
};

struct Region : Entity {
    char pad19C[0xA4];
    int f240; // +0x240
    int f244;
    Row f248[4]; // +0x248
    char pad288[8];
    Region() __asm__("fn_800A473C");
    ~Region();
};

struct Projectile : Entity {
    char pad19C[0x110];
    int f2AC; // +0x2AC
    char pad2B0[0x20];
    Row f2D0; // +0x2D0
    char pad2E0[0x20];
    Projectile() __asm__("fn_8009E818");
    ~Projectile();
};

struct Sensor : Entity {
    char pad19C[0x114];
    Sensor() __asm__("fn_800A9EE8");
    ~Sensor();
};

struct ModelRes {
    char pad0[0xB0];
    Bounds bounds; // +0xB0
};

struct Anim {
    char pad0[0x214];
    int owner; // +0x214
};

struct ModelInst {
    ModelRes *res;
    char pad4[0xAC];
    Anim *anim; // +0xB0
};

struct HavokBase {
    char pad0[4];
    void *GetShape() __asm__("fn_8032A228");
};

struct HavokBody : HavokBase {
};

class Box
{
public:
    Bounds b;
    Box() __asm__("fn_8043BF2C");
};

class Matrix
{
public:
    Row m[4];
    Matrix() __asm__("fn_8042D7B0");
};

class HavokShape
{
public:
    virtual void v8();
    virtual void v10();
    virtual void v18();
    virtual void GetBounds(void *transform, float tolerance, Box *out); // +0x20
};

extern char lbl_804F5268[]; // the vtable
extern char lbl_80552110[0x10]; // the game-state object
extern char lbl_80593BE8[];
extern char lbl_8064AA80[];
extern char lbl_805528F0[];
extern char lbl_8052F060[];
extern Row lbl_80544F00;
extern int lbl_8066D568[2];
extern int lbl_8066B888;
extern float lbl_8066B9F0;
extern int lbl_8066B9F4;
extern void *lbl_8066B9F8; // the handle registry
extern int lbl_8066B9FC; // next handle
extern int lbl_8066BA00; // live entities

extern "C" {

void __builtin_delete(void *p);

void *memset(void *d, int c, unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
char *strncpy(char *d, const char *s, unsigned int n);
void *Mem_Alloc(int size, const char *tag, int line, int flags);
void Mem_Free(void *p);
void *Hashtable_Create(int hint, const char *name);
int Hashtable_AddInt(void *reg, int id, void *value);
void *Hashtable_FindInt(void *reg, int id);
int fn_801B4B90(void *reg, int id);
int List_Remove(void *list, void *item);
void Script_Destroy(void *script);
int Clock_GetGameMs(char *g);
void Matrix_Identity(void *m);
void Matrix_Copy(void *dst, void *src);
void Vector_Copy(void *dst, void *src);
void Vector_AddTo(void *dst, void *src);
void Vector_ToPoint4(Row *out, int *in);

void fn_80445C98(void *p);
void fn_8042D7B0(void *m);
void fn_800634C0(void *part);
void *fn_801B308C(int kind, void *name);
int fn_80445C4C(void *rec, int id, int slot);
Actor *fn_80432924(void *g);
int fn_80432870(void *g);
void *fn_800946D4(void *g, void *actor);
void fn_800947B8(void *g, Entity *e);
int fn_80442774(void *slot);
int fn_804428B4(void *slot);
void *fn_80085AF0(Actor *actor);
Controller *fn_80085928(Actor *actor);
Controller *fn_80085954(Actor *actor);
int fn_80085D3C(Actor *actor);
int fn_80085DCC(Actor *actor);
int fn_80095608(void *self);

int fn_800B0BEC(Entity *self);
int fn_800B0C1C(Entity *self);
int fn_800B0C58(Entity *self);
int fn_800B0CC0(Entity *self);
int fn_800B0D64(Entity *self);
int fn_800B0DA0(Entity *self);
int fn_800B0F0C(Entity *self);
int fn_800B10A8(Entity *self);
int fn_800B11C8(Entity *self);
int fn_800B1258(Entity *self);
int fn_800B13D8(Entity *self);
Prop *fn_800B1478(Entity *self);
Actor *fn_800B14A0(Entity *self);
Actor *fn_800B14C8(Entity *self);
Projectile *fn_800B14F0(Entity *self);
Model *fn_800B1568(Entity *self);
Region *fn_800B15B8(Entity *self);
void fn_800B1950(Entity *self, int slot);
int fn_800B1A08(Entity *self);
World *fn_800B1A98(Entity *self);
int fn_800B1C38(Entity *self);
void *fn_800B1CC8(Entity *self);
void fn_800B1D20(Entity *self);
int fn_800B1DB4(Entity *self);
int fn_800B2324(Entity *self);
HavokBody *fn_800B24AC(Entity *self);

Entity *fn_800AC114(int name, int a, int b);
int fn_800AFE70(void);
int fn_800ACDE0(Entity *self);
Entity *fn_800ACFA8(int id);
void fn_800ACE68(Entity *self, int id);
Entity *fn_800AD068(int name, int b);
int fn_800AD358(Entity *self, World *world, void *sector, Row *mtx);
void fn_800AD9A4(Entity *self);
int fn_800AF360(Entity *self, World *world, int flag);
int fn_800AEE6C(Entity *self, void *sector, int flag);
void fn_800AEBC8(Entity *self, int flag);
int fn_800AECF4(Entity *self, char *sector, int flag);
void fn_800AEDD0(Entity *self);
void fn_800AF0C4(Entity *self);
void fn_800AF6C8(Entity *self);
void fn_800AFCA0(Entity *self);
void fn_800AFCD0(Entity *self);
void fn_800AFF10(Entity *self);
void fn_800AFFD4(Entity *self, int on);
int fn_800B0540(Entity *self);
int fn_800AE46C(Entity *self);

ModelInst *fn_8009AD80(Model *self);
ModelInst *fn_8009ADD4(Model *self);
ModelInst *fn_8009B134(Model *self);
void fn_8009AD04(Model *self, int v);
void fn_8009AA40(Model *self);
int fn_8009AAC8(Model *self);
Anim *fn_8009AF80(Model *self);
void *fn_8009B108(Model *self);
void fn_8009A778(Model *self);
int fn_80097CE8(Model *self, int a, int mode, float speed, int set, float blend, float f);
int fn_8010CDCC(Model *self, int event, int target, int a3, int a4, int a5, int a6);
void fn_8006B5AC(Model *self, int a, int b);
int fn_8043D6CC(ModelInst *m);
void fn_801A2D50(int m);
void fn_80222B64(int m);
void fn_80220C9C(ModelRes *res);
void fn_801A5E3C(ModelInst *m, void *mtx);

void *fn_8004DCA0(void *sector, void *pos);
void *fn_8004DD38(World *world, void *pos);
void fn_80435754(Row *out, void *mtx);
void fn_80434BA4(void *out, void *in);
void fn_80434420(void *dst, void *src);
void fn_80436100(void *v, void *mtx);
int fn_80433EE0(void *p);
int fn_80061700(void);
void fn_80063BCC(Entity *self, int flag);
HavokShape *fn_80435340(void *p);
void *fn_80318EA8(HavokBody *body);
void fn_80064580(Entity *self, int a);
void fn_80078FDC(void *script, int handle);
void fn_8007E160(Entity *self);
void fn_80067478(Entity *self, int physModel);
void fn_8039D768(Effect *e);
void fn_8039D794(Effect *e);
int fn_8039D0E8(Effect *e);
int fn_800A4310(Prop *self);
void fn_800BD3A8(Controller *self, int v);
void fn_800BD2D0(Controller *self, int v);
int fn_804329E0(void *g);
void fn_8007E1EC(Entity *self);
void fn_8007CE84(Entity *self);
void fn_8007D8B0(void *script);
void fn_803934E4(Entity *self, int a);
void fn_800694F4(Entity *self);
void fn_800657E0(Entity *self, int a);
void fn_801A15C0(int physModel);
void fn_8007611C(Entity *self);
void fn_80075B54(Entity *self);
unsigned int fn_80432B20(PendingRef *list);

void fn_8044513C(void *dst, Row *v);
void fn_80445BF8(void *dst, Row *v);
int fn_801A0814(int *s, int n);
int fn_800FD5FC(int *name, int flag);
void *fn_803A20D8(char *tbl, int *name, Entity *self, int a, int b, int c, int d, float f);
void fn_8039CE18(void *p, int v);
void fn_80393938(Entity *self, void *p, int v);
int fn_80234628(int *name, int v);

Entity *fn_800AC7F8(register Entity *self)
{
    *(void **)((char *)self + 0x198) = lbl_804F5268;
    fn_80445C98(&self->collideType);
    fn_8042D7B0(&self->mtx);
    fn_800634C0(&self->physFlags);
    lbl_8066BA00++;
    self->sector = 0;
    self->world = 0;
    self->moveType = 0;
    self->kind = 13;
    self->listId = 0;
    self->listNext = 0;
    self->listPrev = 0;
    self->sectorNext = 0;
    self->sectorPrev = 0;
    self->handle = 0;
    self->timer = 0;
    self->description[0] = 0;
    self->refList = 0;
    self->refIndex = 0;
    self->f11C = 0;
    self->script = 0;
    self->f150 = 0;
    self->effects = 0;
    self->castId[0] = 0;
    self->f168 = 0;
    self->thingFlags = 0;
    self->renderFlags = 0;
    self->collideType = 0;
    self->radius = 0.0f;
    self->height = 0.0f;
    self->proxRadius = 0.0f;
    memset(&self->bounds, 0, 0x20);
    Matrix_Identity(&self->mtx);
    self->f148 = 0;
    self->f144 = 0;
    self->physModel = 0;
    self->body = 0;
    self->f158 = 0;
    self->touched = 0;
    self->touchedCount = 0;
    self->f120 = -1;
    for (int i = 0; i < 4; i++) {
        self->f124[i] = -1;
        self->f134[i] = -1;
    }
    self->physFlags = 0;
    self->physFlags2 = 0;
    self->fB8 = 0;
    self->tuning = 0;
    self->tuningSlot = 0;
    self->farZDist = 30.0f;
    return self;
}

void fn_800ACA34(register Entity *self, int inChrg)
{
    *(void **)((char *)self + 0x198) = lbl_804F5268;
    lbl_8066BA00--;
    if (inChrg & 1) {
        __builtin_delete(self);
    } else {
    }
}

int fn_800ACA9C(void)
{
    lbl_8066B9F8 = Hashtable_Create(0x400, "gameThing");
    if (lbl_8066B9F8 == 0)
        return 0;
    lbl_8066BA00 = 0;
    lbl_8066B9FC = 1;
    lbl_8066B9F4 = 1;
    return 1;
}

void fn_800ACB14(void)
{
    lbl_8066B9F0 = 40.0f;
}

int fn_800ACB3C(register Entity *self)
{
    fn_800ACDE0(self);
    return 1;
}

int fn_800ACB7C(register Entity *self)
{
    self->tuning = fn_801B308C(self->kind, self->description);
    if (fn_800B0C58(self)) {
        Actor *actor = fn_800B14A0(self);
        int role = 2;
        if (fn_80432870(lbl_80552110) && fn_800946D4(lbl_80552110, actor) && fn_80442774(fn_800946D4(lbl_80552110, actor))) {
            switch (fn_804428B4(fn_80085AF0(actor))) {
            case 0:
                role = 1;
                break;
            case 2:
                role = 3;
                break;
            default:
                role = 2;
                break;
            }
        } else {
            if (!fn_80095608(self) && fn_80085D3C(actor))
                role = 4;
            else if (fn_80085DCC(actor))
                role = 5;
            else
                role = 0;
        }
        fn_800B1950(self, role);
    }
    return 1;
}

int fn_800ACD20(register Entity *self, int id)
{
    if (self->tuning == 0)
        return 0;
    if (fn_800B0C58(self) && fn_80085DCC(fn_800B14A0(self)))
        return fn_80445C4C(self->tuning, id, 5);
    else
        return fn_80445C4C(self->tuning, id, self->tuningSlot);
}

int fn_800ACDE0(register Entity *self)
{
    int id = fn_800AFE70();
    for (;;) {
        Entity *e = fn_800ACFA8(id);
        if (e == 0)
            goto found;
        id = fn_800AFE70();
    }
found:
    fn_800ACE68(self, id);
    return 1;
}

void fn_800ACE68(register Entity *self, int id)
{
    Entity *old;
    if ((old = (Entity *)Hashtable_FindInt(lbl_8066B9F8, id)) != 0) {
        if (old == self) {
            self->handle = id;
            return;
        }
        fn_801B4B90(lbl_8066B9F8, id);
        old->handle = 0;
        fn_800ACDE0(old);
    }
    if (self->handle)
        fn_801B4B90(lbl_8066B9F8, self->handle);
    self->handle = id;
    Hashtable_AddInt(lbl_8066B9F8, id, self);
    if (fn_800B0F0C(self) && fn_8009AD80(fn_800B1568(self)) && fn_8009AD80(fn_800B1568(self))->anim)
        fn_8009AD80(fn_800B1568(self))->anim->owner = id;
}

Entity *fn_800ACFA8(int id)
{
    if (id == 0)
        return 0;
    if (fn_80432924(lbl_80552110) && fn_80432924(lbl_80552110)->Handle() == id)
        return fn_80432924(lbl_80552110);
    Entity *e = 0;
    e = (Entity *)Hashtable_FindInt(lbl_8066B9F8, id);
    return e;
}

Entity *fn_800AD068(int name, int b)
{
    Entity *e = fn_800AC114(name, 0, b);
    if (e == 0)
        return 0;
    fn_800ACB3C(e);
    return e;
}

Entity *fn_800AD0DC(int name, World *world, void *sector, Row *mtx, int owner)
{
    Entity *e = fn_800AD068(name, 0);
    if (e == 0)
        return 0;
    if (e && fn_800B0F0C(e))
        fn_8009AD04(fn_800B1568(e), owner);
    if (!fn_800AD358(e, world, sector, mtx))
        goto fail;
    return e;
fail:
    if (e)
        e->Release();
    return 0;
}

Entity *fn_800AD1FC(Entity *from, int name, int unused, int owner)
{
    Entity *e = from;
    if (!e || !fn_800B1A98(e) || !fn_800B1CC8(e))
        return 0;
    Entity *spawned = fn_800AD0DC(name, fn_800B1A98(e), fn_800B1CC8(e), e->mtx, owner ? owner : fn_800B13D8(e));
    if (owner) {
        for (Effect *fx = spawned->effects; fx; fx = fx->next)
            fx->v150(owner);
    }
    return spawned;
}

int fn_800AD358(register Entity *self, World *world, void *sector, Row *mtx)
{
    if (!world || !sector)
        return 0;
    if (!fn_800AF360(self, world, 1))
        goto fail;
    Matrix_Copy(&self->mtx, mtx);
    if (sector)
        sector = fn_8004DCA0(sector, &mtx[3]);
    else
        sector = fn_8004DD38(self->world, &mtx[3]);
    if (!sector)
        goto fail;
    if (!fn_800AEE6C(self, sector, 0))
        goto fail;
    fn_800AD9A4(self);
    return 1;
fail:
    return 0;
}

void fn_800AD480(register Entity *self, int flag)
{
    if (self->thingFlags & 0x20)
        return;
    self->v98();
    if (fn_800B0F0C(self) && fn_8009AD80(fn_800B1568(self))) {
        Model *m = (Model *)self;
        memcpy(&self->bounds, &fn_8009AD80(m)->res->bounds, 0x20);
        fn_801A5E3C(fn_8009AD80(m), &self->mtx);
        if (fn_8009ADD4(m)) {
            fn_80220C9C(fn_8009ADD4(m)->res);
            fn_801A5E3C(fn_8009ADD4(m), &self->mtx);
        }
    }
    fn_800ACB7C(self);
    if (fn_800B0C58(self))
        fn_800B14A0(self)->controller = new ActorController(fn_800B14A0(self));
    fn_80435754(&lbl_80544F00, &self->mtx);
    if (fn_800B0DA0(self))
        Vector_Copy(&fn_800B14F0(self)->f2D0, &lbl_80544F00);
    if (!fn_80433EE0(lbl_8066D568) && (flag || fn_80061700())) {
        if (fn_800B0C1C(self) && fn_80085928(fn_800B14C8(self)))
            fn_80085928(fn_800B14C8(self))->v90();
        else
            fn_80063BCC(self, flag);
    }
    if (fn_800B0F0C(self) && fn_8009AD80(fn_800B1568(self)) && fn_8009AAC8(fn_800B1568(self))) {
        if (fn_800B24AC(self)) {
            Box box;
            fn_80435340(fn_800B24AC(self)->GetShape())->GetBounds(fn_80318EA8(fn_800B24AC(self)), 0.01f, &box);
            fn_80434BA4(&self->bounds.min, &box.b.min);
            fn_80434BA4(&self->bounds.max, &box.b.max);
            Matrix m;
            fn_80434420(&m, &self->mtx);
            fn_80436100(&self->bounds.min, &m);
            fn_80436100(&self->bounds.max, &m);
        } else {
            fn_801A2D50(fn_8043D6CC(fn_8009AD80(fn_800B1568(self))));
            memcpy(&self->bounds, &fn_8009AD80(fn_800B1568(self))->res->bounds, 0x20);
            Matrix m;
            Matrix_Copy(&m, &self->mtx);
            Vector_AddTo(&m.m[3], fn_8009B108(fn_800B1568(self)));
            fn_80436100(&self->bounds.min, &m);
            fn_80436100(&self->bounds.max, &m);
            fn_80434420(&m, &self->mtx);
            fn_80436100(&self->bounds.min, &m);
            fn_80436100(&self->bounds.max, &m);
        }
    }
    self->thingFlags |= 0x20;
}

void fn_800AD9A4(register Entity *self)
{
    if (self->thingFlags & 0x10000000)
        return;
    fn_800AD480(self, 0);
    if (fn_800B24AC(self))
        fn_80064580(self, 0);
    if (fn_800B0F0C(self)) {
        Model *m = (Model *)self;
        fn_8009AA40(m);
        Anim *anim = fn_8009AF80(m);
        if (anim)
            anim->owner = fn_800B13D8(self);
    }
    if (fn_800B11C8(self))
        fn_800AF0C4(self);
    if (self->script) {
        fn_80078FDC(self->script, fn_800B13D8(self));
        fn_8007E160(self);
    }
    if (self->physModel)
        fn_80067478(self, self->physModel);
    self->vD0();
    if (fn_800B10A8(self))
        fn_800AFFD4(self, 1);
    for (Effect *fx = self->effects; fx; fx = fx->next) {
        fn_8039D768(fx);
        fx->v160(self);
        if (!fn_8039D0E8(fx))
            fx->v30();
        fn_8039D794(fx);
        if (fn_800B0CC0(self) && fn_800A4310(fn_800B1478(self)))
            fx->v1D0(1);
    }
    if (fn_800B0540(self))
        fn_800B1C38(self);
    if (fn_800B0C1C(self) && fn_800B14C8(self)->controller)
        fn_800B14C8(self)->controller->v88();
    if (fn_800B0F0C(self)) {
        fn_80097CE8(fn_800B1568(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        int r = fn_80097CE8(fn_800B1568(self), 0x147, 0, 30.0f, 0, 7.5f, -1.0f);
        if (fn_800B0C58(self) && fn_80085954(fn_800B14A0(self)) && r > 0) {
            fn_800BD3A8(fn_80085954(fn_800B14A0(self)), r);
            fn_800BD2D0(fn_80085954(fn_800B14A0(self)), r);
        }
        fn_8010CDCC(fn_800B1568(self), 0, 0, 0, 0, 0, 0);
    }
    if (fn_800B0D64(self))
        fn_80434420(&fn_800B15B8(self)->f248, &self->mtx);
    self->thingFlags |= 0x10000000;
    if (fn_804329E0(lbl_8052F060))
        self->v20();
    if (fn_800B0F0C(self)) {
        fn_8006B5AC(fn_800B1568(self), 0, 1);
        if (!fn_800B2324(self) || lbl_8066B888) {
            Model *m = fn_800B1568(self);
            if (fn_8009AD80(m))
                fn_80222B64(fn_8043D6CC(fn_8009AD80(m)));
            if (fn_8009B134(m))
                fn_80222B64(fn_8043D6CC(fn_8009B134(m)));
            if (m->physModel)
                fn_80222B64(m->physModel);
            if (fn_800B0CC0(self) && fn_800B1478(self)->f2C4)
                fn_80222B64(fn_8043D6CC(fn_800B1478(self)->f2C4));
            if (fn_8009ADD4(m))
                fn_80222B64(fn_8043D6CC(fn_8009ADD4(m)));
        }
    }
    if (fn_800B1258(self))
        self->thingFlags |= 0x8000000;
}

Entity *fn_800AE00C(int kind)
{
    Entity *e = 0;
    switch (kind) {
    case 0:
        e = new Actor;
        break;
    case 1:
        e = 0;
        break;
    case 2:
        e = new Prop;
        break;
    case 3:
        e = new Region;
        break;
    case 4:
        e = new Projectile;
        break;
    case 5:
        e = 0;
        break;
    case 7:
        e = new Actor;
        break;
    case 8:
        e = new Prop;
        break;
    case 10:
        e = 0;
        break;
    case 12:
        e = new Sensor;
        break;
    default:
        break;
    }
    if (e == 0)
        return 0;
    return e;
}

void fn_800AE1E8(register Entity *self)
{
    fn_800947B8(lbl_80552110, self);
    fn_8007E1EC(self);
    fn_8007CE84(self);
    if (self->script) {
        fn_8007D8B0(self->script);
        Script_Destroy(self->script);
        self->script = 0;
    }
    fn_800AEDD0(self);
    if (self->world)
        fn_800AF6C8(self);
    if (fn_800B11C8(self))
        List_Remove(lbl_805528F0, self);
    if (self->touched)
        Mem_Free(self->touched);
    if (self->handle)
        fn_800AFF10(self);
    if (self->f148)
        Mem_Free(self->f148);
    if (self->refList)
        fn_800AE46C(self);
    fn_803934E4(self, 0);
    fn_800694F4(self);
    fn_800657E0(self, 0);
    if (self->physModel)
        fn_801A15C0(self->physModel);
    if (fn_800B1DB4(self))
        fn_8007611C(self);
    if (fn_800B1A08(self))
        fn_800AEBC8(self, 0);
    delete self;
}

void fn_800AE398(register Entity *self, int a, int b)
{
    Entity *e = self;
    if (self->thingFlags & 0x1000000)
        return;
    self->thingFlags |= 0x1000000;
    if (fn_800B0F0C(self) && a == 0 && b == 0)
        fn_8009A778(fn_800B1568(self));
    if (fn_800B11C8(self))
        List_Remove(lbl_805528F0, self);
    if (a == 0)
        fn_80075B54(self);
}

int fn_800AE46C(register Entity *self)
{
    if (self->refList == 0)
        return 0;
    if (self->refIndex >= fn_80432B20(self->refList))
        return 0;
    if (self->refList->slots[self->refIndex] == 0)
        return 0;
    self->refList->slots[self->refIndex] = 0;
    self->refList = 0;
    self->refIndex = 0;
    return 1;
}

int fn_800AE534(register Entity *self, Property *prop, World *world)
{
    switch (prop->id) {
    case 1: {
        Row v;
        Vector_ToPoint4(&v, &prop->v.i);
        fn_8044513C(self->mtx, &v);
        break;
    }
    case 2: {
        Row v;
        Vector_ToPoint4(&v, &prop->v.i);
        fn_80445BF8(self->mtx, &v);
        break;
    }
    case 3: {
        unsigned int idx = prop->v.i;
        if (idx >= world->count)
            return 0;
        return fn_800AECF4(self, world->sectors + idx * 0x1C0, 1);
    }
    case 4:
        if (prop->v.i)
            self->timer = Clock_GetGameMs(lbl_80593BE8) + prop->v.i;
        break;
    case 0xF:
        self->physModel = fn_801A0814(&prop->v.i, 0x10);
        break;
    case 0x1F:
        self->thingFlags = prop->v.i;
        if (fn_800B11C8(self)) {
            self->touched = Mem_Alloc(0xF, "Game:Objects", 0x56B, 1);
            self->touchedCount = 0;
        }
        break;
    case 0x20:
        self->renderFlags = prop->v.i;
        break;
    case 7:
        if (prop->v.i < 0 ? 1 : prop->v.i > 0xB)
            return 0;
        self->collideType = prop->v.i;
        break;
    case 8:
        if (prop->v.f < 0.0f)
            return 0;
        self->radius = prop->v.f;
        break;
    case 9:
        if (prop->v.f < 0.0f)
            return 0;
        self->height = prop->v.f;
        break;
    case 0x21:
        if (prop->v.f <= 0.0f || self->moveType != 1)
            return 0;
        break;
    case 5:
        break;
    case 6:
        switch (prop->v.i) {
        case 0:
            fn_800B1D20(self);
            break;
        case 3:
            fn_800AFCA0(self);
            break;
        case 1:
            self->moveType = 1;
            break;
        case 2:
            fn_800AFCD0(self);
            break;
        case 4:
            self->moveType = 4;
            break;
        default:
            return 0;
        }
        break;
    case 0x1A ... 0x1E:
        break;
    case 0x15:
        strncpy(self->description, (char *)&prop->v.i, 0x20);
        self->description[0x1F] = 0;
        break;
    case 0x67: {
        Region *e = (Region *)self;
        if (fn_800B0BEC(self) != 3)
            return 0;
        e->f240 = prop->v.i;
        return 1;
    }
    case 0x76: {
        Region *e = (Region *)self;
        if (fn_800B0BEC(self) != 3)
            return 0;
        e->f244 = prop->v.i;
        return 1;
    }
    case 0x22:
        if (fn_800B0C58(self)) {
            Actor *e = (Actor *)self;
            e->f34C = fn_800FD5FC(&prop->v.i, 0);
        } else if (fn_800B0BEC(self) == 8) {
            Prop *e = (Prop *)self;
            e->f2B0 = fn_800FD5FC(&prop->v.i, 0);
        } else
            return 0;
        break;
    case 0x28 ... 0x2B: {
        void *c = fn_803A20D8(lbl_8064AA80, &prop->v.i, self, 0, 0, 0, 0, 0.0f);
        if (c) {
            fn_8039CE18(c, 1);
            fn_80393938(self, c, 0);
        }
        break;
    }
    case 0x25:
        self->proxRadius = prop->v.f < 0.0f ? 0.0f : prop->v.f;
        break;
    case 0x26:
        if (fn_800B0BEC(self) == 4) {
            Projectile *e = (Projectile *)self;
            e->f2AC = fn_80234628(&prop->v.i, 0);
            if (e->f2AC == 0) {
            }
        }
        break;
    case 0x74:
        self->farZDist = prop->v.f;
        break;
    default:
        return 0;
    }
    return 1;
}

}
