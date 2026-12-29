// The constraint component and the constraint classes (docs/physics.md rows 4-5).

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

struct Row {
    float x, y, z, w;
};

class Matrix
{
public:
    Row r[4];
    Matrix() __asm__("fn_8042D7B0");
} __attribute__((aligned(8)));

struct Matrix44 {
    Row r[4];
};

class Vec4
{
public:
    float x, y, z, w;
    Vec4() __asm__("fn_80434988");
    Vec4(const void *v) __asm__("fn_804362D4");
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

class Placement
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

// A shape's bounds
class Bounds
{
public:
    float min[4];
    float max[4];
    Bounds() __asm__("fn_8043BF2C");
} __attribute__((aligned(8)));

class Shape
{
public:
    virtual ~Shape();
    virtual void s1();
    virtual void s2();
    virtual void GetBounds(const void *transform, float tolerance, Bounds &out); // +0x20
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
    float f94;
    float f98;
    float f9C;
    float fA0;
    char padA4[0xC];
    char motion[0x10];  // +0xB0
    BodyInfo() __asm__("fn_80319314");
} __attribute__((aligned(8)));

class Body
{
public:
    char d[0xC4];
    static void *operator new(unsigned size) __asm__("fn_803178E8");
    Body(BodyInfo &info) __asm__("fn_8031844C");
};

// What a constraint limits, one class per kind
class ConstraintData
{
public:
    char base[8];
    static void *operator new(unsigned size) __asm__("fn_80310640");
};

class PointData : public ConstraintData
{
public:
    char d[0x28];
    PointData() __asm__("fn_80310E8C");
};

class RagdollData : public ConstraintData
{
public:
    char d[0x88];
    RagdollData() __asm__("fn_80366C90");
};

class HingeData : public ConstraintData
{
public:
    char d[0x58];
    HingeData() __asm__("fn_80311824");
};

class LimitedHingeData : public ConstraintData
{
public:
    char d[0x88];
    LimitedHingeData() __asm__("fn_80311940");
};

class LockedData : public ConstraintData
{
public:
    char d[0x44];
    LockedData() __asm__("fn_80315064");
};

// Fills in a LockedData
class ByteSet
{
public:
    char d[0x20];
    ByteSet();
};

class Constraint
{
public:
    char d[0x28];
    static void *operator new(unsigned size) __asm__("fn_803108A8");
    Constraint(Body *a, Body *b, ConstraintData *data, int c) __asm__("fn_80310928");
};

struct HkBool {
    char v;
};

struct Vec2 {
    float x, y;
};

class EntBase
{
public:
    char pad0[0x30];
    unsigned int f30;
    char pad34[0x78 - 0x34];
    Row m[4]; // +0x78
    char padB8[0x198 - 0xB8];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20();
    virtual int s21(); // +0xB0
};

class DefBase
{
public:
    char d[0x58];
    char *Name() __asm__("fn_8023670C");
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
};

struct Item;
class Iface;
struct Bone;

// The base of the constraint classes
class Def : public DefBase
{
public:
    virtual int SetOwn(int prop, char *value); // +0xF8
    virtual void GetFlags(Bone *bone, int *flag); // +0x100
    virtual float GetMass(Iface &owner, Bone *bone, BodyInfo *info, int *noInertia); // +0x108
    virtual void BodyMade(Iface &owner, Item *item); // +0x110
    virtual Constraint *MakeConstraint(Body *a, Body *b, Matrix *m); // +0x118
    virtual void Make(Iface &owner, Item *item, Mat3 *rot); // +0x120
    virtual int Move(Iface &owner, Item *item, Matrix *m, int force); // +0x128
    virtual int Struck(Iface &owner, Item *item, int a); // +0x130
    int kind;             // +0x5C
    unsigned short flags; // +0x60
    char other[0x20];     // +0x62
    char stand[0x20];     // +0x82
    char breaks[0x20];    // +0xA2
    float mass;           // +0xC4
    int axes[3];
    Vec2 damping;         // +0xD4
    float fDC;
    unsigned short bone;  // +0xE0
    int fE4;
    unsigned short fE8;
    float radius;         // +0xEC
    int fF0;
    void *fF4;
    unsigned short fF8;
};

class DeflectorDef : public Def { public: DeflectorDef() __asm__("fn_80061258"); };
class PointDef : public Def { public: PointDef() __asm__("fn_80061340"); };
class HingeDef : public Def { public: HingeDef() __asm__("fn_800614BC"); };
class LockedDef : public Def { public: LockedDef() __asm__("fn_80061624"); };

class RagdollDef : public Def
{
public:
    char padFC[4];
    Row min; // +0x100
    Row max;
    RagdollDef() __asm__("fn_800613E4");
};

class LimitedHingeDef : public Def
{
public:
    Vec2 limits; // +0xFC
    LimitedHingeDef() __asm__("fn_80061560");
};

struct Bone {
    Def *def;
    char pad4[0x48 - 4];
    unsigned char index; // +0x48
    char pad49[0x5C - 0x49];
};

struct Item {
    Body *body;
    Bone *bone;
    Constraint *constraint;
    Body *body2;
    Item *f10;
    Item *f14;
    unsigned short f18;
    float f1C;
    float f20;
};

struct Model {
    char pad0[4];
    unsigned char boneCount;
    char pad5[0x18 - 5];
    Bone *bones;
    char pad1C[0x8C - 0x1C];
    char name[4]; // +0x8C
};

struct SkeletonBone {
    char pad0[0x21];
    unsigned char parent;
    char pad22[0x30 - 0x22];
};

struct Skeleton {
    char pad0[0x80];
    SkeletonBone *bones;
};

class Rig
{
public:
    char pad0[0x38];
    int f38;
    int f3C;
    char pad40[0x64 - 0x40];
    Matrix44 *pose; // +0x64
    char pad68[0xB0 - 0x68];
    void *anim;     // +0xB0
};

// The component as its constraints see it
class Iface
{
public:
    Iface();
    virtual Skeleton *GetSkeleton();          // +0x8
    virtual Rig *GetRig();                    // +0x10
    virtual unsigned short GetCount();        // +0x18
    virtual Item *GetItem(unsigned short i);  // +0x20
    virtual EntBase *GetEntity();             // +0x28
    virtual void SetOn(int on);               // +0x30
    virtual void SetVelocity(int i, void *v); // +0x38
};

class Component;

class ComponentBase
{
public:
    EntBase *ent;
    Component *next;
    int f8;
    int type;
    ComponentBase();
    virtual void s0();
};

class Component : public ComponentBase, public Iface
{
public:
    Component();
    virtual void s0();
    Row m[4];    // +0x18
    unsigned int flags; // +0x58
    Model *model;
    Item items[15]; // +0x60
    unsigned short count; // +0x27C
    EntBase *f280;
    char pad284[0xC];
    Constraint *f290;
    char pad294[0xB];
    char f29F;
    char f2A0[0x30];
    Row velocity[2]; // +0x2D0
    unsigned int frame; // +0x2F0
    int moving;
    unsigned int movingUntil;
};

extern int lbl_8066C7D8 __attribute__((section(".sbss"))); // the frame counter
extern char lbl_80593BE8[]; // the game clock
extern char *lbl_8066B83C __attribute__((section(".sdata")));
extern char *lbl_8066B840 __attribute__((section(".sdata")));
extern char *lbl_8066B844 __attribute__((section(".sdata")));
extern char lbl_804F3388[];
extern char lbl_804F34C8[];
extern char lbl_804F3608[];
extern char lbl_804F3748[];
extern char lbl_804F3888[];
extern char lbl_804F39C8[];
extern char lbl_804F3B08[];
extern char lbl_804F3C48[];
extern char lbl_804F3C90[];

extern "C" {
typedef void *Factory();
typedef void PoseCallback(void *pose, void *self);

void *memset(void *p, int v, unsigned long n);
int stricmp(const char *a, const char *b);
char *strncpy(char *dst, const char *src, unsigned long n);
char *strtok(char *s, const char *sep);
int sscanf(const char *s, const char *fmt, ...);
double atof(const char *s);
int atoi(const char *s);
void Vec2_Init(Vec2 *v);
void Vec2_Set(Vec2 *v, float x, float y);
void __7Segment(void *s);
void Vector_Copy(void *dst, void *src);
void Matrix_Identity(void *m);
void __6Vector(void *v);
void Vector_Sub(void *out, void *a, void *b);
float Vector_NormalizeLen(Vector *v);
void Vector_AddScaled(void *out, void *a, void *b, float s);
void Matrix_Copy(void *dst, void *src);
unsigned int Clock_GetGameMs(void *clock);

void fn_8023431C(const char *name, Factory *factory);
Factory fn_8043C514, ConstraintDef_NewDeflector, ConstraintDef_NewP2P, ConstraintDef_NewRagdoll, fn_8043C5A4, ConstraintDef_NewHinge, ConstraintDef_NewLimitedHinge, ConstraintDef_NewLocked;

int gameThing_HasModel(EntBase *e);
void *gameThing_AsModel(EntBase *e);
int gameThing_IsDisabled(EntBase *e);
void *fn_800B1668(EntBase *e);
void *fn_800B1724(EntBase *e);
void *fn_8009AF80(void *model);
int fn_8009AFC8(void *model);
int fn_8009B04C(void *model);
Rig *fn_8009AD80(void *model);
int fn_80097CE8(void *model, int a, int mode, float speed, int set, float blend, float f);
void fn_8019E0B4(void *anim);
void fn_8019BA58(void *anim, int force, int root, int noTargets);
void fn_8019A5B4(void *anim, float dt, int a);
void clearX__7Actor60(void *anim);
void fn_801A479C(Rig *rig, void *world, int force);
int fn_801A4F78(Rig *rig, unsigned char kind, unsigned short index, void *out, void *world);
void fn_801A3600(Model *model, unsigned short index, Vector *out);
float fn_801A02EC(Bone *bone);

int fn_80236760(Def *d);
int fn_8043C3C0(Bone *b);
Def *fn_80437A08(Item *item);
int fn_8043C404(Item *item);
int fn_8043C46C(Item *item);
unsigned short fn_80060D88(register Def *self);
float fn_80060E14(register Def *self);
int fn_80060E40(register Def *self);
int ConstraintDef_HasOwnAnchor(register Def *self);
int fn_80060EFC(register Def *self);
int ConstraintDef_IsAnimated(register Def *self);
int ConstraintDef_IgnoresForces(register Def *self);
int ConstraintDef_IsRagdollOnly(register Def *self);
int ConstraintDef_HasNoBody(register Def *self);
int fn_800610D0(register Def *self);
int ConstraintDef_GetVelocityLimit(register Def *self);
int ConstraintDef_InSecondWorld(register Def *self);
int fn_800611D0(register Def *self);
int fn_80060A2C(register Component *self);
int fn_80060A60(register Component *self);
int fn_80060A90(register Component *self);
void fn_800607C0(register Component *self);
void fn_80067790(Component *self);
void fn_8043BFBC(Component *self);
void fn_8043BFF0(Component *self, int inChrg);
void fn_8043C4A0(Iface &iface);
void fn_8042D7B0(void *m);
void fn_8043B954(void *m);
EntBase *fn_8043C048(Component *self);

void *fn_8007766C(char *name, int create, int flag, unsigned short cap);
Shape *fn_80077ADC(void *entry, char *name, unsigned char kind, unsigned short sub, float *out, Extent *extent, float f);
void fn_80077A2C(void *entry, Shape *shape, char *name, unsigned char kind, unsigned short sub, float f, Extent *extent);
Shape *Shape_FromPart(Bone *b, int a, int c);
void fn_802EA5E0(Shape *shape, float radius);
void fn_802E769C(Shape *shape, int data);
float *fn_8042FB28(void *v);
void fn_80383F14(Shape *shape, float mass, Extent *extent);
void fn_80385F34(float mass, Extent *extent);
void fn_8043632C(void *dst, const Vec4 &src);
void fn_8043BB40(void *dst, void *src);
void fn_8037BA8C(void *q, Mat3 *m);
void fn_8037BEAC(Mat3 *m, void *q);
void *fn_8043BAA0(Mat3 *m, int i);
void fn_80434BA4(void *dst, void *src);
void fn_80436454(Vec4 *v, float s);
float fn_80434E0C(Placement *p);
float fn_8043BA58(void *v);
void fn_80435530(Vector *v, float s);
void fn_8043BCD8(Quat *out, Quat *a, Quat *b);
void fn_8043BCA0(Quat *q);
float fn_8043BDC0(Quat *q);
void *fn_8043BBD0(Quat *q);
float fn_804365A0(void *v);
void fn_804363B8(Vec4 *v);
void fn_8043BE40(Quat *q, Vec4 *axis);
void fn_8043B9EC(Vec4 *out, float s, Vec4 *v);

Matrix44 *fn_8043B80C(void *pose, int i);
void fn_8043B848(Rig *rig, PoseCallback *f, void *arg);
void fn_8043B878(void *object);
void *fn_8032A228(Body *b);
void *fn_8032A0F8(Body *b);
void fn_8043BF78(void *p, int v);
void fn_8043C0C8(Body *b);
void fn_8043C134(Constraint *c, int second);
void fn_8043C18C(Body *b, int second);
int fn_8043C1EC(Body *b);
int fn_8043C074(Body *b);
void fn_8043C5F4(void *motion, int type);
float fn_80318E1C(Body *b);
void *fn_80318E84(Body *b);
void *fn_80318E90(Body *b);
void *fn_80318E9C(Body *b);
void *fn_80318EB4(Body *b);
void *fn_80318EC0(Body *b);
void fn_80318ECC(Body *b, const Vec4 &v);
void fn_80318F1C(Body *b, const Vec4 &v, const Vec4 &at);
void fn_80318F74(Body *b, const Vec4 &v);
void fn_80319074(Body *b, const Vec4 &v);
void fn_803190C4(Body *b, const Vec4 &v);
void fn_80319204(Body *b, const Vec4 &pos);
void fn_80319250(Body *b, const Quat &rot);
int fn_8004B60C(Body *b, void *from, void *dir, float len, Placement *hit);
int fn_8004BBA8(Body *b, Vector *pos, void *center, float f, float g, int z, Vector *vel, Vector *rot);
void Body_RemoveFromWorld(Body *b);
void Body_Destroy(Body *b);
void Constraint_RemoveFromWorld(Constraint *c);
int Constraint_IsInWorld(Constraint *c);
void Body_SetEntity(Body *b, EntBase *e);
void Body_UpdateFilter(Body *b, int a, int on);
void fn_8006FD34(char *filter, Body *b);
void fn_8006FE10(char *filter, Body *a, Body *b);
void fn_8006FE5C(char *filter, Body *a, int b);
void fn_8006FE5CB(char *filter, Body *a, Body *b) __asm__("fn_8006FE5C");
void fn_8006FF2C(char *filter, Body *a, Body *b);

void *fn_80234C0C(Def *d);
void fn_80236738(Def *d, int type);
void *fn_800FD5FC(char *name, int flag);
int gameThing_IsProp(EntBase *e);
Body *fn_800B24AC(EntBase *e);
int fn_8043C438(Item *item);
Shape *fn_80435340(void *collidable);
const void *fn_8043BF04();
float &fn_80438360(float *v, int i);
float fn_8043B7E0(void *clock);
float fn_8043B3B0(void *clock);
void fn_8006EBFC(Body *b, void *m, float f, float dt);
HkBool fn_8037BCEC(const Quat &q);
int fn_80436294(const HkBool &b);
void fn_804349B0(Vec4 *out, void *a, void *b);
void *fn_80318EA8(Body *b);
void fn_80436610(Vec4 *v);
void fn_8043BC48(Quat *q);
Vec4 &fn_8043B4A4();
void fn_80318E40(Body *b, void *v);
float *fn_8042E7E4(Vec2 *v);
void fn_8043B7A4(Vec2 *v, float s);
void fn_80310ED8(PointData *data, void *a, void *b, const Vec4 &at);
void fn_80310FC4(HingeData *data, void *a, void *b, const Vec4 &at, const Vec4 &axis);
void fn_80311A0C(LimitedHingeData *data, void *a, void *b, const Vec4 &at, const Vec4 &axis);
void fn_80312574(LimitedHingeData *data, float f);
void fn_8031256C(LimitedHingeData *data, float f);
void fn_80366D70(RagdollData *data, void *a, void *b, const Vec4 &at, const Vec4 &twist, const Vec4 &plane);
void fn_80367D0C(RagdollData *data, float f);
void fn_80367D14(RagdollData *data, float min, float max);
void fn_80367CEC(RagdollData *data, float f);
void fn_80367CF4(RagdollData *data, float f);
void fn_80367D04(RagdollData *data, float f);
void fn_80367CFC(RagdollData *data, float f);
void fn_803139B8(ByteSet *set, LockedData *data);
void fn_80313814(ByteSet *set, Body *a, Body *b, const Vec4 &at);
void fn_80313B08(ByteSet *set);
void fn_80313B78(ByteSet *set);
void fn_80313BE8(ByteSet *set);
void fn_80313A28(ByteSet *set);
void fn_80313CC8(ByteSet *set);

void fn_8005AFF0(register Component *self);
void fn_8005BEDC(register Component *self, void *pose);
void fn_8005C204(register Component *self);
void fn_8005C470(register Component *self);
void fn_8005C740(register Component *self);
void fn_8005CA50(register Component *self);
void fn_8005CC24(register Component *self);
void fn_8005CE50(register Component *self);
int fn_8005D9A8(register Iface &self, Item *item, Matrix *out);
int fn_8005DA1C(register Iface &self, Bone *bone, unsigned short kind, Matrix *out);
Body *fn_8005DBE8(register Iface &self, Mat3 *rot, void *pos, Item *item);
void fn_8005DD58(register Iface &self, Item *a, Item *b);
void fn_8005E0C4(register Iface &self, Matrix44 *pose, int animate);
void fn_8005E770(register Iface &self);
void fn_8005E85C(register Item *item);
void fn_8005F138(register Def *self, Iface &owner, Item *item);
Body *fn_8005F810(register Def *self, Iface &owner, Item *item);
void fn_80060948(char **p);
void fn_800609B8(char **p);
int fn_80060C48(register Component *self);
char *fn_80060D04(register Def *self);
char *fn_80060D30(register Def *self);
float fn_80060D5C(register Def *self);
int ConstraintDef_CanBreak(register Def *self);
int fn_80061000(register Def *self);
int ConstraintDef_BreaksTied(register Def *self);
int ConstraintDef_IgnoresHits(register Def *self);
int ConstraintDef_BreaksNamed(register Def *self);

void ConstraintDef_RegisterAll()
{
    fn_8023431C("constraint_fixed", fn_8043C514);
    fn_8023431C("constraint_detached", fn_8043C514);
    fn_8023431C("constraint_deflector", ConstraintDef_NewDeflector);
    fn_8023431C("constraint_p2p", ConstraintDef_NewP2P);
    fn_8023431C("constraint_ragdoll", ConstraintDef_NewRagdoll);
    fn_8023431C("constraint_limitedp2p", fn_8043C5A4);
    fn_8023431C("constraint_hinge", ConstraintDef_NewHinge);
    fn_8023431C("constraint_limitedhinge", ConstraintDef_NewLimitedHinge);
    fn_8023431C("constraint_locked", ConstraintDef_NewLocked);
}

void fn_8005ADF8(void *pose, void *self)
{
    fn_8005BEDC((Component *)self, pose);
}

Component *ConstraintComponent_Init(register Component *self, Model *model, EntBase *ent)
{
    fn_8043BFBC(self);
    fn_8043C4A0(*self);
    ((void **)self)[5] = lbl_804F3C48;
    ((void **)self)[4] = lbl_804F3C90;
    fn_8042D7B0(self->m);
    fn_8043B954(self->f2A0);
    {
        register Row *base;
        register int i;
        register Row *p;
        ({ base = self->velocity; p = self->velocity; });
        i = 1;
        if (i != -1) {
            for (;;) {
                __6Vector(p);
                p++;
                i--;
                if (i == -1)
                    break;
            }
        }
    }
    self->type = 4;
    self->flags = 0;
    self->ent = ent;
    self->model = model;
    self->count = 0;
    self->f280 = 0;
    self->f290 = 0;
    self->frame = 0;
    self->moving = 0;
    self->movingUntil = 0;
    memset(self->velocity, 0, 0x20);
    Matrix_Copy(self->m, fn_800B1668(ent));
    return self;
}

void fn_8005AF80(register Component *self, int inChrg)
{
    ((void **)self)[5] = lbl_804F3C48;
    ((void **)self)[4] = lbl_804F3C90;
    fn_800607C0(self);
    fn_80067790(self);
    fn_8005AFF0(self);
    fn_8043BFF0(self, inChrg);
}

void fn_8005AFF0(register Component *self)
{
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
        if (item->body)
            Body_Destroy(item->body);
        if (item->body2)
            Body_Destroy(item->body2);
    }
    self->count = 0;
    if (gameThing_HasModel(self->ent) && fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), 0, 0);
    self->ent->f30 &= ~0x20000000;
}

int ConstraintComponent_MakeBodies(register Component *self)
{
    unsigned short i;
    unsigned short j;
    Extent extent;
    int clip = 0;
    int clip2 = 0;
    if (fn_8009AF80(gameThing_AsModel(self->ent))) {
        clip = fn_8009AFC8(gameThing_AsModel(self->ent));
        clip2 = fn_8009B04C(gameThing_AsModel(self->ent));
        fn_8019E0B4(fn_8009AF80(gameThing_AsModel(self->ent)));
        fn_8019BA58(fn_8009AF80(gameThing_AsModel(self->ent)), 1, 0, 0);
    }
    fn_801A479C(fn_8009AD80(gameThing_AsModel(self->ent)), self->ent->m, 1);
    BodyInfo info;
    info.fA0 = 0.2f;
    Mat3 entRot;
    entRot.Set(Vec4(&self->ent->m[0]), Vec4(&self->ent->m[1]), Vec4(&self->ent->m[2]));
    void *entry = fn_8007766C(self->model->name, 1, 0, 0x40);
    Mat3 rot;
    Bone *bone;
    Def *def;
    Item *item;
    Shape *shape;
    Body *body;
    float mass;
    int noInertia;
    int flag;
    Matrix m;
    for (i = 0; i < self->model->boneCount; i++) {
        bone = &self->model->bones[i];
        if (fn_8043C3C0(bone))
            continue;
        if (fn_80236760(bone->def) != 0xF)
            continue;
        def = bone->def;
        if (ConstraintDef_IsRagdollOnly(def))
            continue;
        if (!ConstraintDef_HasNoBody(def)) {
            flag = 0;
            def->GetFlags(bone, &flag);
            shape = fn_80077ADC(entry, 0, 3, (unsigned char)i, 0, &extent, 1.0f);
            if (!shape) {
                if (fn_80060EFC(def)) {
                    shape = Shape_FromPart(bone, flag, 0);
                    if (fn_80060E14(def) > 0.0f)
                        fn_802EA5E0(shape, fn_80060E14(def));
                } else {
                    SphereShape *sphere = new SphereShape(fn_801A02EC(bone));
                    if (flag) {
                        shape = sphere;
                    } else {
                        Vector offset;
                        fn_801A3600(self->model, bone->index, &offset);
                        OffsetShape *moved = new OffsetShape(sphere, Vec4(fn_8042FB28(&offset)));
                        fn_8043B878(sphere);
                        shape = moved;
                    }
                }
                fn_80383F14(shape, 1.0f, &extent);
                if (shape)
                    fn_80077A2C(entry, shape, 0, 3, (unsigned char)i, 0.0f, &extent);
            }
            if (!shape)
                continue;
            noInertia = 0;
            mass = def->GetMass(*self, bone, &info, &noInertia);
            fn_80385F34(mass, &extent);
            info.mass = extent.mass;
            fn_8043632C(info.center, *(Vec4 *)extent.center);
            if (!noInertia)
                fn_8043BB40(info.inertia, extent.inertia);
            info.shape = shape;
            if (flag) {
                if (fn_8005DA1C(*self, bone, fn_80060D88(def), &m)) {
                    fn_8043632C(info.pos, Vec4(&m.r[3]));
                    rot.Set(Vec4(&m.r[0]), Vec4(&m.r[1]), Vec4(&m.r[2]));
                    fn_8037BA8C(info.rot, &rot);
                }
            } else {
                fn_8043632C(info.pos, Vec4(fn_800B1724(self->ent)));
                fn_8037BA8C(info.rot, &entRot);
            }
            body = new Body(info);
            if (!body) {
                delete shape;
                continue;
            }
        } else {
            body = 0;
            shape = 0;
        }
        item = &self->items[self->count];
        fn_8005E85C(item);
        item->body = body;
        item->bone = bone;
        if (shape)
            fn_802E769C(shape, i);
        if (body) {
            fn_8043BF78(fn_8032A228(body), fn_80060E40(def));
            Body_SetEntity(body, self->ent);
            if (fn_800610D0(def))
                fn_8043C0C8(body);
            def->BodyMade(*self, item);
        }
        self->count++;
        if (self->count > 14)
            break;
    }
    if (fn_8009AF80(gameThing_AsModel(self->ent))) {
        if (clip)
            fn_80097CE8(gameThing_AsModel(self->ent), clip, 1, 30.0f, 0, 7.5f, -1.0f);
        if (clip2)
            fn_80097CE8(gameThing_AsModel(self->ent), clip2, 0, 30.0f, 0, 7.5f, -1.0f);
        clearX__7Actor60(fn_8009AF80(gameThing_AsModel(self->ent)));
        fn_8019BA58(fn_8009AF80(gameThing_AsModel(self->ent)), 1, 0, 0);
    }
    if (!self->count)
        return 0;
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        fn_80437A08(made)->Make(*self, made, &entRot);
        if (ConstraintDef_GetVelocityLimit(fn_80437A08(made)) != -1)
            self->flags |= 8;
        if (self->ent->s21() && made->body && !ConstraintDef_InSecondWorld(fn_80437A08(made)))
            fn_8006FE5C(lbl_8066B83C, made->body, self->ent->s21());
        for (j = i + 1; j < self->count; j++)
            fn_8005DD58(*self, made, &self->items[j]);
    }
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->body)
            fn_8043C18C(made->body, ConstraintDef_InSecondWorld(fn_80437A08(made)));
        if (made->body2)
            fn_8043C18C(made->body2, ConstraintDef_InSecondWorld(fn_80437A08(made)));
    }
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->constraint)
            fn_8043C134(made->constraint, ConstraintDef_InSecondWorld(fn_80437A08(made)));
    }
    fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), fn_8005ADF8, self);
    self->ent->f30 |= 0x20000000;
    return 1;
}

void fn_8005BEDC(register Component *self, void *pose)
{
    Item *item;
    Def *def;
    Vector a;
    Vector b;
    Vector c;
    Quat q;
    Quat q2;
    Mat3 rot;
    Matrix m;
    unsigned short i;
    Matrix_Copy(self->m, fn_800B1668(self->ent));
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        def = fn_80437A08(item);
        if (ConstraintDef_IsAnimated(def) && !fn_8043C404(item))
            continue;
        if (!item->body)
            continue;
        Matrix44 *bone = fn_8043B80C(pose, item->bone->index);
        if (gameThing_IsDisabled(self->ent)) {
            rot.Set(Vec4(&bone->r[0]), Vec4(&bone->r[1]), Vec4(&bone->r[2]));
            fn_8037BA8C(&q, &rot);
            fn_80319204(item->body, Vec4(&bone->r[3]));
            fn_80319250(item->body, q);
        } else {
            fn_8037BEAC(&rot, fn_80318E9C(item->body));
            fn_80434BA4(&bone->r[0], fn_8043BAA0(&rot, 0));
            fn_80434BA4(&bone->r[1], fn_8043BAA0(&rot, 1));
            fn_80434BA4(&bone->r[2], fn_8043BAA0(&rot, 2));
            fn_80434BA4(&bone->r[3], fn_80318E90(item->body));
        }
    }
}

void fn_8005C204(register Component *self)
{
    Item *item;
    Def *def;
    if (fn_80060A90(self) && (unsigned int)lbl_8066C7D8 > self->frame) {
        self->frame = lbl_8066C7D8;
        Vector vel;
        for (unsigned short i = 0; i <= 1; i++) {
            for (unsigned short j = 0; j < self->count; j++) {
                item = self->GetItem(j);
                if (!item->body)
                    continue;
                def = fn_80437A08(item);
                if (ConstraintDef_GetVelocityLimit(def) != i)
                    continue;
                if (ConstraintDef_IsAnimated(def) && !fn_8043C404(item))
                    continue;
                fn_80434BA4(&vel, fn_80318EB4(item->body));
                Vector d;
                Vector_Sub(&d, &vel, &self->velocity[i]);
                float len = Vector_NormalizeLen(&d);
                if (len > 1.25f)
                    Vector_AddScaled(&vel, &self->velocity[i], &d, 1.25f);
                fn_80319074(item->body, Vec4(&vel));
            }
        }
    }
}

void fn_8005C470(register Component *self)
{
    Item *item;
    Def *def;
    self->GetRig()->f3C = 0;
    self->GetRig()->f38 = 0;
    if (self->GetRig()->anim)
        fn_8019BA58(self->GetRig()->anim, 1, 0, 0);
    fn_801A479C(self->GetRig(), fn_800B1668(fn_8043C048(self)), 0);
    Matrix m;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        def = fn_80437A08(item);
        if (ConstraintDef_IsAnimated(def) && !fn_8043C404(item)) {
            if (!fn_8005D9A8(*self, item, &m))
                continue;
            def->Move(*self, item, &m, 0);
        }
    }
    fn_8005C204(self);
}

void fn_8005C740(register Component *self)
{
    if (!fn_80060A60(self))
        return;
    float limit = self->moving ? 0.1f : 0.5f;
    float limitRot = self->moving ? 0.1f : 0.5f;
    int moving = 0;
    Item *item;
    for (unsigned short i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (!item->body)
            continue;
        if (fn_8043BA58(fn_80318EB4(item->body)) < limit && fn_8043BA58(fn_80318EC0(item->body)) < limitRot)
            continue;
        moving = 1;
        break;
    }
    if (moving)
        self->movingUntil = Clock_GetGameMs(lbl_80593BE8) + 300;
    if (!moving && self->movingUntil > Clock_GetGameMs(lbl_80593BE8))
        moving = 1;
    if (moving && !self->moving)
        return;
    if (!moving && self->moving)
        self->moving = 0;
}

void fn_8005C958(register Component *self)
{
    fn_8005C470(self);
    fn_8005C740(self);
}

void fn_8005C998(register Component *self, int event)
{
    switch (event) {
    case 1:
    case 4:
    case 5:
        fn_8005CA50(self);
        break;
    case 2:
    case 3:
    case 6:
        fn_8005CC24(self);
        break;
    case 0:
        fn_8005CE50(self);
        break;
    case 7:
        fn_8005E770(*self);
        break;
    default:
        break;
    }
}

void fn_8005CA50(register Component *self)
{
    if (!fn_80060A2C(self))
        return;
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
    fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), 0, 0);
    self->ent->f30 &= ~0x20000000;
    self->flags |= 1;
}

void fn_8005CC24(register Component *self)
{
    if (fn_80060A2C(self))
        return;
    Matrix_Copy(self->m, fn_800B1668(self->ent));
    fn_8005E0C4(*self, fn_8009AD80(gameThing_AsModel(self->ent))->pose, 0);
    Item *item;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->body)
            fn_8043C18C(item->body, ConstraintDef_InSecondWorld(fn_80437A08(item)));
        if (item->body2)
            fn_8043C18C(item->body2, ConstraintDef_InSecondWorld(fn_80437A08(item)));
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->constraint)
            fn_8043C134(item->constraint, ConstraintDef_InSecondWorld(fn_80437A08(item)));
    }
    fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), fn_8005ADF8, self);
    self->ent->f30 |= 0x20000000;
    self->flags &= ~1;
}

void fn_8005CE50(register Component *self)
{
    if (!fn_80060A2C(self))
        return;
    if (gameThing_HasModel(self->ent) && fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), 0, 0);
    fn_801A479C(self->GetRig(), fn_800B1668(fn_8043C048(self)), 1);
    fn_8005E0C4(*self, self->GetRig()->pose, 0);
    if (gameThing_HasModel(self->ent) && fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), fn_8005ADF8, self);
}

int fn_8005D000(register Component *self, void *from, void *dir, float len, void *impulse)
{
    int hit = 0;
    Item *item;
    Placement place;
    Vector at;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (ConstraintDef_IgnoresForces(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (fn_8004B60C(item->body, from, dir, len, &place)) {
            hit = 1;
            if (!fn_80437A08(item)->Struck(*self, item, 0))
                continue;
            Vector_AddScaled(&at, from, dir, fn_80434E0C(&place));
            fn_80318F1C(item->body, Vec4(impulse), Vec4(&at));
        }
    }
    return hit;
}

void fn_8005D220(register Component *self, void *impulse, int perMass, void *at)
{
    Item *item;
    Vec4 v;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (ConstraintDef_IgnoresForces(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (!fn_80437A08(item)->Struck(*self, item, 0))
            continue;
        fn_8043632C(&v, Vec4(impulse));
        if (perMass)
            fn_80436454(&v, fn_80318E1C(item->body));
        if (at)
            fn_80318F1C(item->body, v, Vec4(at));
        else
            fn_80318ECC(item->body, v);
    }
}

int fn_8005D420(register Component *self, void *center, float radius, float force)
{
    int hit = 0;
    Item *item;
    Vector pos;
    Vector vel;
    Vector rot;
    const float share = force * (4.0f / (float)self->count);
    float f;
    unsigned short i;
    for (i = 0; i < self->count; i++) {
        item = self->GetItem(i);
        if (ConstraintDef_IgnoresForces(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (!fn_80437A08(item)->Struck(*self, item, 0))
            continue;
        f = share < fn_80318E1C(item->body) * 20.0f ? share : fn_80318E1C(item->body) * 20.0f;
        fn_80434BA4(&pos, fn_80318E84(item->body));
        if (fn_8004BBA8(item->body, &pos, center, radius, f, 1, &vel, &rot)) {
            fn_80318ECC(item->body, Vec4(&vel));
            fn_80318F74(item->body, Vec4(&rot));
            hit = 1;
        }
    }
    return hit;
}

Item *fn_8005D704(register Iface &self, char kind)
{
    if (kind < 0)
        return 0;
    for (unsigned short i = 0; i < self.GetCount(); i++) {
        if (fn_8043C46C(self.GetItem(i)) == kind)
            return self.GetItem(i);
    }
    return 0;
}

Item *fn_8005D85C(register Iface &self, char *name)
{
    for (unsigned short i = 0; i < self.GetCount(); i++) {
        if (stricmp(fn_80437A08(self.GetItem(i))->Name(), name) == 0)
            return self.GetItem(i);
    }
    return 0;
}

int fn_8005D9A8(register Iface &self, Item *item, Matrix *out)
{
    return fn_8005DA1C(self, item->bone, fn_80060D88(fn_80437A08(item)), out);
}

int fn_8005DA1C(register Iface &self, Bone *bone, unsigned short kind, Matrix *out)
{
    return fn_801A4F78(self.GetRig(), kind, self.GetSkeleton()->bones[bone->index].parent, out, 0);
}

Body *fn_8005DB0C(register Iface &self, Matrix44 *m, void *pos, Item *item)
{
    Mat3 rot;
    rot.Set(Vec4(&m->r[0]), Vec4(&m->r[1]), Vec4(&m->r[2]));
    return fn_8005DBE8(self, &rot, pos, item);
}

Body *fn_8005DBE8(register Iface &self, Mat3 *rot, void *pos, Item *item)
{
    SphereShape *shape = new SphereShape(0.1f);
    BodyInfo info;
    fn_8043C5F4(info.motion, 6);
    info.shape = shape;
    fn_8037BA8C(info.rot, rot);
    fn_8043632C(info.pos, Vec4(pos));
    Body *body = new Body(info);
    fn_8043B878(shape);
    if (ConstraintDef_InSecondWorld(fn_80437A08(item)))
        fn_8006FD34(lbl_8066B844, body);
    else
        fn_8006FD34(lbl_8066B83C, body);
    Body_SetEntity(body, self.GetEntity());
    return body;
}

void fn_8005DD58(register Iface &self, Item *a, Item *b)
{
    if (!a->body || !b->body)
        return;
    if (ConstraintDef_InSecondWorld(fn_80437A08(a)) != ConstraintDef_InSecondWorld(fn_80437A08(b)))
        return;
    char *filter = ConstraintDef_InSecondWorld(fn_80437A08(a)) ? lbl_8066B844 : lbl_8066B83C;
    if (fn_800611D0(fn_80437A08(a))) {
        if (!fn_800611D0(fn_80437A08(b)) && !ConstraintDef_HasOwnAnchor(fn_80437A08(b)))
            fn_8006FF2C(filter, a->body, b->body);
    } else if (fn_800611D0(fn_80437A08(b)) && !ConstraintDef_HasOwnAnchor(fn_80437A08(a))) {
        fn_8006FF2C(filter, a->body, b->body);
    } else {
        fn_8006FE5CB(filter, a->body, b->body);
    }
}

void fn_8005DF14(register Iface &self, Body *body)
{
    Item *item;
    int busy = fn_8043C1EC(body);
    for (unsigned int i = 0; i < self.GetCount(); i++) {
        item = self.GetItem(i);
        if (item->body && (!ConstraintDef_InSecondWorld(fn_80437A08(item)) || fn_8032A0F8(body) == lbl_8066B840)) {
            if (ConstraintDef_InSecondWorld(fn_80437A08(item)))
                fn_8006FE10(lbl_8066B844, body, item->body);
            else
                fn_8006FE10(lbl_8066B83C, body, item->body);
            busy |= fn_8043C1EC(item->body);
        }
    }
    Body_UpdateFilter(body, 0, !busy);
}

void fn_8005E0C4(register Iface &self, Matrix44 *pose, int animate)
{
    float dt = 0.03333f;
    float rate = 1.0f / dt;
    Item *item;
    Matrix44 *to;
    Matrix44 *from;
    if (animate) {
        fn_8019A5B4(self.GetRig()->anim, dt, 1);
        fn_8019BA58(self.GetRig()->anim, 1, 0, 0);
        fn_801A479C(self.GetRig(), fn_800B1668(self.GetEntity()), 1);
    }
    Matrix m;
    Vector d;
    Mat3 rot;
    Quat qTo;
    Quat qFrom;
    Quat turn;
    Vec4 spin;
    float speed;
    for (unsigned short i = 0; i < self.GetCount(); i++) {
        item = self.GetItem(i);
        to = &pose[item->bone->index];
        if (ConstraintDef_IsAnimated(fn_80437A08(item)) && !fn_8043C404(item)) {
            if (!fn_8005D9A8(self, item, &m))
                continue;
            if (fn_80437A08(item)->Move(self, item, &m, 1))
                continue;
        }
        rot.Set(Vec4(&to->r[0]), Vec4(&to->r[1]), Vec4(&to->r[2]));
        fn_8037BA8C(&qTo, &rot);
        fn_80319204(item->body, Vec4(&to->r[3]));
        fn_80319250(item->body, qTo);
        if (animate) {
            from = &self.GetRig()->pose[item->bone->index];
            Vector_Sub(&d, &from->r[3], &to->r[3]);
            speed = Vector_NormalizeLen(&d) * rate * 0.95f;
            speed = speed < 6.0f ? speed : 6.0f;
            fn_80435530(&d, speed);
            fn_80319074(item->body, Vec4(&d));
            rot.Set(Vec4(&from->r[0]), Vec4(&from->r[1]), Vec4(&from->r[2]));
            fn_8037BA8C(&qFrom, &rot);
            fn_8043BCD8(&turn, &qFrom, &qTo);
            fn_8043BCA0(&turn);
            float angle = fn_8043BDC0(&turn);
            if (angle < 0.001f || fn_804365A0(fn_8043BBD0(&turn)) <= 1.1920929e-07f) {
                fn_804363B8(&spin);
            } else {
                fn_8043BE40(&turn, &spin);
                angle *= 0.95f;
                angle = angle < 0.1f ? angle : 0.1f;
                fn_8043B9EC(&spin, angle * rate, &spin);
            }
            fn_803190C4(item->body, spin);
        }
    }
}

void fn_8005E770(register Iface &self)
{
    Item *item;
    for (unsigned short i = 0; i < self.GetCount(); i++) {
        item = self.GetItem(i);
        if (item->body)
            fn_8043C0C8(item->body);
    }
}

void fn_8005E85C(register Item *item)
{
    item->body = 0;
    item->bone = 0;
    item->constraint = 0;
    item->body2 = 0;
    item->f10 = 0;
    item->f14 = 0;
    item->f18 = 0;
}

Def *ConstraintDef_Init(register Def *self)
{
    fn_80234C0C(self);
    ((void **)self)[0x58 / 4] = lbl_804F3B08;
    Vec2_Init(&self->damping);
    fn_80236738(self, 0xF);
    self->kind = 0;
    self->flags = 0;
    self->mass = 1.0f;
    memset(self->axes, 0, 0xC);
    Vec2_Set(&self->damping, 0.25f, 0.15f);
    self->fDC = 0.01f;
    self->bone = 0x1D;
    self->fE4 = 0;
    self->fE8 = 0;
    self->radius = -1.0f;
    self->fF0 = 4;
    self->fF4 = 0;
    self->fF8 = 0;
    return self;
}

int fn_8005E9AC(register Def *self, unsigned int prop, char *value)
{
    switch (prop) {
    case 0x47:
        self->flags |= 0x1001;
        return 1;
    case 0x48:
        self->flags |= 2;
        return 1;
    case 0x49:
        if (value) {
            strncpy(self->other, value, 0x20);
            self->other[0x1F] = 0;
        }
        return 1;
    case 0x4A:
        if (value) {
            strncpy(self->stand, value, 0x20);
            self->stand[0x1F] = 0;
            self->flags |= 0x80;
        }
        return 1;
    case 0x4B:
        self->mass = atof(value);
        return 1;
    case 0x4D:
        self->flags |= 4;
        return 1;
    case 0x4E:
        if (value) {
            sscanf(value, "%d", &self->axes[0]);
            value = strtok(0, " \r\t\n");
            if (value) {
                sscanf(value, "%d", &self->axes[1]);
                value = strtok(0, " \r\t\n");
                if (value)
                    sscanf(value, "%d", &self->axes[2]);
            }
        }
        if (self->axes[0] || self->axes[1] || self->axes[2])
            self->flags |= 8;
        return 1;
    case 0x4F:
        if (value) {
            sscanf(value, "%f", &self->damping.x);
            value = strtok(0, " \r\t\n");
            if (value)
                sscanf(value, "%f", &self->damping.y);
        }
        return 1;
    case 0x50:
        if (value)
            sscanf(value, "%f", &self->fDC);
        return 1;
    case 0x1A:
        if (value)
            self->bone = atoi(value);
        return 1;
    case 0x51:
        self->flags |= 0x10;
        return 1;
    case 0x52:
        self->flags |= 0x20;
        if (self->bone == 0x1D)
            self->bone = 0x1F;
        return 1;
    case 0x53:
        if (value) {
            int v = 0;
            sscanf(value, "%d", &v);
            self->fE4 = v;
        }
        return 1;
    case 0x54:
        self->flags |= 0x40;
        return 1;
    case 0x55:
        self->flags |= 0x104;
        return 1;
    case 0x56:
        self->flags |= 0x204;
        return 1;
    case 0x57:
        self->flags |= 0x400;
        return 1;
    case 0x58:
        if (value) {
            strncpy(self->breaks, value, 0x20);
            self->breaks[0x1F] = 0;
            self->flags |= 0x804;
        }
        return 1;
    case 0x59:
        if (value)
            self->fE8 = atoi(value);
        return 1;
    case 0x5A:
        if (value)
            sscanf(value, "%f", &self->radius);
        return 1;
    case 0x5B:
        if (value)
            sscanf(value, "%d", &self->fF0);
        return 1;
    case 0x5C:
        if (value) {
            int v = -1;
            if (sscanf(value, "%d", &v)) {
                switch (v) {
                case 1:
                    self->flags |= 0x2000;
                    break;
                case 2:
                    self->flags |= 0x4000;
                    break;
                default:
                    break;
                }
            }
        }
        return 1;
    case 0x5D:
        self->flags |= 0x8000;
        return 1;
    case 0x5E:
        if (value) {
            self->fF4 = fn_800FD5FC(value, 0);
            fn_800609B8(&value);
            if (value)
                self->fF8 = atoi(value);
        }
        return 1;
    default:
        return self->SetOwn(prop, value);
    }
    return 0;
}

float fn_8005F078(register Def *self, Iface &owner, Bone *bone, BodyInfo *info, int *noInertia)
{
    if (fn_80060EFC(self))
        fn_8043C5F4(info->motion, 5);
    else
        fn_8043C5F4(info->motion, 3);
    info->f9C = self->fDC;
    info->f94 = self->damping.x;
    info->f98 = self->damping.y;
    return fn_80060D5C(self);
}

void fn_8005F138(register Def *self, Iface &owner, Item *item)
{
    if (fn_80061000(self) && gameThing_IsProp(owner.GetEntity())) {
        owner.SetOn(1);
        Bounds box;
        fn_80435340(fn_8032A228(item->body))->GetBounds(fn_8043BF04(), 0.01f, box);
        item->f1C = (fn_80438360(box.max, 2) - fn_80438360(box.min, 2)) * 0.5f;
    }
}

int ConstraintDef_Struck(register Def *self, Iface &owner, Item *item, int a)
{
    if (!ConstraintDef_CanBreak(self))
        return 1;
    if (fn_8043C438(item))
        return 1;
    if (ConstraintDef_IgnoresHits(self) && !a)
        return 1;
    Item *other;
    if (ConstraintDef_BreaksNamed(self)) {
        other = fn_8005D85C(owner, self->breaks);
        if (other)
            fn_80437A08(other)->Struck(owner, other, 0);
    } else if (ConstraintDef_BreaksTied(self)) {
        for (unsigned short i = 0; i < owner.GetCount(); i++) {
            other = owner.GetItem(i);
            if (other == item)
                continue;
            if (other->f10 == item)
                fn_80437A08(other)->Struck(owner, other, 1);
        }
    } else {
        Constraint_RemoveFromWorld(item->constraint);
    }
    item->f18 |= 3;
    return 1;
}

int fn_8005F55C(register Def *self, Iface &owner, Item *item, Matrix *m, int force)
{
    int kind = ConstraintDef_GetVelocityLimit(self);
    if (kind != -1) {
        Vector d;
        fn_80434BA4(&d, fn_80318E90(item->body2));
        Vector_Sub(&d, &m->r[3], &d);
        fn_80435530(&d, fn_8043B7E0(lbl_80593BE8));
        owner.SetVelocity(kind, &d);
    }
    if (force) {
        Mat3 rot;
        rot.Set(Vec4(&m->r[0]), Vec4(&m->r[1]), Vec4(&m->r[2]));
        Quat q(rot);
        if (fn_80436294(fn_8037BCEC(q)))
            fn_80319250(item->body2, q);
        fn_80319204(item->body2, Vec4(&m->r[3]));
        return 0;
    } else if (ConstraintDef_InSecondWorld(fn_80437A08(item))) {
        fn_8006EBFC(item->body2, m, 0.0f, fn_8043B7E0(lbl_80593BE8));
    } else {
        fn_8006EBFC(item->body2, m, 0.0f, fn_8043B3B0(lbl_80593BE8));
    }
    return 1;
}

Body *fn_8005F810(register Def *self, Iface &owner, Item *item)
{
    if (ConstraintDef_HasNoBody(self)) {
        item->f14 = fn_8005D85C(owner, fn_80060D30(self));
        if (!item->f14)
            return 0;
        return item->f14->body;
    } else {
        return item->body;
    }
}

void fn_8005F8C8(register Def *self, Iface &owner, Item *item, Mat3 *rot)
{
    Matrix m;
    if (!fn_8005D9A8(owner, item, &m))
        return;
    Body *other = 0;
    if (ConstraintDef_HasOwnAnchor(self)) {
        item->body2 = fn_8005DB0C(owner, (Matrix44 *)&m, &m.r[3], item);
        other = item->body2;
    } else {
        item->f10 = fn_8005D85C(owner, fn_80060D04(self));
        if (item->f10)
            other = item->f10->body;
    }
    if (!other)
        return;
    if (item->body) {
        Vec4 d;
        fn_804349B0(&d, fn_80318E84(item->body), fn_80318E84(other));
        item->f20 = fn_804365A0(&d);
    }
    item->constraint = self->MakeConstraint(fn_8005F810(self, owner, item), other, &m);
}

void fn_8005FAA8(register Def *self, Bone *bone, int *flag)
{
    *flag = 1;
}

float fn_8005FAE4(register Def *self, Iface &owner, Bone *bone, BodyInfo *info, int *noInertia)
{
    fn_8043C5F4(info->motion, 6);
    return fn_80060D5C(self);
}

void fn_8005FB54(register Def *self, Iface &owner, Item *item)
{
    fn_8005F138(self, owner, item);
    if (ConstraintDef_InSecondWorld(fn_80437A08(item)))
        fn_8006FD34(lbl_8066B844, item->body);
    else
        fn_8006FD34(lbl_8066B83C, item->body);
}

int fn_8005FBE8(register Def *self, Iface &owner, Item *item, Matrix *m, int force)
{
    if (force) {
        Mat3 rot;
        rot.Set(Vec4(&m->r[0]), Vec4(&m->r[1]), Vec4(&m->r[2]));
        Quat q(rot);
        if (fn_80436294(fn_8037BCEC(q)))
            fn_80319250(item->body, q);
        fn_80319204(item->body, Vec4(&m->r[3]));
    } else if (ConstraintDef_InSecondWorld(fn_80437A08(item))) {
        fn_8006EBFC(item->body, m, 0.0f, fn_8043B7E0(lbl_80593BE8));
    } else {
        fn_8006EBFC(item->body, m, 0.0f, fn_8043B3B0(lbl_80593BE8));
    }
    return 1;
}

Constraint *fn_8005FDC8(register Def *self, Body *a, Body *b, Matrix *m)
{
    if (!b || !a)
        return 0;
    PointData *data = new PointData;
    fn_80310ED8(data, fn_80318EA8(b), fn_80318EA8(a), Vec4(&m->r[3]));
    Constraint *made = new Constraint(b, a, data, 1);
    fn_8043B878(data);
    return made;
}

int fn_8005FEC8(register RagdollDef *self, int prop, char *value)
{
    switch (prop) {
    case 0x4C:
        fn_80060948(&value);
        sscanf(value, "%f", &self->min.x);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->max.x);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->min.y);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->max.y);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->min.z);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->max.z);
        fn_80435530((Vector *)&self->min, 0.017453292f);
        fn_80435530((Vector *)&self->max, 0.017453292f);
        return 1;
    default:
        break;
    }
    return 0;
}

Constraint *fn_80060044(register RagdollDef *self, Body *a, Body *b, Matrix *m)
{
    if (!b || !a)
        return 0;
    Vec4 twist(&m->r[1]);
    fn_80436610(&twist);
    Vec4 plane(&m->r[2]);
    fn_80436610(&plane);
    RagdollData *data = new RagdollData;
    fn_80366D70(data, fn_80318EA8(a), fn_80318EA8(b), Vec4(fn_8042FB28(&m->r[3])), twist, plane);
    if (fn_8042FB28(&self->min)[0] + fn_8042FB28(&self->max)[0] == 0.0f)
        fn_80367D0C(data, fn_8042FB28(&self->min)[0]);
    else
        fn_80367D14(data, fn_8042FB28(&self->min)[0], fn_8042FB28(&self->max)[0]);
    fn_80367CEC(data, fn_8042FB28(&self->min)[1]);
    fn_80367CF4(data, fn_8042FB28(&self->max)[1]);
    fn_80367D04(data, fn_8042FB28(&self->min)[2]);
    fn_80367CFC(data, fn_8042FB28(&self->max)[2]);
    Constraint *made = new Constraint(a, b, data, 1);
    fn_8043B878(data);
    return made;
}

Constraint *fn_800602A4(register Def *self, Body *a, Body *b, Matrix *m)
{
    if (!b || !a)
        return 0;
    HingeData *data = new HingeData;
    fn_80310FC4(data, fn_80318EA8(b), fn_80318EA8(a), Vec4(&m->r[3]), Vec4(&m->r[0]));
    Constraint *made = new Constraint(b, a, data, 1);
    fn_8043B878(data);
    return made;
}

int fn_800603C0(register LimitedHingeDef *self, int prop, char *value)
{
    switch (prop) {
    case 0x4C:
        fn_80060948(&value);
        sscanf(value, "%f", &self->limits.x);
        fn_800609B8(&value);
        sscanf(value, "%f", &self->limits.y);
        fn_8043B7A4(&self->limits, 0.017453292f);
        return 1;
    default:
        break;
    }
    return 0;
}

Constraint *fn_80060488(register LimitedHingeDef *self, Body *a, Body *b, Matrix *m)
{
    if (!b || !a)
        return 0;
    LimitedHingeData *data = new LimitedHingeData;
    fn_80311A0C(data, fn_80318EA8(b), fn_80318EA8(a), Vec4(&m->r[3]), Vec4(&m->r[0]));
    fn_80312574(data, fn_8042E7E4(&self->limits)[0]);
    fn_8031256C(data, fn_8042E7E4(&self->limits)[1]);
    Constraint *made = new Constraint(b, a, data, 1);
    fn_8043B878(data);
    return made;
}

Constraint *fn_800605DC(register Def *self, Body *a, Body *b, Matrix *m)
{
    if (!b || !a)
        return 0;
    LockedData *data = new LockedData;
    ByteSet set;
    fn_803139B8(&set, data);
    fn_80313814(&set, b, a, Vec4(&m->r[3]));
    fn_80313B08(&set);
    fn_80313B78(&set);
    fn_80313BE8(&set);
    fn_80313A28(&set);
    fn_80313CC8(&set);
    Constraint *made = new Constraint(b, a, data, 1);
    fn_8043B878(data);
    return made;
}

void fn_80060720(register Component *self, int on)
{
    if (fn_80060C48(self) == on)
        return;
    if (!fn_80060C48(self) && self->f280)
        fn_800607C0(self);
    if (on)
        self->flags |= 2;
    else
        self->flags &= ~2;
}

void fn_800607C0(register Component *self)
{
    if (self->f290) {
        if (Constraint_IsInWorld(self->f290))
            Constraint_RemoveFromWorld(self->f290);
        fn_8043B878(self->f290);
        self->f290 = 0;
    }
    if (!self->f280)
        return;
    fn_8005DF14(*self, (Body *)self->f280->s21());
    self->f280->pad0[1] = self->f29F;
    Quat q;
    fn_8043BC48(&q);
    fn_80319250(fn_800B24AC(self->f280), q);
    fn_803190C4(fn_800B24AC(self->f280), fn_8043B4A4());
    Vector pos;
    Vector_Copy(&pos, fn_800B1724(self->f280));
    Matrix_Identity(self->f280->m);
    Vector_Copy(&self->f280->m[3], &pos);
    fn_80318E40(fn_800B24AC(self->f280), self->f2A0);
    self->f280 = 0;
}

void fn_80060948(char **p)
{
    while (**p == '(' || **p == ' ')
        (*p)++;
}

void fn_800609B8(char **p)
{
    for (;;) {
        *p = strtok(0, " \r\t\n");
        fn_80060948(p);
        if (**p)
            break;
    }
}

int fn_80060A2C(register Component *self)
{
    return !(self->flags & 1);
}

int fn_80060A60(register Component *self)
{
    return self->flags & 4;
}

int fn_80060A90(register Component *self)
{
    return self->flags & 8;
}

Model *fn_80060AC0(register Component *self)
{
    return self->model;
}

Rig *fn_80060AEC(register Component *self)
{
    return fn_8009AD80(gameThing_AsModel(fn_8043C048(self)));
}

Item *fn_80060B48(register Component *self, register unsigned short i)
{
    return &self->items[i];
}

unsigned short fn_80060B80(register Component *self)
{
    return self->count;
}

EntBase *fn_80060BB0(register Component *self)
{
    return fn_8043C048(self);
}

void fn_80060BF4(register Component *self, register int i, register void *v)
{
    Vector_Copy(&self->velocity[i], v);
}

int fn_80060C48(register Component *self)
{
    return self->flags & 2;
}

int fn_80060C78(register Def *self, register int prop, register char *value)
{
    return 0;
}

void fn_80060CA8(register Def *self, register Bone *bone, register int *flag)
{
}

Constraint *fn_80060CD0(register Def *self, register Body *a, register Body *b, register Matrix *m)
{
    return 0;
}

char *fn_80060D04(register Def *self)
{
    return self->other;
}

char *fn_80060D30(register Def *self)
{
    return self->stand;
}

float fn_80060D5C(register Def *self)
{
    return self->mass;
}

unsigned short fn_80060D88(register Def *self)
{
    return self->bone;
}

int fn_80060DB8(register Def *self)
{
    return self->fE4;
}

unsigned short fn_80060DE4(register Def *self)
{
    return self->fE8;
}

float fn_80060E14(register Def *self)
{
    return self->radius;
}

int fn_80060E40(register Def *self)
{
    return self->fF0;
}

void *fn_80060E6C(register Def *self)
{
    return self->fF4;
}

unsigned short fn_80060E98(register Def *self)
{
    return self->fF8;
}

int ConstraintDef_HasOwnAnchor(register Def *self)
{
    return self->flags & 0x1;
}

int fn_80060EFC(register Def *self)
{
    return self->flags & 0x2;
}

int ConstraintDef_CanBreak(register Def *self)
{
    return self->flags & 0x4;
}

int ConstraintDef_IsAnimated(register Def *self)
{
    return self->flags & 0x1000;
}

int ConstraintDef_IgnoresForces(register Def *self)
{
    return self->flags & 0x10;
}

int ConstraintDef_IsRagdollOnly(register Def *self)
{
    return self->flags & 0x20;
}

int fn_80061000(register Def *self)
{
    return self->flags & 0x40;
}

int ConstraintDef_HasNoBody(register Def *self)
{
    return self->flags & 0x80;
}

int ConstraintDef_BreaksTied(register Def *self)
{
    return self->flags & 0x100;
}

int ConstraintDef_IgnoresHits(register Def *self)
{
    return self->flags & 0x200;
}

int fn_800610D0(register Def *self)
{
    return self->flags & 0x400;
}

int ConstraintDef_BreaksNamed(register Def *self)
{
    return self->flags & 0x800;
}

int ConstraintDef_GetVelocityLimit(register Def *self)
{
    return (self->flags & 0x2000) ? 0 : (self->flags & 0x4000) ? 1 : -1;
}

int ConstraintDef_InSecondWorld(register Def *self)
{
    return self->flags & 0x8000;
}

int fn_800611D0(register Def *self)
{
    return self->kind == 2;
}

void *ConstraintDef_NewDeflector()
{
    return new DeflectorDef;
}

DeflectorDef *fn_80061258(register DeflectorDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F39C8;
    self->kind = 2;
    self->bone = 0x1E;
    self->flags |= 0x1000;
    return self;
}

void fn_800612C4(register Def *self, register Iface *owner, register Item *item, register Mat3 *rot)
{
}

void *ConstraintDef_NewP2P()
{
    return new PointDef;
}

PointDef *fn_80061340(register PointDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F3888;
    self->kind = 3;
    return self;
}

void *ConstraintDef_NewRagdoll()
{
    return new RagdollDef;
}

RagdollDef *fn_800613E4(register RagdollDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F3748;
    __7Segment(&self->min);
    self->kind = 4;
    memset(&self->min, 0, 0x10);
    memset(&self->max, 0, 0x10);
    return self;
}

void *ConstraintDef_NewHinge()
{
    return new HingeDef;
}

HingeDef *fn_800614BC(register HingeDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F3608;
    self->kind = 6;
    return self;
}

void *ConstraintDef_NewLimitedHinge()
{
    return new LimitedHingeDef;
}

LimitedHingeDef *fn_80061560(register LimitedHingeDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F34C8;
    Vec2_Init(&self->limits);
    self->kind = 7;
    memset(&self->limits, 0, 8);
    return self;
}

void *ConstraintDef_NewLocked()
{
    return new LockedDef;
}

LockedDef *fn_80061624(register LockedDef *self)
{
    ConstraintDef_Init(self);
    ((void **)self)[0x58 / 4] = lbl_804F3388;
    self->kind = 8;
    return self;
}
}

// .rodata 0x80487380-0x804873E8: only tail inlines (fn_8043BC48 to fn_8043CCAC) read it
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x00000000, 0x40000000, 0x00000000, 0x00000000, 0x3F800000, 0x00000000\n"
        "\t.4byte 0x3F800000, 0x3F800000, 0x00000000, 0x00000000, 0x00000000\n"
        "\t.size unused_rodata,0x2C\n"
        "\t.globl lbl_804873AC\n\t.type lbl_804873AC,@object\nlbl_804873AC:\n"
        "\t.4byte 0x3F800000\n\t.size lbl_804873AC,4\n"
        "\t.globl lbl_804873B0\n\t.type lbl_804873B0,@object\nlbl_804873B0:\n"
        "\t.4byte 0x00000000\n\t.size lbl_804873B0,4\n"
        "\t.globl lbl_804873B4\n\t.type lbl_804873B4,@object\nlbl_804873B4:\n"
        "\t.4byte 0x00000000, 0x3F800000, 0x00000000, 0x00000000, 0x00000000, 0x3F000000, 0x40400000\n"
        "\t.size lbl_804873B4,0x1C\n"
        "\t.globl lbl_804873D0\n\t.type lbl_804873D0,@object\nlbl_804873D0:\n"
        "\t.4byte 0x00000000, 0x00000000, 0x00000000, 0x00000000\n"
        "\t.asciz \"invalid\"\n\t.size lbl_804873D0,0x18\n\t.text");
