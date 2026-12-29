// Ragdolls: the component, its bodies and constraints, and its contact sounds (docs/physics.md row 13).

inline int sn_return_decl(int a) { return a; }

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

struct Row {
    float x, y, z, w;
};

struct Matrix44 {
    Row r[4];
};

class Matrix
{
public:
    Row r[4];
    Matrix() __asm__("fn_8042D7B0");
} __attribute__((aligned(8)));

class Vec4
{
public:
    float x, y, z, w;
    Vec4(const void *v) __asm__("fn_804362D4");
    Vec4(const Vec4 &v) __asm__("fn_80436370");
} __attribute__((aligned(8)));

class Mat3
{
public:
    float m[12];
    Mat3() __asm__("fn_8043B9AC");
    void Set(const Vec4 &a, const Vec4 &b, const Vec4 &c) __asm__("fn_8043BAD8");
} __attribute__((aligned(8)));

class Quat
{
public:
    float x, y, z, w;
    Quat() __asm__("fn_8043B914");
    Quat(const Mat3 &m) __asm__("fn_8043BBF8");
} __attribute__((aligned(8)));

class Placement // a ray's hit record
{
public:
    char d[0x40];
    Placement();
} __attribute__((aligned(8)));

// A shape's mass properties
class Extent
{
public:
    float f0;
    float mass;
    char pad8[8];
    char center[0x10];  // +0x10
    char inertia[0x30]; // +0x20
    Extent();
} __attribute__((aligned(8)));

class Shape
{
public:
    virtual ~Shape();
};

class SphereShape : public Shape
{
public:
    char pad4[0xC];
    static void *operator new(unsigned size) __asm__("fn_802E7644");
    SphereShape(float radius) __asm__("fn_802EFCD0");
};

class OffsetShape : public Shape
{
public:
    char pad4[0x2C];
    static void *operator new(unsigned size) __asm__("fn_802EBF14");
    OffsetShape(Shape *shape, const Vec4 &offset) __asm__("fn_802EBF7C");
};

class BodyInfo
{
public:
    int f0;
    Shape *shape;
    char pad8[8];
    char pos[0x10];     // +0x10
    char rot[0x10];     // +0x20
    char pad30[0x20];
    char inertia[0x30]; // +0x50
    char center[0x10];  // +0x80
    float mass;         // +0x90
    float velDrag;
    float rotDrag;
    float friction;
    float elasticity;
    char padA4[0xC];
    char motion;        // +0xB0
    char fB1;
    char fB2;
    char fB3;
    char padB4[0xC];
    BodyInfo() __asm__("fn_80319314");
} __attribute__((aligned(8)));

struct BodyBase {
    char d[0xC4];
};

class Body : public BodyBase
{
public:
    static void *operator new(unsigned size) __asm__("fn_803178E8");
    Body(BodyInfo &info) __asm__("fn_8031844C");
};

class PointData
{
public:
    char d[0x30];
    static void *operator new(unsigned size) __asm__("fn_80310640");
    PointData() __asm__("fn_80310E8C");
};

class Constraint
{
public:
    char d[0x28];
    static void *operator new(unsigned size) __asm__("fn_803108A8");
    Constraint(Body *a, Body *b, PointData *data, int c) __asm__("fn_80310928");
};

struct Skeleton;

struct Ent {
    char pad0[0x2C];
    unsigned int flags;  // +0x2C
    char pad30[0x78 - 0x30];
    Row mtx[4];          // +0x78
    char padB8[0x174 - 0xB8];
    Skeleton *physModel; // +0x174
    char pad178[0x198 - 0x178];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void GetCenter(Vector *out, int a); // +0x30, a guess
};

struct Rig {
    char pad0[0x64];
    Matrix44 *pose; // +0x64
    char pad68[0xB0 - 0x68];
    struct Animator *anim; // +0xB0
};

struct Animator {
    char pad0[0x84];
    Row *rot; // +0x84
    Row *pos;
};

struct Actor : Ent {
    char pad19C[0x1BC - 0x19C];
    Rig *rig;            // +0x1BC
    char pad1C0[0x304 - 0x1C0];
    unsigned int f304;
};

struct Anim {
    char pad0[0x2C];
    float f2C;
    float f30;
    char pad34[0x44 - 0x34];
    int f44; // the clip
};

struct Item;
class Iface;
struct Bone;

class DefBase
{
public:
    char d[0x58];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
};

// The base of the constraint classes (Game/fn_8005AD18.cpp)
class Def : public DefBase
{
public:
    virtual int SetOwn(int prop, char *value);
    virtual void GetFlags(Bone *bone, int *flag); // +0x100
    virtual float GetMass(Iface &owner, Bone *bone, BodyInfo *info, int *noInertia); // +0x108
    virtual void BodyMade(Iface &owner, Item *item); // +0x110
    virtual Constraint *MakeConstraint(Body *a, Body *b, Matrix *m); // +0x118
    virtual void Make(Iface &owner, Item *item, Mat3 *rot); // +0x120
};

struct Bone {
    Def *def;
    char pad4[0x48 - 4];
    unsigned char index; // +0x48
    char pad49[0x5C - 0x49];
};

struct Node { // 0x30 bytes
    Row pos;
    Row unbind;          // +0x10
    signed char parent;  // +0x20
    unsigned char type;  // 1, 11 and 12 can be the root
    char pad22[0x30 - 0x22];
};

struct Skeleton {
    char pad0[4];
    unsigned char boneCount;
    char pad5[4];
    unsigned char nodeCount; // +0x9
    char padA[0x18 - 0xA];
    Bone *bones;             // +0x18
    char pad1C[0x80 - 0x1C];
    Node *nodes;             // +0x80
    char pad84[0x8C - 0x84];
    char name[0x20];         // +0x8C
};

struct Item {
    Body *body;
    Bone *bone;
    Constraint *constraint;
    Body *body2;
    Item *f10;
    Item *f14;
    unsigned short flags; // +0x18
    float f1C;
    float f20;
};

struct RagItem : Item {
    float blend; // +0x24
};

struct BodyArray {
    BodyBase **data;
    int size;
    int capacity;
};

// The component as its constraints see it
class Iface
{
public:
    virtual Skeleton *GetSkeleton();         // +0x8
    virtual Rig *GetRig();                   // +0x10
    virtual unsigned short GetCount();       // +0x18
    virtual Item *GetItem(unsigned short i); // +0x20
    virtual Ent *GetEntity();                // +0x28
};

struct ContactEvent {
    void *a;
    void *b;
    char pad8[8];
    void *point; // +0x10
    char pad14[4];
    float speed; // +0x18
};

class ContactListener
{
public:
    virtual void ContactAdded(ContactEvent *event);
    virtual void v10(void *event);
    virtual void v18(void *event);
    virtual void v20(void *event);
    virtual ~ContactListener();
};

// Plays the sounds of a ragdoll's contacts
class Listener : public ContactListener
{
public:
    Ent *ent;                // +0x4
    unsigned int quietUntil;
    Listener(Ent *e) __asm__("fn_80074584");
};

class ComponentBase
{
public:
    Ent *ent;
    ComponentBase *next;
    int f8;
    int type;
    virtual ~ComponentBase();
    virtual void Update();                                            // +0x10
    virtual void Event(int event);                                    // +0x18
    virtual void HitTest(void *query, int mask, int *out);            // +0x20
    virtual int Struck(Vector *from, Vector *dir, float len, Vector *v); // +0x28
    virtual void Impulse(Vector *v, int scale, Vector *at);           // +0x30
    virtual int Blast(void *center, float f, float force);            // +0x38
};

class Ragdoll : public ComponentBase, public Iface
{
public:
    int on;                    // +0x18
    Skeleton *skel;
    RagItem items[18];         // +0x20
    unsigned short count;      // +0x2F0
    Item *root;
    ContactListener *listener; // +0x2F8
    int holder;                // +0x2FC, a handle
    int holderBone;
    unsigned short holderPoint;
    int f308;
    Constraint *grip;          // +0x30C
    Body *gripBody;
    int reaching;              // +0x314
    Def *gripDef;
    int blending;              // +0x31C
    unsigned short f320;       // picks the clip that follows the blend
    unsigned short frames;     // +0x322
    Ragdoll(Ent *e, Skeleton *skel) __asm__("Ragdoll_Init");
};

class World;

extern World *lbl_8066B834 __attribute__((section(".sdata"))); // the main world
extern Matrix44 lbl_8054A130[192]; // a pose
extern char lbl_80593BE8[]; // the game clock
extern char lbl_804F4558[]; // vtables
extern char lbl_804F45A0[];
extern char lbl_804F45E8[];

extern "C" {
void *memset(void *p, int c, unsigned long n);
void *memcpy(void *dst, const void *src, unsigned n);

float Clock_GetGameDelta(void *clock);
unsigned int Clock_GetGameMs(void *clock);
float fn_8043B3B0(void *clock);
void Matrix_Copy(void *dst, void *src);
void Matrix_Identity(void *m);
void Vector_Add(void *out, void *a, void *b);
void Vector_AddScaled(void *out, void *a, void *b, float s);
void Vector_AddScaledTo(Vector *v, Vector *dir, float s);
void Vector_Copy(void *dst, void *src);
float Vector_Dot(void *a, void *b);
void Vector_Lerp(Vector *out, Vector *a, Vector *b, float t);
void Vector_Negate(void *dst, void *src);
void Vector_Normalize(Vector *v);
float Vector_NormalizeLen(Vector *v);
void Vector_Scale(Vector *out, Vector *v, float s);
void Vector_Sub(void *out, void *a, void *b);
void Vector_SubFrom(Vector *v, Vector *a);

Actor *gameThing_AsActor(Ent *e);
Ent *gameThing_AsModel(Ent *e);
Ent *gameThing_FromHandle(int handle);
int gameThing_GetHandle(Ent *e);
int gameThing_HasModel(Ent *e);
int gameThing_IsActor(Ent *e);
int gameThing_IsProjectile(Ent *e);

unsigned int fn_80048C14(Placement *p, int v);
int fn_8004B60C(Body *b, void *from, void *dir, float len, Placement *hit);
int fn_8004BBA8(Body *b, Vector *pos, void *center, float f, float g, int z, Vector *vel, Vector *rot);
Item *fn_8005D704(Iface &self, char bone);
int fn_8005DA1C(Iface &self, Bone *bone, unsigned short kind, Matrix *out);
Body *fn_8005DB0C(Iface &self, Matrix *m, void *pos, Item *item);
void fn_8005E0C4(Iface &self, Matrix44 *pose, int animate);
void fn_8005E85C(Item *item);
float fn_80060D5C(Def *self);
unsigned short fn_80060DE4(Def *self);
void *fn_80060E6C(Def *self);
unsigned short fn_80060E98(Def *self);
int fn_80060EFC(Def *self);
int ConstraintDef_IsRagdollOnly(Def *self);
int fn_80061000(Def *self);
void *fn_80064A68(void *tmpl, Ent *e, void *mesh, unsigned char part, Shape *shape, Row *mtx, Extent *extent, int still, int a, int b, int c);
void Physics_SetKeyframed(Ent *e, int on);
int Physics_GetVelocity(Ent *e, Vector *v);
ComponentBase *Physics_FindComponent(Ent *e, int type);
void fn_80067790(ComponentBase *self);
void Physics_SendEvent(Ent *e, int event);
Shape *Shape_FromPart(Bone *bone, int center, void *scale);
void Body_RemoveFromWorld(Body *b);
void Body_Destroy(Body *b);
void Constraint_RemoveFromWorld(Constraint *c);
int Constraint_IsInWorld(Constraint *c);
void Body_SetEntity(Body *b, Ent *e);
Ent *Body_GetEntity(Body *b);
void fn_8006BE20(Body *b, int v);
void Contact_GetNormal(Vector *out, ContactEvent *event, int side, int c);
void fn_8006EBFC(Body *b, void *m, float down, float dt);
void *fn_800775B4(char *name, int flag, unsigned short cap);
void *fn_8007766C(char *name, int create, int flag, unsigned short cap);
void fn_80077A2C(void *entry, Shape *shape, char *name, unsigned char kind, unsigned short sub, float f, Extent *extent);
int fn_80077D0C(void *entry, unsigned char kind);
void fn_80078068(void *found, Extent *extent, float mass);
int fn_8008582C(Actor *a);
int fn_80085D6C(Ent *e);
int fn_80085EBC(Ent *e);
void fn_800863DC(Actor *a, int bits);
int fn_80097CE8(Ent *model, int a, int mode, float speed, int set, float blend, float f);
unsigned int fn_8009ABC0(Ent *model);
Rig *fn_8009AD80(Ent *model);
void fn_8009AEC8(Ent *model, int a);
Anim *fn_8009AF80(Ent *model);
void fn_800B0738(Ent *e);
void fn_800B07DC(Ent *e, int a);
Row *fn_800B1668(Ent *e);
int fn_800B1F54(Ent *e);
void fn_800B1F80(Ent *e);
void fn_800B1FA8(Ent *e, int ms);
int fn_800B2324(Ent *e);
Body *fn_800B24AC(Ent *e);
float fn_800B24D8(Ent *e);
void fn_8019BA58(Anim *anim, int force, int root, int noTargets);
void fn_8019E0B4(Anim *anim);
void clearX__7Actor60(Anim *anim);
float fn_801A02EC(Bone *bone);
void fn_801A3600(Skeleton *skel, unsigned short index, Vector *out);
void fn_801A479C(Rig *rig, Row *world, int force);
int fn_801A4F78(Rig *rig, unsigned char kind, unsigned short index, Matrix *out, void *world);
DefBase *fn_80234BC4(char *name);
int fn_80236760(Def *def);

void fn_802E769C(Shape *shape, int data);
BodyBase *fn_803108F8(Constraint *c);
BodyBase *fn_80310900(Constraint *c);
void fn_80310ED8(PointData *data, void *a, void *b, const Vec4 &at);
float fn_80318E1C(Body *b);
void *fn_80318E84(Body *b);
void *fn_80318E90(Body *b);
void *fn_80318E9C(Body *b);
const void *fn_80318EA8(Body *b);
void *fn_80318EB4(Body *b);
const Vec4 &fn_80318EC0(Body *b);
void fn_80318ECC(Body *b, const Vec4 &v);
void fn_80318F1C(Body *b, const Vec4 &v, const Vec4 &at);
void fn_80318F74(Body *b, const Vec4 &v);
void fn_80319074(Body *b, const Vec4 &v);
void fn_803190C4(Body *b, const Vec4 &v);
void fn_80325EC8(World *world, BodyBase **bodies, int count, int a);
void fn_8037BA8C(void *q, const Mat3 &m);
void fn_80383F14(Shape *shape, float mass, Extent *extent);

float *fn_8042FB28(Vector *v);
float fn_80434040(Vector *v);
void fn_80434BA4(void *dst, void *src);
float fn_80434E0C(Placement *hit);
void fn_80435530(Vector *v, float s);
void fn_8043570C(void *out, void *a, void *b);
void fn_8043632C(void *dst, const Vec4 &src);
void fn_804363F0(void *dst, const Vec4 &v);
void fn_80436454(Vec4 *v, float s);
float fn_804365A0(Vec4 *v);
void *fn_80436658(void *transform);
void *fn_80436684(void *point);
void *fn_80436754(void *collidable);
void *fn_804367A8(void *collidable);
Def *fn_80437A08(Item *item);
void fn_8043B244(Rig *rig, unsigned char part);
Row *fn_8043B80C(Rig *rig, int bone);
void fn_8043B878(void *object);
float fn_8043BA58(void *v);
void fn_8043BB40(void *dst, void *src);
const Vec4 &fn_8043BBD0(Quat *q);
void *fn_8043BEB8(void *transform, int axis);
void fn_8043BFBC(ComponentBase *self);
void fn_8043BFF0(ComponentBase *self, int inChrg);
Ent *fn_8043C048(ComponentBase *self);
int fn_8043C074(Body *b);
void fn_8043C134(Constraint *c, int second);
void fn_8043C18C(Body *b, int second);
int fn_8043C3C0(Bone *bone);
void fn_8043C4A0(Iface &iface);
Shape *fn_8043D544(void *found);
void *fn_8043D6CC(Rig *rig);
void fn_8043DB70(void *self);
void fn_8043DFDC(ComponentBase *self, Ent *e);
void fn_8043EC9C(void *p, int v);
int fn_804405E0(BodyArray *a);
void fn_80440B38(BodyArray *a);
void fn_80440E9C(void *self);
float fn_80440EDC(Vector *v);
void fn_80440F30(void *m, void *v);
void fn_80440FFC(Row *q, Matrix *m);
void *fn_80441334(Rig *rig, int i);
void fn_80441370(Rig *rig, int on);
int fn_804413B8(Rig *rig);
float fn_804413EC(Quat *q);
void fn_80441438(Quat *out, const Quat &a, const Quat &b);
void fn_80441564(Quat *out, void *q);
int fn_804415C8(void *found);
int fn_804415F8(void *found);
unsigned short fn_80441628(void *entry);
void *fn_80441674(void *entry, int i);
int fn_804416C4(Item *item);
void fn_80441738(BodyArray *a, int inChrg);
void fn_80441788(BodyArray *a, int count);
void fn_80441810(BodyArray *a, BodyBase *const &b);
BodyBase **fn_80441894(BodyArray *a, int i);

Ragdoll *Ragdoll_Find(register Ent *self);
void fn_80070D4C(register Ragdoll *self);
int fn_80070EF4(register Ragdoll *self);
void fn_80071C9C(register Ragdoll *self);
void fn_80071F60(register Ragdoll *self);
void fn_80072034(register Ragdoll *self, Rig *rig);
Ragdoll *Ragdoll_Create(Ent *e, Ent *from, float force, Vector *pos, Vector *dir);
void fn_80073240(register Ragdoll *self, Rig *rig);
int fn_80073B68(register Ragdoll *self, Vector *a, Vector *dir, Vector *from, unsigned short kind, char *name);
void fn_80073ECC(register Ragdoll *self, Vector *v);
void fn_80074000(register Ragdoll *self);
int fn_80074678(register Ragdoll *self);

int Ragdoll_Start(register Ent *self, Ent *from, float force, Vector *pos, Vector *dir, Vector *vel)
{
    if (fn_80085EBC(self))
        return 1;
    Vector carried;
    memset(&carried, 0, 0x10);
    if (vel)
        Vector_Copy(&carried, vel);
    else
        Physics_GetVelocity(self, &carried);
    Ragdoll *rag = Ragdoll_Find(self);
    if (!rag) {
        rag = Ragdoll_Create(self, from, force, pos, dir);
        if (!rag)
            return 0;
    } else {
        rag->Event(3);
    }
    Vector impulse;
    memset(&impulse, 0, 0x10);
    if (from && gameThing_IsProjectile(from) && fn_800B24AC(from)) {
        fn_80434BA4(&impulse, fn_80318EB4(fn_800B24AC(from)));
    } else if (dir) {
        Vector_Scale(&impulse, dir, MIN(force * 50.0f, fn_800B24D8(self) * 3.0f));
    } else if (pos) {
        Vector away;
        self->GetCenter(&away, 0);
        Vector_SubFrom(&away, pos);
        fn_8042FB28(&away)[2] = fn_8042FB28(&away)[2] < 0.0f ? 0.0f : fn_8042FB28(&away)[2];
        Vector_Normalize(&away);
        Vector_Scale(&impulse, &away, MIN(force * 50.0f, fn_800B24D8(self) * 3.0f));
    }
    if (impulse.x != 0.0f || impulse.y != 0.0f || impulse.z != 0.0f) {
        if (pos && dir)
            rag->Struck(pos, dir, 100.0f, &impulse);
        else
            rag->Impulse(&impulse, 0, 0);
    }
    if (carried.x != 0.0f || carried.y != 0.0f || carried.z != 0.0f)
        rag->Impulse(&carried, 1, 0);
    Physics_SendEvent(self, 5);
    return 1;
}

void Ragdoll_End(register Ent *self)
{
    if (!fn_80085EBC(self))
        return;
    Ragdoll *rag = Ragdoll_Find(self);
    if (!rag)
        return;
    rag->Event(4);
}

Ragdoll *Ragdoll_Find(register Ent *self)
{
    return (Ragdoll *)Physics_FindComponent(self, 3);
}

void fn_80070814(register Actor *self)
{
    Ragdoll *rag = Ragdoll_Find(self);
    if (!rag)
        return;
    fn_80072034(rag, self->rig);
}

void fn_80070870(register Ent *self)
{
    if (!self->physModel)
        return;
    void *entry = fn_8007766C(self->physModel->name, 0, 0, 0x40);
    if (entry) {
        if (fn_80077D0C(entry, 2))
            return;
    } else {
        entry = fn_800775B4(self->physModel->name, fn_800B2324(self), self->physModel->boneCount);
    }
    Extent extent;
    Bone *bone;
    Def *def;
    Shape *shape;
    int flag;
    unsigned int made = 0;
    unsigned int i;
    for (i = 0; i < self->physModel->boneCount; i++) {
        bone = &self->physModel->bones[i];
        if (fn_8043C3C0(bone))
            continue;
        if (fn_80236760(bone->def) != 0xF)
            continue;
        def = bone->def;
        if (!ConstraintDef_IsRagdollOnly(def))
            continue;
        flag = 0;
        def->GetFlags(bone, &flag);
        if (fn_80060EFC(def)) {
            shape = Shape_FromPart(bone, flag, 0);
        } else {
            SphereShape *sphere = new SphereShape(fn_801A02EC(bone));
            if (flag) {
                shape = sphere;
            } else {
                Vector offset;
                fn_801A3600(self->physModel, bone->index, &offset);
                OffsetShape *moved = new OffsetShape(sphere, Vec4(fn_8042FB28(&offset)));
                fn_8043B878(sphere);
                shape = moved;
            }
        }
        fn_80383F14(shape, 1.0f, &extent);
        fn_802E769C(shape, i);
        if (shape)
            fn_80077A2C(entry, shape, 0, 2, (unsigned short)i, 0.0f, &extent);
        made++;
        if (made > 17)
            break;
    }
}

Ragdoll *Ragdoll_Init(register Ragdoll *self, Ent *e, Skeleton *skel)
{
    fn_8043BFBC(self);
    fn_8043C4A0(*self);
    ((void **)self)[5] = lbl_804F4558;
    ((void **)self)[4] = lbl_804F45A0;
    self->type = 3;
    self->ent = e;
    self->skel = skel;
    self->count = 0;
    self->on = 1;
    self->holder = 0;
    self->grip = 0;
    self->gripBody = 0;
    self->blending = 0;
    self->listener = new Listener(gameThing_AsModel(e));
    return self;
}

void fn_80070C90(register Ragdoll *self, int inChrg)
{
    ((void **)self)[5] = lbl_804F4558;
    ((void **)self)[4] = lbl_804F45A0;
    fn_80067790(self);
    fn_80070D4C(self);
    if (self->listener)
        delete self->listener;
    fn_8043BFF0(self, inChrg);
}

void fn_80070D4C(register Ragdoll *self)
{
    if (fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_80441370(fn_8009AD80(gameThing_AsModel(self->ent)), 0);
    fn_800863DC(gameThing_AsActor(self->ent), 0x10000);
    fn_80073ECC(self, 0);
    Item *item;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->constraint) {
            if (Constraint_IsInWorld(item->constraint))
                Constraint_RemoveFromWorld(item->constraint);
            fn_8043B878(item->constraint);
        }
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        Body_Destroy(item->body);
        if (item->body2)
            Body_Destroy(item->body2);
    }
    self->count = 0;
}

int fn_80070EF4(register Ragdoll *self)
{
    unsigned short i;
    Extent extent;
    memcpy(lbl_8054A130, self->GetRig()->pose, fn_804413B8(self->GetRig()) * sizeof(Matrix44));
    int clip = fn_8009AF80(gameThing_AsModel(self->ent))->f44;
    float f30 = fn_8009AF80(gameThing_AsModel(self->ent))->f30;
    float f2C = fn_8009AF80(gameThing_AsModel(self->ent))->f2C;
    fn_8019E0B4(fn_8009AF80(gameThing_AsModel(self->ent)));
    fn_80097CE8(gameThing_AsModel(self->ent), 0x129, 0, 30.0f, 0, 7.5f, -1.0f);
    clearX__7Actor60(fn_8009AF80(gameThing_AsModel(self->ent)));
    fn_8019BA58(fn_8009AF80(gameThing_AsModel(self->ent)), 1, 0, 0);
    fn_801A479C(fn_8009AD80(gameThing_AsModel(self->ent)), self->ent->mtx, 1);
    void *entry = fn_8007766C(self->skel->name, 1, 0, 0x40);
    BodyInfo info;
    info.elasticity = 0.1f;
    info.f0 = 0x2000;
    if (gameThing_IsActor(self->ent) && !fn_8008582C(gameThing_AsActor(self->ent)))
        fn_8043EC9C(&info.fB3, 4);
    void *found;
    Bone *bone;
    Def *def;
    Item *item;
    Item *first = 0;
    Item *third = 0;
    Item *second = 0;
    int type;
    Shape *shape;
    Body *body;
    Row *m;
    Mat3 rot;
    float mass;
    int noInertia;
    for (i = 0; i < fn_80441628(entry); i++) {
        found = fn_80441674(entry, i);
        if (fn_804415C8(found) != 2)
            continue;
        bone = &self->skel->bones[fn_804415F8(found)];
        def = bone->def;
        shape = fn_8043D544(found);
        if (fn_80060E6C(def)) {
            fn_80078068(found, &extent, fn_80060D5C(def));
            fn_80064A68(fn_80060E6C(def), fn_8043C048(self), fn_8043D6CC(self->GetRig()), fn_80060E98(def), shape, 0, &extent, 1, 0, 0, 0);
            fn_8043B244(self->GetRig(), fn_80060E98(def));
            continue;
        }
        noInertia = 0;
        mass = def->GetMass(*self, bone, &info, &noInertia);
        fn_80078068(found, &extent, mass);
        info.mass = extent.mass;
        fn_8043632C(info.center, *(Vec4 *)extent.center);
        if (!noInertia)
            fn_8043BB40(info.inertia, extent.inertia);
        m = fn_8043B80C(fn_8009AD80(gameThing_AsModel(self->ent)), bone->index);
        fn_8043632C(info.pos, Vec4(&m[3]));
        rot.Set(Vec4(&m[0]), Vec4(&m[1]), Vec4(&m[2]));
        fn_8037BA8C(info.rot, rot);
        info.shape = shape;
        body = new Body(info);
        if (!body) {
            delete shape;
            continue;
        }
        item = &self->items[self->count];
        fn_8005E85C(item);
        item->body = body;
        item->bone = bone;
        Body_SetEntity(body, self->ent);
        fn_8006BE20(body, self->count);
        def->BodyMade(*self, item);
        type = self->skel->nodes[bone->index].type;
        if (type == 1)
            first = item;
        else if (type == 11)
            second = item;
        else if (type == 12)
            third = item;
        self->count++;
        if (self->count > 17)
            break;
    }
    if (!self->count)
        return 0;
    if (!second) {
        if (first)
            second = first;
        else
            second = third;
    }
    if (!third)
        third = second;
    self->root = second;
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        fn_80437A08(made)->Make(*self, made, &rot);
    }
    fn_8009AEC8(gameThing_AsModel(self->ent), 1);
    if (clip > 0) {
        fn_80097CE8(gameThing_AsModel(self->ent), clip, 0, 30.0f, 0, 7.5f, -1.0f);
        fn_8009AF80(gameThing_AsModel(self->ent))->f30 = f30;
        fn_8009AF80(gameThing_AsModel(self->ent))->f2C = f2C;
        clearX__7Actor60(fn_8009AF80(gameThing_AsModel(self->ent)));
    }
    fn_8005E0C4(*self, lbl_8054A130, 1);
    BodyArray bodies;
    fn_80440B38(&bodies);
    fn_80441788(&bodies, self->count + 4);
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->body)
            fn_80441810(&bodies, made->body);
        if (made->body2)
            fn_80441810(&bodies, made->body2);
    }
    fn_80325EC8(lbl_8066B834, fn_80441894(&bodies, 0), fn_804405E0(&bodies), 1);
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->constraint)
            fn_8043C134(made->constraint, 0);
    }
    fn_80441370(fn_8009AD80(gameThing_AsModel(self->ent)), 1);
    fn_80441738(&bodies, 2);
    return 1;
}

void fn_80071A60(register Ragdoll *self, int event)
{
    switch (event) {
    case 3:
        fn_80071F60(self);
        break;
    case 1:
    case 4:
        fn_80071C9C(self);
        break;
    default:
        break;
    }
}

void fn_80071AE4(register Ragdoll *self)
{
    Item *item;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->constraint && Constraint_IsInWorld(item->constraint))
            Constraint_RemoveFromWorld(item->constraint);
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->body && fn_8043C074(item->body))
            Body_RemoveFromWorld(item->body);
        if (item->body2 && fn_8043C074(item->body2))
            Body_RemoveFromWorld(item->body2);
    }
    if (fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_80441370(fn_8009AD80(gameThing_AsModel(self->ent)), 0);
}

void fn_80071C9C(register Ragdoll *self)
{
    if (!self->on)
        return;
    fn_80073ECC(self, 0);
    Physics_SetKeyframed(self->ent, 0);
    fn_800B0738(self->ent);
    self->ent->flags |= 0x80000;
    fn_80071AE4(self);
    gameThing_AsActor(self->ent)->f304 &= ~0x10000;
    self->on = 0;
    Physics_SendEvent(fn_8043C048(self), 6);
}

void fn_80071D5C(register Ragdoll *self)
{
    Item *item;
    unsigned short i;
    memcpy(lbl_8054A130, self->GetRig()->pose, fn_804413B8(self->GetRig()) * sizeof(Matrix44));
    fn_8005E0C4(*self, lbl_8054A130, 1);
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->body)
            fn_8043C18C(item->body, 0);
        if (item->body2)
            fn_8043C18C(item->body2, 0);
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->constraint)
            fn_8043C134(item->constraint, 0);
    }
    fn_80441370(fn_8009AD80(gameThing_AsModel(self->ent)), 1);
}

void fn_80071F60(register Ragdoll *self)
{
    if (self->on)
        return;
    gameThing_AsActor(self->ent)->f304 |= 0x10000;
    gameThing_AsActor(self->ent)->f304 &= ~0x20;
    fn_80071D5C(self);
    Physics_SetKeyframed(self->ent, 1);
    fn_800B07DC(self->ent, 0);
    self->ent->flags &= ~0x80000;
    self->on = 1;
    Physics_SendEvent(fn_8043C048(self), 5);
}

void fn_80072034(register Ragdoll *self, Rig *rig)
{
    if (fn_80074678(self)) {
        fn_80073240(self, rig);
        return;
    }
    fn_80074000(self);
    Animator *anim = rig->anim;
    Item *item;
    Node *node;
    Matrix44 *m;
    Matrix local;
    Vector unbind;
    unsigned int i;
    for (i = 0; i < self->skel->nodeCount; i++) {
        node = &self->skel->nodes[i];
        m = &rig->pose[i];
        item = fn_8005D704(*self, i);
        if (item) {
            void *transform = (void *)fn_80318EA8(item->body);
            fn_80434BA4(&m->r[0], fn_8043BEB8(transform, 0));
            fn_80434BA4(&m->r[1], fn_8043BEB8(transform, 1));
            fn_80434BA4(&m->r[2], fn_8043BEB8(transform, 2));
            fn_80434BA4(&m->r[3], fn_80436658(transform));
            Vector_Negate(&unbind, &node->unbind);
            fn_80440F30(m, &unbind);
        } else {
            Matrix_Identity(&local);
            Vector_Copy(&local.r[3], &node->pos);
            if (node->parent < 0)
                fn_8043570C(m, self->ent->mtx, &local);
            else
                fn_8043570C(m, &rig->pose[node->parent], &local);
        }
        Vector_Copy(fn_80441334(rig, i), &m->r[3]);
    }
    for (i = 0; i < self->skel->nodeCount; i++) {
        node = &self->skel->nodes[i];
        m = &rig->pose[i];
        fn_80440F30(m, &node->unbind);
    }
}

void fn_8007233C(register Ragdoll *self)
{
    if (!self->ent || !self->root)
        return;
    if (fn_80074678(self))
        return;
    fn_80434BA4(&self->ent->mtx[3], fn_80318E84(self->root->body));
}

__asm__(".section .rodata\n\t.float 0, 0.7, 180, 30, 7.5, -1, 0.1, 1, 0.01, -0.1\n\t.text");

void fn_800723D0(register Ragdoll *self, Vector *v, int scale, Vector *at)
{
    Vector impulse;
    float mass;
    float len;
    Item *item;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (!item->body)
            continue;
        mass = fn_80318E1C(item->body);
        if (scale)
            Vector_Scale(&impulse, v, mass);
        else
            Vector_Copy(&impulse, v);
        len = fn_80434040(&impulse);
        if (len > mass * 30.0f)
            fn_80435530(&impulse, mass * 30.0f / len);
        if (at)
            fn_80318F1C(item->body, Vec4(&impulse), Vec4(at));
        else
            fn_80318ECC(item->body, Vec4(&impulse));
    }
}

void fn_800725D4(register Ragdoll *self, Vector *v, int scale)
{
    if (!self->root)
        return;
    float mass = fn_80318E1C(self->root->body);
    Vector impulse;
    if (scale)
        Vector_Scale(&impulse, v, mass);
    else
        Vector_Copy(&impulse, v);
    float len = fn_80434040(&impulse);
    if (len > mass * 30.0f)
        fn_80435530(&impulse, mass * 30.0f / len);
    fn_80318ECC(self->root->body, Vec4(&impulse));
}

int fn_800726FC(register Ragdoll *self, void *center, float radius, float force)
{
    int hit = 0;
    Item *item;
    Vector pos;
    Vector vel;
    Vector rot;
    const float share = force * (4.0f / (unsigned int)self->count);
    float push;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (!item->body)
            continue;
        push = MIN(share, fn_80318E1C(item->body) * 30.0f);
        fn_80434BA4(&pos, fn_80318E84(item->body));
        if (fn_8004BBA8(item->body, &pos, center, radius, push, 1, &vel, &rot)) {
            fn_80318ECC(item->body, Vec4(&vel));
            fn_80318F74(item->body, Vec4(&rot));
            hit = 1;
        }
    }
    return hit;
}

int fn_80072960(register Ragdoll *self, Vector *from, Vector *dir, float len, Vector *v)
{
    int hit = 0;
    Placement p;
    Vector at;
    Item *item;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (!item->body)
            continue;
        if (fn_8004B60C(item->body, from, dir, len, &p)) {
            Vector_AddScaled(&at, from, dir, fn_80434E0C(&p));
            fn_80318F1C(item->body, Vec4(v), Vec4(&at));
            hit = 1;
        }
    }
    return hit;
}

Ragdoll *Ragdoll_Create(Ent *e, Ent *from, float force, Vector *pos, Vector *dir)
{
    if (!e->physModel || !fn_80085D6C(e))
        return 0;
    Ragdoll *rag = new Ragdoll(e, e->physModel);
    if (fn_80070EF4(rag)) {
        fn_8043DFDC(rag, e);
        ((Actor *)e)->f304 |= 0x10000;
        ((Actor *)e)->f304 &= ~0x20;
        Physics_SetKeyframed(e, 1);
        fn_800B07DC(e, 0);
        e->flags &= ~0x80000;
        return rag;
    } else {
        delete rag;
    }
    return 0;
}

#define APPROACH(x, goal, step) \
    ((x) < (goal) ? ((x) + (step) > (goal) ? (goal) : (x) + (step)) : ((x) - (step) < (goal) ? (goal) : (x) - (step)))

int fn_80072C6C(register Ragdoll *self, RagItem *item, Node *node, Matrix *m, Vector *pos)
{
    item->blend = APPROACH(item->blend, 0.5f, Clock_GetGameDelta(lbl_80593BE8) * 0.1f);
    void *transform = (void *)fn_80318EA8(item->body);
    Matrix cur;
    fn_80434BA4(&cur.r[0], fn_8043BEB8(transform, 0));
    fn_80434BA4(&cur.r[1], fn_8043BEB8(transform, 1));
    fn_80434BA4(&cur.r[2], fn_8043BEB8(transform, 2));
    fn_80434BA4(&cur.r[3], fn_80436658(transform));
    Vector unbind;
    Vector_Negate(&unbind, &node->unbind);
    fn_80440F30(&cur, &unbind);
    Vector vel;
    Vector want;
    fn_80434BA4(&vel, fn_80318EB4(item->body));
    Vector_Sub(&want, pos, &cur.r[3]);
    fn_80435530(&want, fn_8043B3B0(lbl_80593BE8));
    float len = fn_80434040(&want);
    if (len > 5.0f)
        fn_80435530(&want, 5.0f / len);
    Vector lin;
    Vector_Lerp(&lin, &vel, &want, item->blend);
    fn_80319074(item->body, Vec4(&lin));
    Vec4 spin = Vec4(fn_80318EC0(item->body));
    Quat q;
    fn_80441564(&q, fn_80318E9C(item->body));
    Mat3 rot;
    rot.Set(Vec4(&m->r[0]), Vec4(&m->r[1]), Vec4(&m->r[2]));
    Quat goal(rot);
    Quat turn;
    fn_80441438(&turn, goal, q);
    Vec4 axis = Vec4(fn_8043BBD0(&turn));
    if (fn_804413EC(&turn) < 0.0f)
        fn_80436454(&axis, -1.0f);
    fn_80436454(&axis, 2.0f * fn_8043B3B0(lbl_80593BE8));
    len = fn_804365A0(&axis);
    if (len > 30.0f)
        fn_80436454(&axis, 5.0f / len);
    fn_80436454(&spin, 1.0f - item->blend);
    fn_80436454(&axis, item->blend);
    Vec4 sum(axis);
    fn_804363F0(&sum, spin);
    fn_803190C4(item->body, sum);
    return fn_80440EDC(&want) < 0.1f && fn_8043BA58(&axis) < 0.1f;
}

void fn_80073240(register Ragdoll *self, Rig *rig)
{
    fn_801A479C(rig, fn_800B1668(fn_8043C048(self)), 0);
    Animator *anim = rig->anim;
    RagItem *item;
    Node *node;
    Matrix44 *m;
    Matrix local;
    Vector unbind;
    unsigned int i;
    int settled = 1;
    float least = 2.0f;
    for (i = 0; i < self->skel->nodeCount; i++) {
        node = &self->skel->nodes[i];
        m = &rig->pose[i];
        item = (RagItem *)fn_8005D704(*self, i);
        if (item) {
            if (fn_804416C4(item)) {
                settled = fn_80072C6C(self, item, node, (Matrix *)m, (Vector *)fn_80441334(rig, i)) && settled;
                if (item->blend < least)
                    least = item->blend;
            }
            void *transform = (void *)fn_80318EA8(item->body);
            fn_80434BA4(&m->r[0], fn_8043BEB8(transform, 0));
            fn_80434BA4(&m->r[1], fn_8043BEB8(transform, 1));
            fn_80434BA4(&m->r[2], fn_8043BEB8(transform, 2));
            fn_80434BA4(&m->r[3], fn_80436658(transform));
            Vector_Negate(&unbind, &node->unbind);
            fn_80440F30(m, &unbind);
        } else {
            fn_80440FFC(&anim->rot[i], &local);
            Vector_Add(&local.r[3], &node->pos, &anim->pos[i]);
            if (node->parent < 0)
                fn_8043570C(m, self->ent->mtx, &local);
            else
                fn_8043570C(m, &rig->pose[node->parent], &local);
        }
        Vector_Copy(fn_80441334(rig, i), &m->r[3]);
    }
    for (i = 0; i < self->skel->nodeCount; i++) {
        node = &self->skel->nodes[i];
        m = &rig->pose[i];
        fn_80440F30(m, &node->unbind);
    }
    if (settled || least >= 0.25f) {
        self->frames++;
        int waiting = 0;
        for (i = 0; i < self->count; i++) {
            item = (RagItem *)self->GetItem(i);
            if (fn_804416C4(item))
                continue;
            if (fn_80060DE4(fn_80437A08(item)) <= self->frames)
                item->flags |= 4;
            waiting = 1;
        }
        if (!waiting) {
            fn_80071C9C(self);
            fn_80097CE8(gameThing_AsModel(fn_8043C048(self)), self->f320 + 0x127, 0, 30.0f, 0, 7.5f, -1.0f);
        }
    }
}

int Ragdoll_AttachToHand(register Ragdoll *self, Ent *by, int bone, unsigned short point, Vector *a, Vector *dir, Vector *from, unsigned short kind, char *name)
{
    if (fn_80074678(self))
        return 0;
    if (self->holder)
        return 0;
    self->holder = gameThing_GetHandle(by);
    self->holderBone = bone;
    self->holderPoint = point;
    self->reaching = 1;
    if (!fn_80073B68(self, a, dir, from, kind, name)) {
        self->holder = 0;
        return 0;
    }
    self->f308 = fn_800B1F54(fn_8043C048(self)) ? 1 : 0;
    fn_800B1F80(fn_8043C048(self));
    return 1;
}

Item *fn_800738B8(register Ragdoll *self, void *pos, float reach, float height, Matrix *out, Vector *dir, Vector *from, unsigned short kind)
{
    Item *best = 0;
    Item *item;
    float dist;
    float bestDist = reach;
    Matrix m;
    Vector ahead;
    Vector to;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (!fn_80061000(fn_80437A08(item)))
            continue;
        if (!item->body || !fn_8043C074(item->body))
            continue;
        if (!fn_8005DA1C(*self, item->bone, kind, &m))
            continue;
        Vector_Sub(&to, pos, &m.r[3]);
        if (ABS(to.z) > height)
            continue;
        dist = fn_80434040(&to);
        if (dist >= bestDist)
            continue;
        if (dir && from) {
            Vector_Sub(&ahead, &m.r[3], from);
            if (Vector_Dot(&ahead, dir) < 0.3f)
                continue;
        }
        best = item;
        bestDist = dist;
        if (out)
            Matrix_Copy(out, &m);
    }
    return best;
}

int fn_80073B68(register Ragdoll *self, Vector *a, Vector *dir, Vector *from, unsigned short kind, char *name)
{
    Ent *by = gameThing_FromHandle(self->holder);
    if (!by)
        return 0;
    Matrix hand;
    if (!(self->holderBone >= 0 && gameThing_HasModel(by) && fn_8009AD80(gameThing_AsModel(by))
          && fn_801A4F78(fn_8009AD80(gameThing_AsModel(by)), self->holderBone, self->holderPoint, &hand, 0)))
        Matrix_Copy(&hand, fn_800B1668(by));
    Matrix grip;
    Item *item = fn_800738B8(self, &hand.r[3], 2.0f, 1.5f, &grip, dir, from, kind);
    if (!item)
        return 0;
    self->gripBody = fn_8005DB0C(*self, &grip, &grip.r[3], item);
    self->grip = 0;
    if (name) {
        self->gripDef = (Def *)fn_80234BC4(name);
        if (self->gripDef && fn_80236760(self->gripDef) == 0xF) {
            Matrix at;
            Matrix_Copy(&at, &hand);
            Vector_Copy(&at.r[3], &grip.r[3]);
            self->grip = self->gripDef->MakeConstraint(item->body, self->gripBody, &at);
        } else {
            self->gripDef = 0;
        }
    }
    if (!self->grip) {
        PointData *data = new PointData;
        fn_80310ED8(data, (void *)fn_80318EA8(item->body), (void *)fn_80318EA8(self->gripBody), Vec4(&grip.r[3]));
        self->grip = new Constraint(item->body, self->gripBody, data, 1);
        fn_8043B878(data);
    }
    fn_8043C18C(self->gripBody, 0);
    fn_8043C134(self->grip, 0);
    return 1;
}

void fn_80073ECC(register Ragdoll *self, Vector *v)
{
    if (!self->holder)
        return;
    if (v) {
        Body *body = fn_803108F8(self->grip) == self->gripBody ? (Body *)fn_80310900(self->grip) : (Body *)fn_803108F8(self->grip);
        fn_80435530(v, fn_80318E1C(body));
        fn_80318ECC(body, Vec4(v));
    }
    if (Constraint_IsInWorld(self->grip))
        Constraint_RemoveFromWorld(self->grip);
    fn_8043B878(self->grip);
    self->grip = 0;
    Body_Destroy(self->gripBody);
    self->gripBody = 0;
    self->holder = 0;
    if (self->f308)
        fn_800B1FA8(fn_8043C048(self), 8000);
}

__asm__(".section .rodata\n\t.float 2, 1.5\n\t.text");

void fn_80074000(register Ragdoll *self)
{
    Ent *by = gameThing_FromHandle(self->holder);
    if (!by) {
        fn_80073ECC(self, 0);
        return;
    }
    Matrix hand;
    if (!(self->holderBone >= 0 && gameThing_HasModel(by) && fn_8009AD80(gameThing_AsModel(by))
          && fn_801A4F78(fn_8009AD80(gameThing_AsModel(by)), self->holderBone, self->holderPoint, &hand, 0)))
        Matrix_Copy(&hand, fn_800B1668(by));
    if (self->reaching) {
        Vector cur;
        fn_80434BA4(&cur, fn_80318E90(self->gripBody));
        Vector to;
        Vector_Sub(&to, &hand.r[3], &cur);
        float len = Vector_NormalizeLen(&to);
        float step = Clock_GetGameDelta(lbl_80593BE8) * 6.0f;
        if (len < step)
            self->reaching = 0;
        else
            Vector_AddScaled(&hand.r[3], &cur, &to, step);
    }
    fn_8006EBFC(self->gripBody, &hand, 0.0f, fn_8043B3B0(lbl_80593BE8));
}

void fn_80074218(register Listener *self, ContactEvent *event)
{
    if (Clock_GetGameMs(lbl_80593BE8) < self->quietUntil)
        return;
    if (ABS(event->speed) < 1.0f)
        return;
    Body *body;
    Body *mine;
    int side;
    Ent *other = Body_GetEntity((Body *)fn_804367A8(fn_80436754(event->a)));
    if (other == self->ent) {
        side = 1;
        mine = (Body *)fn_804367A8(fn_80436754(event->a));
        body = (Body *)fn_804367A8(fn_80436754(event->b));
        other = Body_GetEntity(body);
    } else {
        side = 0;
        mine = (Body *)fn_804367A8(fn_80436754(event->b));
        body = (Body *)fn_804367A8(fn_80436754(event->a));
    }
    if (other && fn_8043BA58(fn_80318EB4(mine)) < fn_8043BA58(fn_80318EB4(body)))
        return;
    int sound = 0; // nothing plays it
    if (other) {
        if (gameThing_HasModel(other))
            sound = fn_8009ABC0(gameThing_AsModel(other));
    } else {
        Vector pos;
        Vector normal;
        Contact_GetNormal(&normal, event, side, 0);
        fn_80434BA4(&pos, fn_80436684(event->point));
        Vector_AddScaledTo(&pos, &normal, -0.1f);
        Placement p;
        if (fn_8004B60C(body, &pos, &normal, 0.2f, &p))
            sound = fn_80048C14(&p, 0);
    }
}

void fn_800744E8(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            register Matrix44 *base;
            register int n;
            register Matrix44 *p;
            base = lbl_8054A130;
            p = lbl_8054A130;
            n = 0xBF;
            if (n != -1) {
                for (;;) {
                    fn_80440E9C(p);
                    p++;
                    n--;
                    if (n == -1)
                        break;
                }
            }
        } else {
        }
    }
}

void *fn_80074584(register Listener *self, register Ent *e)
{
    fn_8043DB70(self);
    *(void **)self = lbl_804F45E8;
    self->ent = e;
    self->quietUntil = 0;
    return self;
}

void fn_800745E0(register void *self, register void *event)
{
}

void fn_80074604(register void *self, register void *event)
{
}

void fn_80074628(register void *self, register void *event)
{
}

int fn_8007464C(register Ragdoll *self)
{
    return self->holder;
}

int fn_80074678(register Ragdoll *self)
{
    return self->blending;
}

Skeleton *fn_800746A4(register Ragdoll *self)
{
    return self->skel;
}

Rig *fn_800746D0(register Ragdoll *self)
{
    return fn_8009AD80(gameThing_AsModel(fn_8043C048(self)));
}

Item *fn_8007472C(register Ragdoll *self, register int i)
{
    return &self->items[i];
}

unsigned short fn_80074764(register Ragdoll *self)
{
    return self->count;
}

Ent *fn_80074794(register Ragdoll *self)
{
    return fn_8043C048(self);
}

void fn_800747D8()
{
    fn_800744E8(1, 65535);
}
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800747D8;

// .rodata 0x80487870-0x804878F8: only a tail inline (fn_80440FFC.cpp) reads it
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.float 1, 0, 1, 0, 1, 1\n\t.size unused_rodata,0x18\n"
        "\t.globl lbl_80487888\n\t.type lbl_80487888,@object\nlbl_80487888:\n"
        "\t.float 1\n\t.size lbl_80487888,4\n"
        "\t.globl lbl_8048788C\n\t.type lbl_8048788C,@object\nlbl_8048788C:\n"
        "\t.4byte 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F99999A, 0x3F4CCCCD\n"
        "\t.4byte 0x40000000, 0x3F000000, 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000, 0x3FA00000\n"
        "\t.4byte 0x3F400000, 0x000007D0, 0x00000000, 0x3F800000, 0x3F800000, 0x00000000\n"
        "\t.4byte 0x00000000, 0x3C8EFA35, 0x00000000, 0x3F000000, 0x40400000, 0x00000000\n"
        "\t.4byte 0x00000000, 0x00000000, 0x00000000\n"
        "\t.size lbl_8048788C,0x6C\n\t.text");

__asm__(".section .bss\n\t.balign 8\n"
        "\t.globl lbl_8054A130\n\t.type lbl_8054A130,@object\nlbl_8054A130:\n\t.space 0x3000\n\t.size lbl_8054A130,0x3000\n"
        "\t.text");
