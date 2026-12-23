// The constraint component: an entity's constrained bodies (docs/physics.md rows 4-5).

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
    char pad94[0xC];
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

struct Constraint;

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

struct DefBase {
    char d[0x58];
    char *Name() __asm__("fn_8023670C");
};

struct Item;
class Iface;
struct Bone;

// The base of the constraint classes
class Def : public DefBase
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30();
    virtual void GetFlags(Bone *bone, int *flag); // +0x100
    virtual float GetMass(Iface &owner, Bone *bone, BodyInfo *info, int *noInertia); // +0x108
    virtual void BodyMade(Iface &owner, Item *item); // +0x110
    virtual void s34();
    virtual void Make(Iface &owner, Item *item, Mat3 *rot); // +0x120
    virtual int Move(Iface &owner, Item *item, Matrix *m, int force); // +0x128
    virtual int CanPush(Iface &owner, Item *item, int a); // +0x130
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
    int f10;
    int f14;
    unsigned short f18;
    char pad1A[0x24 - 0x1A];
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
    int f280;
    char pad284[0xC];
    int f290;
    char pad294[0xC];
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
extern char lbl_804F3C48[];
extern char lbl_804F3C90[];

extern "C" {
typedef void *Factory();
typedef void PoseCallback(void *pose, void *self);

void *memset(void *p, int v, unsigned long n);
int stricmp(const char *a, const char *b);
void __6Vector(void *v);
void Vector_Sub(void *out, void *a, void *b);
float Vector_NormalizeLen(Vector *v);
void Vector_AddScaled(void *out, void *a, void *b, float s);
void Matrix_Copy(void *dst, void *src);
unsigned int Clock_GetGameMs(void *clock);

void fn_8023431C(const char *name, Factory *factory);
Factory fn_8043C514, fn_80061208, fn_800612F0, fn_80061394, fn_8043C5A4, fn_8006146C, fn_80061510, fn_800615D4;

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
unsigned short fn_80060D88(Def *d);
float fn_80060E14(Def *d);
int fn_80060E40(Def *d);
int fn_80060EC8(Def *d);
int fn_80060EFC(Def *d);
int fn_80060F64(Def *d);
int fn_80060F98(Def *d);
int fn_80060FCC(Def *d);
int fn_80061034(Def *d);
int fn_800610D0(Def *d);
int fn_80061138(Def *d);
int fn_8006119C(Def *d);
int fn_800611D0(Def *d);
int fn_80060A2C(Component *self);
int fn_80060A60(Component *self);
int fn_80060A90(Component *self);
void fn_800607C0(Component *self);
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
Shape *fn_8006AF90(Bone *b, int a, int c);
void fn_802EA5E0(Shape *shape, float radius);
void fn_802E769C(Shape *shape, int data);
float *fn_8042FB28(Vector *v);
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
void fn_8006B7DC(Body *b);
void fn_8006B8D8(Body *b);
void fn_8006BA2C(Constraint *c);
int fn_8006BAE4(Constraint *c);
void fn_8006BC68(Body *b, EntBase *e);
void fn_8006BE88(Body *b, int a, int on);
void fn_8006FD34(char *filter, Body *b);
void fn_8006FE10(char *filter, Body *a, Body *b);
void fn_8006FE5C(char *filter, Body *a, int b);
void fn_8006FE5CB(char *filter, Body *a, Body *b) __asm__("fn_8006FE5C");
void fn_8006FF2C(char *filter, Body *a, Body *b);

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

void fn_8005AD18()
{
    fn_8023431C("constraint_fixed", fn_8043C514);
    fn_8023431C("constraint_detached", fn_8043C514);
    fn_8023431C("constraint_deflector", fn_80061208);
    fn_8023431C("constraint_p2p", fn_800612F0);
    fn_8023431C("constraint_ragdoll", fn_80061394);
    fn_8023431C("constraint_limitedp2p", fn_8043C5A4);
    fn_8023431C("constraint_hinge", fn_8006146C);
    fn_8023431C("constraint_limitedhinge", fn_80061510);
    fn_8023431C("constraint_locked", fn_800615D4);
}

void fn_8005ADF8(void *pose, void *self)
{
    fn_8005BEDC((Component *)self, pose);
}

Component *fn_8005AE38(register Component *self, Model *model, EntBase *ent)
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
            if (fn_8006BAE4(item->constraint))
                fn_8006BA2C(item->constraint);
            fn_8043B878(item->constraint);
        }
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->body)
            fn_8006B8D8(item->body);
        if (item->body2)
            fn_8006B8D8(item->body2);
    }
    self->count = 0;
    if (gameThing_HasModel(self->ent) && fn_8009AD80(gameThing_AsModel(self->ent)))
        fn_8043B848(fn_8009AD80(gameThing_AsModel(self->ent)), 0, 0);
    self->ent->f30 &= ~0x20000000;
}

int fn_8005B1B0(register Component *self)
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
        if (fn_80060FCC(def))
            continue;
        if (!fn_80061034(def)) {
            flag = 0;
            def->GetFlags(bone, &flag);
            shape = fn_80077ADC(entry, 0, 3, (unsigned char)i, 0, &extent, 1.0f);
            if (!shape) {
                if (fn_80060EFC(def)) {
                    shape = fn_8006AF90(bone, flag, 0);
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
            fn_8006BC68(body, self->ent);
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
        if (fn_80061138(fn_80437A08(made)) != -1)
            self->flags |= 8;
        if (self->ent->s21() && made->body && !fn_8006119C(fn_80437A08(made)))
            fn_8006FE5C(lbl_8066B83C, made->body, self->ent->s21());
        for (j = i + 1; j < self->count; j++)
            fn_8005DD58(*self, made, &self->items[j]);
    }
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->body)
            fn_8043C18C(made->body, fn_8006119C(fn_80437A08(made)));
        if (made->body2)
            fn_8043C18C(made->body2, fn_8006119C(fn_80437A08(made)));
    }
    for (i = 0; i < self->count; i++) {
        Item *made = &self->items[i];
        if (made->constraint)
            fn_8043C134(made->constraint, fn_8006119C(fn_80437A08(made)));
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
        if (fn_80060F64(def) && !fn_8043C404(item))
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
                if (fn_80061138(def) != i)
                    continue;
                if (fn_80060F64(def) && !fn_8043C404(item))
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
        if (fn_80060F64(def) && !fn_8043C404(item)) {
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
        if (item->constraint && fn_8006BAE4(item->constraint))
            fn_8006BA2C(item->constraint);
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->body && fn_8043C074(item->body))
            fn_8006B7DC(item->body);
        if (item->body2 && fn_8043C074(item->body2))
            fn_8006B7DC(item->body2);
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
            fn_8043C18C(item->body, fn_8006119C(fn_80437A08(item)));
        if (item->body2)
            fn_8043C18C(item->body2, fn_8006119C(fn_80437A08(item)));
    }
    for (i = 0; i < self->count; i++) {
        item = &self->items[i];
        if (item->constraint)
            fn_8043C134(item->constraint, fn_8006119C(fn_80437A08(item)));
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
        if (fn_80060F98(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (fn_8004B60C(item->body, from, dir, len, &place)) {
            hit = 1;
            if (!fn_80437A08(item)->CanPush(*self, item, 0))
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
        if (fn_80060F98(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (!fn_80437A08(item)->CanPush(*self, item, 0))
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
        if (fn_80060F98(fn_80437A08(item)))
            continue;
        if (!item->body)
            continue;
        if (!fn_80437A08(item)->CanPush(*self, item, 0))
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
    if (fn_8006119C(fn_80437A08(item)))
        fn_8006FD34(lbl_8066B844, body);
    else
        fn_8006FD34(lbl_8066B83C, body);
    fn_8006BC68(body, self.GetEntity());
    return body;
}

void fn_8005DD58(register Iface &self, Item *a, Item *b)
{
    if (!a->body || !b->body)
        return;
    if (fn_8006119C(fn_80437A08(a)) != fn_8006119C(fn_80437A08(b)))
        return;
    char *filter = fn_8006119C(fn_80437A08(a)) ? lbl_8066B844 : lbl_8066B83C;
    if (fn_800611D0(fn_80437A08(a))) {
        if (!fn_800611D0(fn_80437A08(b)) && !fn_80060EC8(fn_80437A08(b)))
            fn_8006FF2C(filter, a->body, b->body);
    } else if (fn_800611D0(fn_80437A08(b)) && !fn_80060EC8(fn_80437A08(a))) {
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
        if (item->body && (!fn_8006119C(fn_80437A08(item)) || fn_8032A0F8(body) == lbl_8066B840)) {
            if (fn_8006119C(fn_80437A08(item)))
                fn_8006FE10(lbl_8066B844, body, item->body);
            else
                fn_8006FE10(lbl_8066B83C, body, item->body);
            busy |= fn_8043C1EC(item->body);
        }
    }
    fn_8006BE88(body, 0, !busy);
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
        if (fn_80060F64(fn_80437A08(item)) && !fn_8043C404(item)) {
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
}
