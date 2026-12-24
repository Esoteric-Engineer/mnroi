// The entity class: methods, static initializer, accessors and virtuals (docs/entity.md rows 2 and 3).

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

struct Entity;
struct Sector;

struct Portal {
    char pad0[8];
    Sector *other; // +0x8
    char padC[0x64];
};

struct Sector {
    char pad0[0x12];
    unsigned short regionCount; // +0x12
    char pad14[2];
    u8 portalCount; // +0x16
    char pad17[5];
    Portal *portals; // +0x1C
    char pad20[4];
    Entity *entities; // +0x24
    char pad28[0x30];
    Entity *regions[32]; // +0x58
    int floodStamp; // +0xD8
    char padDC[0xE4];
};

struct World {
    char pad0[0xC];
    unsigned int count; // +0xC
    char pad10[0x11C];
    Sector *sectors; // +0x12C
    Entity *list1;
    Entity *list2;
    Entity *list3;
};

struct SpawnPoint {
    Sector *sector;
    char pad4[0xC];
    Row mtx[4]; // +0x10
};

struct PhysEvent {
    int type;
    void *body;
    int handle;
    char padC[0x4C];
    int arg; // +0x58
    char pad5C[4];
    PhysEvent() __asm__("fn_8043E204");
};

class Vector
{
public:
    float x, y, z, w;
    Vector();
    Vector(const Vector &v) __asm__("fn_804362D4");
};

struct PendingRef {
    char pad0[0x194];
    int *slots; // +0x194
};

struct HavokBody;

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
    virtual void v130(int a, int b);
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
    virtual void v1D8();
    virtual void v1E0();
    virtual void v1E8();
    virtual void v1F0();
    virtual void v1F8();
    virtual int v200();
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
    ActorController(Actor *actor) __asm__("ActorController_Init");
    ~ActorController();
};

struct Entity {
    u8 kind;
    u8 moveType;
    World *world; // +0x04
    int listId;
    Entity *listNext;
    Entity *listPrev;
    Sector *sector; // +0x14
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
    unsigned int regionBits; // +0x11C
    int f120;
    int f124[4];
    int f134[4];
    int f144; // +0x144
    void *f148;
    void *script; // +0x14C
    int f150;
    Effect *effects; // +0x154
    int f158;
    u8 *touched; // +0x15C
    u8 touchedCount;
    float farZDist; // +0x164
    int f168;
    char *tuning; // +0x16C
    int tuningSlot; // +0x170
    int physModel;
    unsigned int physFlags; // +0x178
    unsigned int physFlags2;
    HavokBody *body; // +0x180
    float f184;
    float bodyOffset; // +0x188
    char pad18C[4];
    int f190;
    char pad194[4];
    int Handle() __asm__("gameThing_GetHandle");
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
extern int lbl_80593BE8[];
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
extern Entity *lbl_8066BA08;
extern int lbl_8066B7D0;
extern int lbl_8066B7DC;
extern Vector lbl_80593DF0;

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
unsigned int Clock_GetGameMs(void *clock);
void Matrix_Identity(void *m);
void Matrix_Copy(void *dst, void *src);
void Vector_Copy(void *dst, void *src);
void Vector_AddTo(void *dst, void *src);
void Vector_ToPoint4(Row *out, int *in);

void fn_80445C98(void *p);
void fn_8042D7B0(void *m);
void PhysicsPart_Init(void *part);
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
Controller *Actor_GetController(Actor *actor);
int fn_80085D3C(Actor *actor);
int fn_80085DCC(Actor *actor);
int fn_80095608(void *self);

int fn_800B0BEC(Entity *self);
int gameThing_IsPlayerChar(Entity *self);
int gameThing_IsActor(Entity *self);
int gameThing_IsProp(Entity *self);
int gameThing_IsRegion(Entity *self);
int gameThing_IsProjectile(Entity *self);
int gameThing_HasModel(Entity *self);
int fn_800B10A8(Entity *self);
int gameThing_TracksSectors(Entity *self);
int fn_800B1258(Entity *self);
int gameThing_GetHandle(Entity *self);
Prop *gameThing_AsProp(Entity *self);
Actor *gameThing_AsActor(Entity *self);
Actor *gameThing_AsPlayerChar(Entity *self);
Projectile *gameThing_AsProjectile(Entity *self);
Model *gameThing_AsModel(Entity *self);
Region *fn_800B15B8(Entity *self);
void fn_800B1950(Entity *self, int slot);
int fn_800B1A08(Entity *self);
World *fn_800B1A98(Entity *self);
int fn_800B1C38(Entity *self);
Sector *fn_800B1CC8(Entity *self);
void fn_800B1D20(Entity *self);
int fn_800B1DB4(Entity *self);
int fn_800B2324(Entity *self);
HavokBody *fn_800B24AC(Entity *self);

Entity *gameThing_CreateFromTemplate(int name, int a, int b);
int fn_800AFE70(void);
int gameThing_AssignHandle(Entity *self);
Entity *gameThing_FromHandle(int id);
void fn_800ACE68(Entity *self, int id);
Entity *gameThing_Create(int name, int b);
int fn_800AD358(Entity *self, World *world, Sector *sector, Row *mtx);
void fn_800AD9A4(Entity *self);
int fn_800AF360(Entity *self, World *world, int list);
int fn_800AEE6C(Entity *self, Sector *sector, int flag);
void fn_800AEBC8(Entity *self, int flag);
int fn_800AECF4(Entity *self, Sector *sector, int flag);
int fn_800AEDD0(Entity *self);
void fn_800AF0C4(Entity *self);
int fn_800AF6C8(Entity *self);
void fn_800AFCA0(Entity *self);
void fn_800AFCD0(Entity *self);
int fn_800AFF10(Entity *self);
int gameThing_Disable(Entity *self, int arg);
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

Sector *fn_8004DCA0(Sector *sector, void *pos);
Sector *fn_8004DD38(World *world, void *pos);
void fn_80435754(Row *out, void *mtx);
void fn_80434BA4(void *out, void *in);
void fn_80434420(void *dst, void *src);
void fn_80436100(void *v, void *mtx);
int fn_80433EE0(void *p);
int fn_80061700(void);
void Physics_CreateBody(Entity *self, int flag);
HavokShape *fn_80435340(void *p);
void *fn_80318EA8(HavokBody *body);
void fn_80064580(Entity *self, int a);
void fn_80078FDC(void *script, int handle);
void fn_8007E160(Entity *self);
void Physics_CreateComponents(Entity *self, int physModel);
void fn_8039D768(Effect *e);
void fn_8039D794(Effect *e);
int fn_8039D0E8(Effect *e);
int fn_800A4310(Prop *self);
void Controller_StartTimer2(Controller *self, int v);
void Controller_StartTimer(Controller *self, int v);
int fn_804329E0(void *g);
void fn_8007E1EC(Entity *self);
void fn_8007CE84(Entity *self);
void fn_8007D8B0(void *script);
void fn_803934E4(Entity *self, int a);
void fn_800694F4(Entity *self);
void Physics_ReleaseBody(Entity *self, int a);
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

int fn_8004D388(Entity *self, Sector *sector);
int fn_80444CA4(Sector *sector);
World *fn_80430BA0(Sector *sector);
void fn_804378CC(World *world);
void List_Init(void *list, int capacity, float grow);
void List_Destroy(void *list, int flags);
int List_Add(void *list, void *item);
void Vector_Set(Vector *v, float x, float y, float z);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void Vector_AddScaledTo(void *out, void *dir, float s);
float Vector_Distance(Vector *a, Vector *b);
void fn_804364BC(Vector *out, float s, void *v);
void *fn_8043BEB8(void *transform, int axis);
void *fn_8043B4A4(void);
void fn_80319204(HavokBody *body, Vector *pos);
void fn_80319074(HavokBody *body, void *v);
void fn_803190C4(HavokBody *body, void *v);
int fn_80085300(Actor *actor, Vector *pos, float a, float b, float *out);
void *fn_80085B1C(Actor *actor);
void fn_80034438(void *p);
void *fn_80085980(Actor *actor);
void fn_80134804(void *p);
void fn_80031048(Actor *actor, float x, float y, int a, int b);
void Physics_SetPosition(Entity *self, void *pos);
void Physics_SetMatrix(Entity *self, void *mtx);
void Physics_SendEvent(Entity *self, int a);
void fn_8007E430(Entity *region, Entity *self);
int Physics_IsLocked(void);
void PhysQueue_Add(PhysEvent *ev);
int fn_8007F3E0(Entity *self);
int fn_8007F538(Entity *self);
void fn_8007F690(Entity *self);
void fn_8009AEC8(Model *self, int v);
void fn_8009AF28(Model *self);
void *fn_8009AE00(Model *self);
void Physics_ZeroVelocity(Entity *self);
void Physics_SetKeyframed(Entity *self, int a);
void Physics_SetActive(Entity *self, int v);
void fn_80445048(ModelInst *m);
void fn_80070074(int p);
void Body_UpdateFilter(HavokBody *body, int a, int b);
void fn_800654E4(Entity *self);
void fn_80065634(Entity *self);
void fn_80076004(Entity *self, void *a, int b);
void fn_8007EE5C(Entity *self, void *a, int b);
void Body_RemoveFromWorld(int a);
void fn_801A4AB4(ModelInst *m, int node, Vector *out);
int fn_801A5104(ModelInst *m, int kind, int id, Vector *out, void *world);
void fn_8043432C(void *a, void *b);
float fn_80433D20(char *record, int id, int slot);
int fn_80433D70(char *record, int id, int slot);
void fn_800AEF80(Entity *self, Sector *sector);
int fn_800AF400(Entity *self, int list);
void fn_800AFD00(Entity *self, Sector *to);
void fn_800B0738(Entity *self);
void fn_800B07DC(Entity *self, int arg);
int fn_800B0FE8(Entity *self);
int fn_800B1048(Entity *self);
int fn_800B10D8(Entity *self);
int gameThing_IsDisabled(Entity *self);
int fn_800B1228(Entity *self);
int fn_800B1288(Entity *self);
int fn_800B13A8(Entity *self);
void fn_800B1694(Entity *self, void *pos);
Vector *fn_800B1724(Entity *self);
void fn_800B1AF0(Entity *self, int list);
int fn_800B1BC4(Entity *self);
int fn_800B1BF0(Entity *self);
int fn_800B1C80(Entity *self);
int fn_800B1D48(Entity *self);
int fn_800B1D78(Entity *self);
int fn_800B1F54(Entity *self);
void fn_800B1F80(Entity *self);
int fn_800B2114(Entity *self);
int fn_800B23BC(Entity *self);
int fn_800B23EC(Entity *self);
float fn_800B2670(Entity *self);

Entity *fn_800AC7F8(register Entity *self)
{
    *(void **)((char *)self + 0x198) = lbl_804F5268;
    fn_80445C98(&self->collideType);
    fn_8042D7B0(&self->mtx);
    PhysicsPart_Init(&self->physFlags);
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
    self->regionBits = 0;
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

int gameThing_Init(void)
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
    gameThing_AssignHandle(self);
    return 1;
}

int fn_800ACB7C(register Entity *self)
{
    self->tuning = (char *)fn_801B308C(self->kind, self->description);
    if (gameThing_IsActor(self)) {
        Actor *actor = gameThing_AsActor(self);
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
    if (gameThing_IsActor(self) && fn_80085DCC(gameThing_AsActor(self)))
        return fn_80445C4C(self->tuning, id, 5);
    else
        return fn_80445C4C(self->tuning, id, self->tuningSlot);
}

int gameThing_AssignHandle(register Entity *self)
{
    int id = fn_800AFE70();
    for (;;) {
        Entity *e = gameThing_FromHandle(id);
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
        gameThing_AssignHandle(old);
    }
    if (self->handle)
        fn_801B4B90(lbl_8066B9F8, self->handle);
    self->handle = id;
    Hashtable_AddInt(lbl_8066B9F8, id, self);
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self)) && fn_8009AD80(gameThing_AsModel(self))->anim)
        fn_8009AD80(gameThing_AsModel(self))->anim->owner = id;
}

Entity *gameThing_FromHandle(int id)
{
    if (id == 0)
        return 0;
    if (fn_80432924(lbl_80552110) && fn_80432924(lbl_80552110)->Handle() == id)
        return fn_80432924(lbl_80552110);
    Entity *e = 0;
    e = (Entity *)Hashtable_FindInt(lbl_8066B9F8, id);
    return e;
}

Entity *gameThing_Create(int name, int b)
{
    Entity *e = gameThing_CreateFromTemplate(name, 0, b);
    if (e == 0)
        return 0;
    fn_800ACB3C(e);
    return e;
}

Entity *gameThing_SpawnAt(int name, World *world, Sector *sector, Row *mtx, int owner)
{
    Entity *e = gameThing_Create(name, 0);
    if (e == 0)
        return 0;
    if (e && gameThing_HasModel(e))
        fn_8009AD04(gameThing_AsModel(e), owner);
    if (!fn_800AD358(e, world, sector, mtx))
        goto fail;
    return e;
fail:
    if (e)
        e->Release();
    return 0;
}

Entity *gameThing_SpawnFrom(Entity *from, int name, int unused, int owner)
{
    Entity *e = from;
    if (!e || !fn_800B1A98(e) || !fn_800B1CC8(e))
        return 0;
    Entity *spawned = gameThing_SpawnAt(name, fn_800B1A98(e), fn_800B1CC8(e), e->mtx, owner ? owner : gameThing_GetHandle(e));
    if (owner) {
        for (Effect *fx = spawned->effects; fx; fx = fx->next)
            fx->v150(owner);
    }
    return spawned;
}

int fn_800AD358(register Entity *self, World *world, Sector *sector, Row *mtx)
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
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self))) {
        Model *m = (Model *)self;
        memcpy(&self->bounds, &fn_8009AD80(m)->res->bounds, 0x20);
        fn_801A5E3C(fn_8009AD80(m), &self->mtx);
        if (fn_8009ADD4(m)) {
            fn_80220C9C(fn_8009ADD4(m)->res);
            fn_801A5E3C(fn_8009ADD4(m), &self->mtx);
        }
    }
    fn_800ACB7C(self);
    if (gameThing_IsActor(self))
        gameThing_AsActor(self)->controller = new ActorController(gameThing_AsActor(self));
    fn_80435754(&lbl_80544F00, &self->mtx);
    if (gameThing_IsProjectile(self))
        Vector_Copy(&gameThing_AsProjectile(self)->f2D0, &lbl_80544F00);
    if (!fn_80433EE0(lbl_8066D568) && (flag || fn_80061700())) {
        if (gameThing_IsPlayerChar(self) && fn_80085928(gameThing_AsPlayerChar(self)))
            fn_80085928(gameThing_AsPlayerChar(self))->v90();
        else
            Physics_CreateBody(self, flag);
    }
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self)) && fn_8009AAC8(gameThing_AsModel(self))) {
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
            fn_801A2D50(fn_8043D6CC(fn_8009AD80(gameThing_AsModel(self))));
            memcpy(&self->bounds, &fn_8009AD80(gameThing_AsModel(self))->res->bounds, 0x20);
            Matrix m;
            Matrix_Copy(&m, &self->mtx);
            Vector_AddTo(&m.m[3], fn_8009B108(gameThing_AsModel(self)));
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
    if (gameThing_HasModel(self)) {
        Model *m = (Model *)self;
        fn_8009AA40(m);
        Anim *anim = fn_8009AF80(m);
        if (anim)
            anim->owner = gameThing_GetHandle(self);
    }
    if (gameThing_TracksSectors(self))
        fn_800AF0C4(self);
    if (self->script) {
        fn_80078FDC(self->script, gameThing_GetHandle(self));
        fn_8007E160(self);
    }
    if (self->physModel)
        Physics_CreateComponents(self, self->physModel);
    self->vD0();
    if (fn_800B10A8(self))
        gameThing_Disable(self, 1);
    for (Effect *fx = self->effects; fx; fx = fx->next) {
        fn_8039D768(fx);
        fx->v160(self);
        if (!fn_8039D0E8(fx))
            fx->v30();
        fn_8039D794(fx);
        if (gameThing_IsProp(self) && fn_800A4310(gameThing_AsProp(self)))
            fx->v1D0(1);
    }
    if (fn_800B0540(self))
        fn_800B1C38(self);
    if (gameThing_IsPlayerChar(self) && gameThing_AsPlayerChar(self)->controller)
        gameThing_AsPlayerChar(self)->controller->v88();
    if (gameThing_HasModel(self)) {
        fn_80097CE8(gameThing_AsModel(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        int r = fn_80097CE8(gameThing_AsModel(self), 0x147, 0, 30.0f, 0, 7.5f, -1.0f);
        if (gameThing_IsActor(self) && Actor_GetController(gameThing_AsActor(self)) && r > 0) {
            Controller_StartTimer2(Actor_GetController(gameThing_AsActor(self)), r);
            Controller_StartTimer(Actor_GetController(gameThing_AsActor(self)), r);
        }
        fn_8010CDCC(gameThing_AsModel(self), 0, 0, 0, 0, 0, 0);
    }
    if (gameThing_IsRegion(self))
        fn_80434420(&fn_800B15B8(self)->f248, &self->mtx);
    self->thingFlags |= 0x10000000;
    if (fn_804329E0(lbl_8052F060))
        self->v20();
    if (gameThing_HasModel(self)) {
        fn_8006B5AC(gameThing_AsModel(self), 0, 1);
        if (!fn_800B2324(self) || lbl_8066B888) {
            Model *m = gameThing_AsModel(self);
            if (fn_8009AD80(m))
                fn_80222B64(fn_8043D6CC(fn_8009AD80(m)));
            if (fn_8009B134(m))
                fn_80222B64(fn_8043D6CC(fn_8009B134(m)));
            if (m->physModel)
                fn_80222B64(m->physModel);
            if (gameThing_IsProp(self) && gameThing_AsProp(self)->f2C4)
                fn_80222B64(fn_8043D6CC(gameThing_AsProp(self)->f2C4));
            if (fn_8009ADD4(m))
                fn_80222B64(fn_8043D6CC(fn_8009ADD4(m)));
        }
    }
    if (fn_800B1258(self))
        self->thingFlags |= 0x8000000;
}

Entity *gameThing_NewByKind(int kind)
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

void gameThing_Release(register Entity *self)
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
    if (gameThing_TracksSectors(self))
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
    Physics_ReleaseBody(self, 0);
    if (self->physModel)
        fn_801A15C0(self->physModel);
    if (fn_800B1DB4(self))
        fn_8007611C(self);
    if (fn_800B1A08(self))
        fn_800AEBC8(self, 0);
    delete self;
}

void gameThing_Remove(register Entity *self, int a, int b)
{
    Entity *e = self;
    if (self->thingFlags & 0x1000000)
        return;
    self->thingFlags |= 0x1000000;
    if (gameThing_HasModel(self) && a == 0 && b == 0)
        fn_8009A778(gameThing_AsModel(self));
    if (gameThing_TracksSectors(self))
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
        return fn_800AECF4(self, &world->sectors[idx], 1);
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
        if (gameThing_TracksSectors(self)) {
            self->touched = (u8 *)Mem_Alloc(0xF, "Game:Objects", 0x56B, 1);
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
        if (gameThing_IsActor(self)) {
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

int fn_800AEB90(void *self, int *prop, int arg)
{
    return 1;
}

void fn_800AEBC8(register Entity *self, int on)
{
    if (on && !fn_800B1A08(self)) {
        self->renderFlags |= 0x1000;
        self->pendingNext = lbl_8066BA08;
        lbl_8066BA08 = self;
    } else if (!on && fn_800B1A08(self)) {
        Entity *e;
        Entity *prev = 0;
        for (e = lbl_8066BA08; e; e = e->pendingNext) {
            if (e == self)
                break;
            prev = e;
        }
        if (e) {
            if (prev)
                prev->pendingNext = e->pendingNext;
            else
                lbl_8066BA08 = e->pendingNext;
        }
        self->pendingNext = 0;
        self->renderFlags &= ~0x1000;
    }
}

int fn_800AECF4(register Entity *self, Sector *sector, int flag)
{
    if (self->sector) {
        if (self->sector == sector) {
            if (!flag && gameThing_TracksSectors(self))
                fn_800AF0C4(self);
            return 1;
        }
        if (self->regionBits)
            fn_800AFD00(self, sector);
        if (!fn_800AEDD0(self))
            return 0;
    }
    return fn_800AEE6C(self, sector, flag);
}

int fn_800AEDD0(register Entity *self)
{
    if (self->sector == 0)
        return 0;
    if (self->sectorNext)
        self->sectorNext->sectorPrev = self->sectorPrev;
    if (self->sectorPrev)
        self->sectorPrev->sectorNext = self->sectorNext;
    else
        self->sector->entities = self->sectorNext;
    self->sector = 0;
    self->sectorPrev = 0;
    self->sectorNext = 0;
    return 1;
}

int fn_800AEE6C(register Entity *self, Sector *sector, int flag)
{
    if (self->sector)
        return 0;
    if (fn_800B1A98(self) != fn_80430BA0(sector)) {
        if (fn_800B1A98(self))
            fn_800AF6C8(self);
        fn_800AF360(self, fn_80430BA0(sector), 1);
    }
    self->sectorNext = sector->entities;
    if (self->sectorNext)
        self->sectorNext->sectorPrev = self;
    sector->entities = self;
    self->sector = sector;
    self->sectorPrev = 0;
    if (!flag && gameThing_TracksSectors(self))
        fn_800AF0C4(self);
    return 1;
}

void fn_800AEF80(Entity *self, Sector *sector)
{
    sector->floodStamp = lbl_8066B7D0;
    if (fn_8004D388(self, sector)) {
        if (self->touchedCount > 14)
            return;
        self->touched[self->touchedCount++] = fn_80444CA4(sector);
        for (unsigned short i = 0; i < sector->portalCount; i++) {
            if (sector->portals[i].other->floodStamp == lbl_8066B7D0)
                continue;
            fn_800AEF80(self, sector->portals[i].other);
        }
    }
}

void fn_800AF0C4(register Entity *self)
{
    int listed = self->touchedCount != 0;
    self->touchedCount = 0;
    if (self->sector == 0)
        return;
    unsigned short i;
    if (self->moveType == 0) {
        for (i = 0; i < self->world->count; i++) {
            if (i == fn_80444CA4(self->sector))
                continue;
            if (fn_8004D388(self, &self->world->sectors[i]))
                self->touched[self->touchedCount++] = fn_80444CA4(&self->world->sectors[i]);
            if (self->touchedCount > 14)
                break;
        }
    } else {
        fn_804378CC(fn_80430BA0(self->sector));
        lbl_8066B7DC = 1;
        self->sector->floodStamp = lbl_8066B7D0;
        for (i = 0; i < self->sector->portalCount; i++) {
            if (self->sector->portals[i].other->floodStamp == lbl_8066B7D0)
                continue;
            fn_800AEF80(self, self->sector->portals[i].other);
        }
        lbl_8066B7DC = 0;
    }
    if (self->touchedCount == 0 && listed)
        List_Remove(lbl_805528F0, self);
    else if (self->touchedCount != 0 && !listed)
        List_Add(lbl_805528F0, self);
}

int fn_800AF360(register Entity *self, World *world, int list)
{
    if (self->world) {
        if (self->world == world && fn_800B1BC4(self) == list)
            return 1;
        fn_800AF6C8(self);
    }
    self->world = world;
    fn_800AF400(self, list);
    return 1;
}

int fn_800AF400(register Entity *self, int list)
{
    if (self->world == 0)
        return 0;
    switch (list) {
    case 1:
        if (self->world->list1) {
            self->world->list1->listPrev = self;
            self->listNext = self->world->list1;
        } else {
            self->listNext = 0;
        }
        self->listPrev = 0;
        self->world->list1 = self;
        break;
    case 2:
        if (self->world->list2) {
            self->world->list2->listPrev = self;
            self->listNext = self->world->list2;
        } else {
            self->listNext = 0;
        }
        self->listPrev = 0;
        self->world->list2 = self;
        break;
    case 3:
        if (self->world->list3) {
            self->world->list3->listPrev = self;
            self->listNext = self->world->list3;
        } else {
            self->listNext = 0;
        }
        self->listPrev = 0;
        self->world->list3 = self;
        break;
    }
    fn_800B1AF0(self, list);
    return 1;
}

int fn_800AF568(register Entity *self)
{
    if (self->world == 0)
        return 0;
    switch (fn_800B1BC4(self)) {
    case 1:
        if (self->listNext)
            self->listNext->listPrev = self->listPrev;
        if (self->listPrev)
            self->listPrev->listNext = self->listNext;
        else
            self->world->list1 = self->listNext;
        break;
    case 2:
        if (self->listNext)
            self->listNext->listPrev = self->listPrev;
        if (self->listPrev)
            self->listPrev->listNext = self->listNext;
        else
            self->world->list2 = self->listNext;
        break;
    case 3:
        if (self->listNext)
            self->listNext->listPrev = self->listPrev;
        if (self->listPrev)
            self->listPrev->listNext = self->listNext;
        else
            self->world->list3 = self->listNext;
        break;
    }
    fn_800B1AF0(self, 0);
    return 1;
}

int fn_800AF6C8(register Entity *self)
{
    if (self->world == 0)
        return 0;
    if (self->sector)
        fn_800AEDD0(self);
    fn_800AF568(self);
    self->world = 0;
    if (self->refList)
        fn_800AE46C(self);
    if (fn_800B1A08(self))
        fn_800AEBC8(self, 0);
    return 1;
}

int fn_800AF774(register Entity *self, int list)
{
    if (self->world == 0)
        return 0;
    if (fn_800B1BC4(self) == list)
        return 1;
    fn_800AF568(self);
    fn_800AF400(self, list);
    return 1;
}

void fn_800AF800(register Entity *self, World *world, SpawnPoint *point, int unused)
{
    if (!fn_800B1D48(self))
        return;
    if (world != fn_800B1A98(self)) {
        if (fn_800B1A98(self))
            fn_800AF6C8(self);
        fn_800AF360(self, world, 1);
    }
    Matrix_Copy(&self->mtx, &point->mtx);
    fn_800AECF4(self, point->sector, 0);
    if (self->body) {
        Vector pos(*fn_800B1724(self));
        if (self->bodyOffset != 0.0f)
            fn_804364BC(&pos, -self->bodyOffset, fn_8043BEB8(fn_80318EA8(fn_800B24AC(self)), 2));
        fn_80319204(self->body, &pos);
        fn_80319074(self->body, fn_8043B4A4());
        fn_803190C4(self->body, fn_8043B4A4());
    }
    float height;
    if (gameThing_IsActor(self) && fn_80085300(gameThing_AsActor(self), fn_800B1724(self), 0.7f, 1.0f, &height) && height > 0.0f) {
        Vector pos;
        Vector_AddScaled(&pos, fn_800B1724(self), &lbl_80593DF0, height);
        Physics_SetPosition(self, &pos);
        fn_800B1694(self, &pos);
    }
    Physics_SendEvent(self, 0);
    if (fn_80095608(self) && fn_80085B1C(gameThing_AsPlayerChar(self)))
        fn_80034438(fn_80085B1C(gameThing_AsPlayerChar(self)));
}

void fn_800AFAB0(register Entity *self, World *world, Sector *sector, void *mtx, int unused)
{
    if (!fn_800B1D48(self))
        return;
    if (world != fn_800B1A98(self)) {
        if (fn_800B1A98(self))
            fn_800AF6C8(self);
        fn_800AF360(self, world, 1);
    }
    Matrix_Copy(&self->mtx, mtx);
    fn_800AECF4(self, sector, 0);
    if (self->body) {
        Matrix m;
        Matrix_Copy(&m, &self->mtx);
        if (self->bodyOffset != 0.0f)
            Vector_AddScaledTo(&m.m[3], &m.m[2], -self->bodyOffset);
        if (gameThing_IsActor(self))
            Physics_SetPosition(self, &m.m[3]);
        else
            Physics_SetMatrix(self, &m);
        fn_80319074(self->body, fn_8043B4A4());
        fn_803190C4(self->body, fn_8043B4A4());
    }
    Physics_SendEvent(self, 0);
    if (fn_80095608(self) && fn_80085B1C(gameThing_AsPlayerChar(self)))
        fn_80034438(fn_80085B1C(gameThing_AsPlayerChar(self)));
}

void fn_800AFCA0(register Entity *self)
{
    self->moveType = 3;
}

void fn_800AFCD0(register Entity *self)
{
    self->moveType = 2;
}

void fn_800AFD00(Entity *self, Sector *to)
{
    int bits = 0;
    unsigned int i;
    unsigned int j;
    Sector *from = fn_800B1CC8(self);
    for (i = 0; i < from->regionCount; i++) {
        int bit = 1 << i;
        if (self->regionBits & bit) {
            Entity *region = from->regions[i];
            for (j = 0; j < to->regionCount; j++) {
                if (to->regions[j] == region) {
                    bits |= 1 << j;
                    break;
                }
            }
            if (j == to->regionCount)
                fn_8007E430(region, self);
        }
    }
    self->regionBits = bits;
}

int fn_800AFE70(void)
{
    int id = lbl_8066B9FC;
    if (++lbl_8066B9FC == 0)
        lbl_8066B9FC = 1;
    return id;
}

int fn_800AFEC0(void)
{
    return lbl_8066B9FC;
}

void fn_800AFEE8(int id)
{
    lbl_8066B9FC = id;
}

int fn_800AFF10(register Entity *self)
{
    Entity *found = gameThing_FromHandle(self->handle);
    fn_801B4B90(lbl_8066B9F8, self->handle);
    if (found != self) {
        if (found) {
        } else {
        }
        return 0;
    }
    return 1;
}

char *fn_800AFF88(register Entity *self)
{
    if (self->description[0])
        return self->description;
    else
        return self->name;
}

int gameThing_Disable(register Entity *self, int arg)
{
    if (gameThing_IsDisabled(self))
        return 0;
    if (fn_800B24AC(self) && Physics_IsLocked()) {
        PhysEvent ev;
        ev.type = 9;
        ev.body = fn_800B24AC(self);
        ev.handle = gameThing_GetHandle(self);
        ev.arg = arg;
        PhysQueue_Add(&ev);
        return 1;
    }
    if (!fn_8007F3E0(self))
        return 0;
    self->v78();
    fn_803934E4(self, 1);
    self->renderFlags |= 0x2;
    fn_800B07DC(self, 1);
    self->vA0();
    if (gameThing_HasModel(self)) {
        fn_8009AEC8(gameThing_AsModel(self), 0);
        fn_8009AF28(gameThing_AsModel(self));
    }
    if (fn_800B24AC(self)) {
        Physics_ZeroVelocity(self);
        Physics_SetKeyframed(self, 1);
    }
    fn_800B1F80(self);
    fn_800B1C80(self);
    self->thingFlags |= 0x20000;
    Physics_SendEvent(self, 1);
    return 1;
}

int gameThing_Enable(register Entity *self, int unused)
{
    if (!gameThing_IsDisabled(self))
        return 0;
    if (!fn_8007F538(self))
        return 0;
    self->renderFlags &= ~0x2;
    fn_800B0738(self);
    if (fn_800B24AC(self)) {
        if (fn_800B23BC(self) || fn_800B23EC(self))
            Physics_SetKeyframed(self, 1);
        else
            Physics_SetKeyframed(self, 0);
        Physics_SetActive(self, 1);
    }
    if (gameThing_HasModel(self)) {
        fn_80097CE8(gameThing_AsModel(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        int r = fn_80097CE8(gameThing_AsModel(self), 0x147, 0, 30.0f, 0, 7.5f, -1.0f);
        if (gameThing_IsActor(self) && Actor_GetController(gameThing_AsActor(self)) && r > 0) {
            Controller_StartTimer2(Actor_GetController(gameThing_AsActor(self)), r);
            Controller_StartTimer(Actor_GetController(gameThing_AsActor(self)), r);
        }
        fn_8010CDCC(gameThing_AsModel(self), 0, 0, 0, 0, 0, 0);
        if (fn_8009AD80(gameThing_AsModel(self)))
            fn_80445048(fn_8009AD80(gameThing_AsModel(self)));
    }
    fn_800B1BF0(self);
    if (fn_800B2114(self))
        Physics_SendEvent(self, 2);
    else
        Physics_CreateComponents(self, self->physModel);
    if (gameThing_IsActor(self)) {
        fn_80031048(gameThing_AsActor(self), 1.0f, 1.0f, 0, 1);
        if (fn_80085980(gameThing_AsActor(self)))
            fn_80134804(fn_80085980(gameThing_AsActor(self)));
    }
    self->thingFlags &= ~0x20000;
    fn_8007F690(self);
    return 1;
}

// 0x8048BA44: an inline function's pool no code reads
__asm__(".section .rodata\n\t.float 1.0\n\t.text");

void fn_800B0504(register Entity *self)
{
    if (self->thingFlags & 0x8000000)
        self->thingFlags |= 0x40;
}

int fn_800B0540(register Entity *self)
{
    if (gameThing_HasModel(self) && fn_8009AE00(gameThing_AsModel(self)))
        return 0;
    if (gameThing_IsProp(self) && fn_800B1D78(self) && !fn_800B0FE8(self) && !fn_800B1048(self) && !fn_800B1F54(self)) {
        for (Effect *fx = self->effects; fx; fx = fx->next) {
            if (!fx->v200())
                return 0;
        }
        return 1;
    }
    return 0;
}

void fn_800B0690(register Entity *self, int arg)
{
    if (!arg)
        return;
    for (Effect *fx = self->effects; fx; fx = fx->next)
        fx->v130(arg, 0);
}

void fn_800B0738(register Entity *self)
{
    if (!fn_800B24AC(self))
        return;
    if (!fn_800B13A8(self))
        return;
    if (self->f190)
        fn_80070074(self->f190);
    self->thingFlags &= ~0x200;
    Body_UpdateFilter(fn_800B24AC(self), 0, 0);
    fn_800654E4(self);
}

void fn_800B07DC(register Entity *self, int arg)
{
    if (!fn_800B24AC(self))
        return;
    if (fn_800B13A8(self))
        return;
    self->thingFlags |= 0x200;
    Body_UpdateFilter(fn_800B24AC(self), 1, 1);
    if (arg)
        fn_80065634(self);
}

void fn_800B087C(register Entity *self, void *a, int b)
{
    if (fn_800B1DB4(self))
        fn_80076004(self, a, b);
    fn_8007EE5C(self, a, b);
}

void fn_800B08E8(register Entity *self, int arg)
{
    if (fn_800B10D8(self)) {
        gameThing_Disable(self, 1);
    } else {
        Body_RemoveFromWorld(arg);
        gameThing_Remove(self, 0, 0);
    }
}

void fn_800B0958(register Entity *self, Vector *out)
{
    if (fn_800B1288(self) && gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self))) {
        fn_801A4AB4(fn_8009AD80(gameThing_AsModel(self)), 0, out);
    } else {
        Vector_Copy(out, fn_800B1724(self));
        out->z += self->height * 0.5f;
    }
}

float fn_800B0A3C(register Entity *self)
{
    Vector a;
    Vector b;
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self)) && fn_801A5104(fn_8009AD80(gameThing_AsModel(self)), 0x15, 1, &a, 0) && fn_801A5104(fn_8009AD80(gameThing_AsModel(self)), 0x15, 2, &b, 0))
        return Vector_Distance(&a, &b) * 0.5f;
    return fn_800B2670(self);
}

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

int gameThing_IsPlayerChar(register Entity *self)
{
    return self->kind == 7;
}

int gameThing_IsActor(register Entity *self)
{
    return self->kind == 0 || gameThing_IsPlayerChar(self);
}

int gameThing_IsProp(register Entity *self)
{
    return self->kind == 2;
}

int fn_800B0CFC(register Entity *self)
{
    return self->kind == 16 || gameThing_IsProp(self);
}

int gameThing_IsRegion(register Entity *self)
{
    return self->kind == 3;
}

int gameThing_IsProjectile(register Entity *self)
{
    return self->kind == 4;
}

int fn_800B0DDC(register Entity *self)
{
    return self->kind == 8;
}

int gameThing_IsSensor(register Entity *self)
{
    return self->kind == 12;
}

int gameThing_IsActorK(register Entity *self)
{
    return self->kind == 15 || gameThing_IsActor(self) || gameThing_IsProp(self) || gameThing_IsProjectile(self) || fn_800B0DDC(self) || gameThing_IsSensor(self);
}

int gameThing_HasModel(register Entity *self)
{
    return self->kind == 14 || gameThing_IsActorK(self) || gameThing_IsRegion(self);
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

int gameThing_IsRemoved(register Entity *self)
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

int gameThing_IsDisabled(register Entity *self)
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

int gameThing_TracksSectors(register Entity *self)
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

int gameThing_GetHandle(register Entity *self)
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

Prop *gameThing_AsProp(register Entity *self)
{
    return (Prop *)self;
}

Actor *gameThing_AsActor(register Entity *self)
{
    return (Actor *)self;
}

Actor *gameThing_AsPlayerChar(register Entity *self)
{
    return (Actor *)self;
}

Projectile *gameThing_AsProjectile(register Entity *self)
{
    return (Projectile *)self;
}

void *fn_800B1518(register void *self)
{
    return self;
}

void *fn_800B1540(register void *self)
{
    return self;
}

Model *gameThing_AsModel(register Entity *self)
{
    return (Model *)self;
}

void *gameThing_AsActorK(register void *self)
{
    return self;
}

Region *fn_800B15B8(register Entity *self)
{
    return (Region *)self;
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

Vector *fn_800B1724(register Entity *self)
{
    return (Vector *)&self->mtx[3];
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

World *fn_800B1A98(register Entity *self)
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

Sector *fn_800B1CC8(register Entity *self)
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

HavokBody *fn_800B24AC(register Entity *self)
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

float gameThing_GetHeight(register Entity *self)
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
