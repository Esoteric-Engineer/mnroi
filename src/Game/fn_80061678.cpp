// The physics core: the Havok worlds, their stepping and the actor's body (docs/physics.md rows 6-12).

inline int sn_return_decl(int a) { return a; }
template <class T> inline T sn_return_template(T a) { return a; }

class Vector
{
public:
    float x, y, z, w;
    Vector();
    Vector(float x, float y, float z, float w) __asm__("Float4_Init");
} __attribute__((aligned(8)));

class Vec4
{
public:
    float x, y, z, w;
    Vec4() __asm__("fn_80434988");
    Vec4(const void *v) __asm__("fn_804362D4");
    Vec4(float x, float y, float z, float w);
} __attribute__((aligned(8)));

struct Vec4Pair {
    Vec4 a;
    Vec4 b;
    Vec4Pair() __asm__("fn_8043E8A0");
};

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
    char base[0x10];
    static void *operator new(unsigned size) __asm__("fn_802E7644");
};

class SphereShape : public Shape
{
public:
    SphereShape(float radius) __asm__("fn_802EFCD0");
};

class MultiSphereShape : public Shape
{
public:
    char d[0xC];
    MultiSphereShape(Vec4Pair *spheres, int count, float radius) __asm__("fn_802EEFC4");
};

class CapsuleShape : public Shape
{
public:
    char d[0x20];
    CapsuleShape(const Vec4 &a, const Vec4 &b, float radius) __asm__("fn_802E96EC");
};

class ListShape : public Shape
{
public:
    char d[0xC];
    ListShape(Shape **shapes, int count) __asm__("fn_802EDA7C");
};

template <class T> class Array
{
public:
    T *data;
    int size;
    int capacity;
};

class BodyInfo
{
public:
    int f0;
    Shape *shape;
    char pad8[8];
    float pos[4];       // +0x10
    char pad20[0x30];
    char inertia[0x30]; // +0x50
    char center[0x10];  // +0x80
    float mass;         // +0x90
    char pad94[8];
    float f9C;
    float fA0;
    char padA4[0xC];
    char motion;        // +0xB0
    char fB1;
    char fB2;
    char fB3;
    char padB4[0xC];
    BodyInfo() __asm__("fn_80319314");
} __attribute__((aligned(8)));

class Body
{
public:
    char d[0xC4];
    static void *operator new(unsigned size) __asm__("fn_803178E8");
    Body(BodyInfo &info) __asm__("fn_8031844C");
};

class Phantom
{
public:
    char d[0x130];
    static void *operator new(unsigned size) __asm__("fn_80321FE0");
    Phantom(Shape *shape, const void *transform, int filter) __asm__("fn_80322F78");
};

class CharacterBody
{
public:
    char d[0x24];
    CharacterBody(Body *body) __asm__("fn_8006CFE8");
};

struct Ent {
    int pad;
};

struct Actor : Ent {
    char pad4[0x40 - 4];
    int f40;
    char pad44[0x178 - 0x44];
    unsigned int physicsFlags; // +0x178
    char pad17C[4];
    Body *body;                // +0x180
    float mass;
    char pad188[8];
    CharacterBody *character;  // +0x190
};

struct ContactSet {
    char d[0x1E0];
};

class Controller
{
public:
    char pad0[8];
    unsigned char state;
    char pad9[0xE4 - 9];
    Ent *actor;          // +0xE4
    char padE8[0x190 - 0xE8];
    Body *body;          // +0x190
    Phantom *phantom;
    char pad198[0x1B0 - 0x198];
    ContactSet contacts; // +0x1B0
    char pad390[0x3AC - 0x390];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void ContactAdded(void *event, int side, Ent *other); // +0xA0
    virtual void ContactRemoved(void *event, int side);           // +0xA8
    virtual void vB0(); virtual void vB8(); virtual void vC0(); virtual void vC8(); virtual void vD0();
    virtual void vD8(); virtual void vE0(); virtual void vE8(); virtual void vF0(); virtual void vF8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120();
    virtual void v128();
    virtual void v130(int kind, void *a, int b, float f, int c, int d, int e, int g);
};

typedef int (Controller::*ContactFn)(Ent *other, void *event, int side, int onShape);

struct StateEntry { // 0x54 bytes
    char pad0[0x28];
    ContactFn contact;
    char pad30[0x24];
};

class HkObject
{
public:
    virtual void s0();
    virtual void s1();
    virtual int GetType(); // +0x18
};

struct ContactPoint {
    unsigned short id;
    char pad2[0x14 - 2];
    int f14;
};

struct Contact { // 0x30 bytes
    char pad0[0x10];
    Vector normal; // +0x10
    int f20;
    int f24;
    char pad28[8];
};

struct World;
struct Filter;

class MemorySystem
{
public:
    int f0;
    MemorySystem() __asm__("fn_8043DEE4");
};

class Memory
{
public:
    char d[0x340];
    Memory() __asm__("fn_80076568");
};

class ThreadMemory
{
public:
    char d[0x3C];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void SetStack(char *stack, int size); // +0x38
};

extern char lbl_80593BE8[]; // the game clock
extern int lbl_8066C660 __attribute__((section(".sbss")));
extern int lbl_8066D568 __attribute__((section(".sbss")));
extern float lbl_8066B830 __attribute__((section(".sdata")));
extern World *lbl_8066B834 __attribute__((section(".sdata")));
extern MemorySystem *lbl_8066B838 __attribute__((section(".sdata")));
extern Filter *lbl_8066B83C __attribute__((section(".sdata")));
extern World *lbl_8066B840 __attribute__((section(".sdata")));
extern Filter *lbl_8066B844 __attribute__((section(".sdata")));
extern float lbl_8066B848 __attribute__((section(".sdata")));
extern float lbl_8066B84C __attribute__((section(".sdata")));
extern StateEntry lbl_8066A160[38];
extern Vector lbl_80593DE0; // up
extern int lbl_8066B854 __attribute__((section(".sdata")));
extern int lbl_8066B860 __attribute__((section(".sdata")));
extern int lbl_8066B864 __attribute__((section(".sdata")));
extern char *lbl_8066B868 __attribute__((section(".sdata")));

extern "C" {
typedef void ErrorCallback(const char *msg, void *arg);

char *strncpy(char *dst, const char *src, unsigned long n);
void *Mem_AllocVM(int size, const char *name, int line);
float Clock_GetGameDelta(void *clock);
float Clock_GetRealDelta(void *clock);
float Vector_Dot(void *a, void *b);
Controller *Actor_GetController(Ent *e);
int Controller_IsHolding(Controller *c);
int fn_800CE67C(Controller *c, float height, void *dir);
Body *fn_800B24AC(Ent &e);
void *fn_800B1750(Ent *e);

int fn_8003FD60(int a, int b);
int fn_8004B940(Ent *e, void *dir, float *height, float a, float b, float c, float d);
void fn_8006C4C4();
int fn_8006E100();
int fn_8006E250();
int fn_8006E334(World *world, Filter **filter);
void fn_800764BC();
void fn_80077380();
void fn_800773CC();
void fn_802E152C(Memory *memory, ErrorCallback *f, void *arg);
void fn_802E1708();
ThreadMemory *fn_802E29A8();
void *fn_80318EB4(Body *b);
void fn_80327EC4(World *world, float dt);
int fn_80433EE0(int *flag);
void fn_80434BA4(void *dst, void *src);
void fn_8043B878(void *object);

Actor *Controller_GetActor(Controller *c);
int Controller_IsAI(Controller *c);
Ent *gameThing_AsActor(Ent *e);
void *gameThing_AsModel(Ent *e);
int gameThing_HasModel(Ent *e);
int gameThing_IsActor(Ent *e);
int gameThing_IsProp(Ent *e);
float gameThing_GetHeight(Ent &e);
float Vector_NormalizeLen(Vector *v);
void Vector_Normalize(Vector *v);
void Vector_Cross(Vector *out, Vector *a, Vector *b);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void Vector_AddScaledTo(Vector *v, Vector *dir, float s);
double __ieee754_sqrt(double x);

void fn_800654E4(Ent &e);
void fn_80065AF8(Ent &e, int on, int force);
void fn_80065CB0(Ent &e, Vector *v);
int fn_80067050(Ent &e, Vector *v);
void *fn_8006A05C(Vector *points, int count);
Shape *fn_8006B738(Actor *e, int a);
void fn_8006D494(ContactSet *set, void *event, int side, int onShape);
void fn_8006D648(ContactSet *set, unsigned short id, int a);
void *fn_8007766C(char *name, int create, int flag, unsigned short cap);
void fn_800774FC(Shape *shape, char *name, const char *part, int a, int b, int c, float f, Extent *extent, int cap);
void *fn_80077BC0(void *entry, const char *part, int a, int b);
void fn_80078068(void *found, Extent *extent, float mass);
int fn_8008582C(Ent *actor);
Controller *fn_80085928(Ent *e);
void fn_80099F7C(void *model, int a, int b);
void *fn_8009AD80(Ent &e);
void *fn_800B1724(Ent &e);
int fn_800B2024(Ent *e);
int fn_800B2144(Ent &e);
float fn_800B24D8(Ent &e);
float fn_800B2670(Ent &e);
int fn_800C4D70(Controller *self, int a, float f, int b);
unsigned int fn_800CC6AC(Controller *self);
void *fn_8032A228(Body *b);
void fn_80383F14(Shape *shape, float mass, Extent *extent);
void fn_80385F34(float mass, Extent *extent);
float *fn_8042FB28(Vector *v);
void fn_80433FFC(Vector *v);
void fn_80435300(Vec4 *v, float x, float y, float z, float w);
void fn_80435530(Vector *v, float s);
void fn_8043632C(void *dst, const Vec4 &src);
void fn_804363B8(void *v);
float fn_804365A0(void *v);
Ent *fn_80436900(int body);
float *fn_80438360(float *v, int i);
const void *fn_8043BF04();
void fn_8043BF78(void *p, int v);
void fn_8043C0C8(Body *b);
void fn_8043C18C(Body *b, int second);
void fn_8043C5F4(void *motion, int type);
void fn_8043D2EC(void *m, float x, float y, float z);
Shape *fn_8043D544(void *found);
char *fn_8043D700(void *rig);
int fn_8043E148(ContactSet *set, unsigned short i);
Contact *fn_8043E190(ContactSet *set, unsigned short i);
void fn_8043E254(Body *b, Actor *e);
HkObject *fn_8043E34C(void *event, int side);
Ent *fn_8043E3EC(void *event, int side);
Ent *fn_8043E450(void *event, int side);
void fn_8043EC70(void *p, int v);
void fn_8043EC9C(void *p, int v);
void fn_8043ECC8(void *p, int v);
void fn_8043ECF4(Array<Shape *> *a, int inChrg);
void fn_8043ED44(Array<Shape *> *a);
void fn_8043ED84(Array<Shape *> *a, int count);
void fn_8043EE0C(Array<Shape *> *a, Shape *const &shape);
Shape **fn_8043EE90(Array<Shape *> *a);
int fn_8043EEBC(Array<Shape *> *a);

int fn_80062EF8(register Controller *self, void *event, int side, Ent *other);
int fn_80062F34(register Controller *self, void *event, int side, Ent *other);

int fn_80061678()
{
    if (lbl_8066B860)
        return 0;
    lbl_8066B860 = 1;
    fn_80077380();
    lbl_8066B838 = new MemorySystem;
    lbl_8066B868 = (char *)Mem_AllocVM(0x40000, "Havok:Stack", 0x11A);
    return 1;
}

int fn_80061700()
{
    return lbl_8066B864;
}

void fn_80061728(const char *msg, void *arg)
{
    char buf[0x80];
    strncpy(buf, msg, 0x80);
    buf[0x7F] = 0;
}

void fn_80061778()
{
    fn_800764BC();
}

int fn_800617A8()
{
    lbl_8066C660 = 1;
    fn_802E152C(new Memory, fn_80061728, 0);
    lbl_8066C660 = 0;
    fn_802E29A8()->SetStack(lbl_8066B868, 0x40000);
    return 1;
}

int fn_8006185C(int a)
{
    lbl_8066B864 = 1;
    if (fn_80433EE0(&lbl_8066D568))
        return 1;
    if (!fn_8006E100())
        return 0;
    if (!fn_8006E334(lbl_8066B834, &lbl_8066B83C))
        return 0;
    if (!fn_8006E250())
        return 0;
    if (!fn_8006E334(lbl_8066B840, &lbl_8066B844))
        return 0;
    lbl_8066B848 = 0.0f;
    lbl_8066B84C = 0.0f;
    return 1;
}

void fn_80061940()
{
    fn_8006C4C4();
    fn_8043B878(lbl_8066B834);
    lbl_8066B834 = 0;
    fn_8043B878(lbl_8066B83C);
    lbl_8066B83C = 0;
    fn_8043B878(lbl_8066B840);
    lbl_8066B840 = 0;
    fn_8043B878(lbl_8066B844);
    lbl_8066B844 = 0;
    fn_800773CC();
    fn_802E1708();
    lbl_8066B864 = 0;
}

void fn_800619C0()
{
    fn_80327EC4(lbl_8066B834, 0.01f);
    fn_80327EC4(lbl_8066B840, 0.01f);
    fn_8006C4C4();
}

void fn_80061A10()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    fn_8006C4C4();
    lbl_8066B848 += Clock_GetGameDelta(lbl_80593BE8);
    if (fn_8003FD60(0, 1))
        lbl_8066B848 = 0.0f;
    do {
        if (lbl_8066B848 < 0.004f)
            break;
        lbl_8066B854 = 1;
        float dt = lbl_8066B830 < lbl_8066B848 ? lbl_8066B830 : lbl_8066B848;
        fn_80327EC4(lbl_8066B834, dt);
        lbl_8066B854 = 0;
        fn_8006C4C4();
        lbl_8066B848 -= dt;
    } while (lbl_8066B848 >= lbl_8066B830);
}

void fn_80061B44()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    lbl_8066B854 = 1;
    lbl_8066B84C += Clock_GetRealDelta(lbl_80593BE8);
    do {
        if (lbl_8066B84C < 0.004f)
            break;
        float dt = lbl_8066B830 < lbl_8066B84C ? lbl_8066B830 : lbl_8066B84C;
        fn_80327EC4(lbl_8066B840, dt);
        lbl_8066B84C -= dt;
    } while (lbl_8066B84C >= lbl_8066B830);
    lbl_8066B854 = 0;
}

int fn_80061C48(Ent *e, void *dir)
{
    float height;
    if (!fn_8004B940(e, dir, &height, 1.75f, 1.5f, 0.5f, 0.3f))
        return 0;
    if (!fn_800CE67C(Actor_GetController(e), height, dir))
        return 0;
    return 1;
}

void fn_80061CFC(Ent *e)
{
    Controller *c = Actor_GetController(e);
    if (Controller_IsHolding(c))
        return;
    Body *body = fn_800B24AC(*e);
    if (!body)
        return;
    Vector vel;
    fn_80434BA4(&vel, fn_80318EB4(body));
    if (Vector_Dot(&vel, fn_800B1750(e)) > -2.5f && fn_80061C48(e, fn_800B1750(e)))
        return;
}

void fn_80061DF4(register Controller *self)
{
    Controller_GetActor(self)->mass = 50.0f;
    BodyInfo info;
    fn_8043C5F4(&info.motion, 5);
    info.f9C = 0.0f;
    info.fA0 = 0.0f;
    fn_8043632C(info.pos, Vec4(fn_800B1724(*Controller_GetActor(self))));
    *fn_80438360(info.pos, 2) += 0.2f;
    info.mass = fn_800B24D8(*Controller_GetActor(self));
    fn_804363B8(info.center);
    fn_8043D2EC(info.inertia, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
    fn_8043EC70(&info.fB1, 1);
    fn_8043EC9C(&info.fB3, 5);
    fn_8043ECC8(&info.fB2, 2);
    Shape *shape = 0;
    Extent extent;
    void *entry = fn_8007766C(fn_8043D700(fn_8009AD80(*Controller_GetActor(self))), 0, 0, 0x40);
    if (entry) {
        void *found = fn_80077BC0(entry, "", 0, 0);
        if (found) {
            shape = fn_8043D544(found);
            fn_80078068(found, &extent, fn_800B24D8(*Controller_GetActor(self)));
        }
    }
    if (!shape) {
        switch (Controller_GetActor(self)->f40) {
        case 1: {
            float radius = fn_800B2670(*Controller_GetActor(self));
            shape = new SphereShape(radius);
            break;
        }
        case 7:
            shape = fn_8006B738(Controller_GetActor(self), 0);
            break;
        default: {
            float radius = fn_800B2670(*Controller_GetActor(self));
            float height = gameThing_GetHeight(*Controller_GetActor(self));
            float foot = 0.2f;
            float step = 0.4f;
            float lower = foot + step;
            if (height < lower) {
            }
            float gap = height - lower - radius - radius;
            if (gap < 0.0f)
                height = lower + radius + radius;
            Array<Shape *> shapes;
            fn_8043ED44(&shapes);
            fn_8043ED84(&shapes, 3);
            Vec4Pair spheres[1];
            fn_80435300(&spheres[0].a, 0.0f, 0.0f, foot, 0.0f);
            fn_80435300(&spheres[0].b, 0.0f, 0.0f, -0.05f, 0.0f);
            Shape *ball = new MultiSphereShape(spheres, 1, 0.1f);
            fn_8043EE0C(&shapes, ball);
            Shape *cone = 0;
            {
                const int count = 9;
                Vector points[count];
                float diagonal = (float)__ieee754_sqrt(2.0f * radius * radius) * 0.5f;
                points[0] = Vector(0.0f, 0.0f, foot, 1.0f);
                points[1] = Vector(radius, 0.0f, lower, 1.0f);
                points[5] = Vector(diagonal, diagonal, lower, 1.0f);
                points[3] = Vector(0.0f, radius, lower, 1.0f);
                points[6] = Vector(-diagonal, diagonal, lower, 1.0f);
                points[2] = Vector(-radius, 0.0f, lower, 1.0f);
                points[8] = Vector(-diagonal, -diagonal, lower, 1.0f);
                points[4] = Vector(0.0f, -radius, lower, 1.0f);
                points[7] = Vector(diagonal, -diagonal, lower, 1.0f);
                cone = (Shape *)fn_8006A05C(points, count);
            }
            fn_8043EE0C(&shapes, cone);
            Vec4 top(0.0f, 0.0f, height - radius, 0.0f);
            Vec4 bottom(0.0f, 0.0f, lower + radius, 0.0f);
            Shape *capsule = new CapsuleShape(bottom, top, radius);
            fn_8043EE0C(&shapes, capsule);
            shape = new ListShape(fn_8043EE90(&shapes), fn_8043EEBC(&shapes));
            fn_8043B878(capsule);
            fn_8043B878(ball);
            fn_8043B878(cone);
            fn_8043ECF4(&shapes, 2);
        }
        }
        sizeof(sn_return_template(1));
        fn_80383F14(shape, 1.0f, &extent);
        fn_800774FC(shape, fn_8043D700(fn_8009AD80(*Controller_GetActor(self))), "", 0, 0, 0, 0.0f, &extent, 0x40);
        fn_80385F34(fn_800B24D8(*Controller_GetActor(self)), &extent);
    }
    fn_8043632C(info.center, *(Vec4 *)extent.center);
    info.shape = shape;
    self->body = new Body(info);
    int filter = Controller_IsAI(self) ? 0x404 : 0x84;
    self->phantom = new Phantom(shape, fn_8043BF04(), filter);
    fn_8043BF78(fn_8032A228(self->body), filter);
    fn_8043C0C8(self->body);
    fn_8043E254(self->body, Controller_GetActor(self));
    Controller_GetActor(self)->character = new CharacterBody(self->body);
    Controller_GetActor(self)->body = self->body;
    if (!(Controller_GetActor(self)->physicsFlags & 0x2000))
        fn_8043C18C(self->body, 0);
    fn_800654E4(*Controller_GetActor(self));
    if (!fn_800B2144(*Controller_GetActor(self)))
        fn_80065AF8(*Controller_GetActor(self), 0, 0);
    Controller_GetActor(self)->physicsFlags |= 0x80000000;
}

__asm__(".section .rodata\n\t.float -0.11\n\t.float -0.11\n\t.text");

void fn_800629B4(register Controller *self)
{
    return;
}

inline void sn_label_629D8() { clear:; }

void fn_800629D8(register Ent *self, void *event, int side)
{
    if (fn_80085928(self))
        fn_80085928(self)->ContactAdded(event, side, fn_8043E450(event, side));
}

void fn_80062A84(register Ent *self, void *event, int side)
{
    if (fn_80085928(self))
        fn_80085928(self)->ContactRemoved(event, side);
}

int fn_80062B1C(Actor *e, void *event, int side)
{
    HkObject *shape = fn_8043E34C(event, side == 0);
    return shape->GetType() == 9 || shape->GetType() == 0x11;
}

void fn_80062C14(register Controller *self, void *event, int side, Ent *other)
{
    if (other && gameThing_HasModel(other))
        fn_80099F7C(gameThing_AsModel(other), 0, 1);
    int onShape = fn_80062B1C(Controller_GetActor(self), event, side);
    if (lbl_8066A160[self->state].contact) {
        if ((self->*lbl_8066A160[self->state].contact)(other, event, side, onShape))
            return;
    }
    int handled;
    if (onShape)
        handled = fn_80062F34(self, event, side, other);
    else
        handled = fn_80062EF8(self, event, side, other);
    if (!handled)
        fn_8006D494(&self->contacts, event, side, onShape);
}

void fn_80062E44(register Controller *self, ContactPoint *event, int side)
{
    Ent *other = fn_8043E3EC(event, side);
    if (other && gameThing_HasModel(other))
        fn_80099F7C(gameThing_AsModel(other), 1, 1);
    fn_8006D648(&self->contacts, event->id, event->f14);
}

int fn_80062EF8(register Controller *self, void *event, int side, Ent *other)
{
    return 0;
}

int fn_80062F34(register Controller *self, void *event, int side, Ent *other)
{
    switch (fn_800CC6AC(self)) {
    case 5:
    case 7:
        if (other) {
            if (gameThing_IsProp(other)) {
            } else if (gameThing_IsActor(other) && fn_8008582C(gameThing_AsActor(other))) {
                Vector vel;
                fn_80067050(*self->actor, &vel);
                if (fn_8042FB28(&vel)[2] < 0.0f)
                    Actor_GetController(gameThing_AsActor(other))->v130(0x69, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0);
            }
        }
        if (!other || fn_800B2024(other))
            return fn_800C4D70(self, 0, 0.0f, 0);
        break;
    case 3:
    case 4:
        break;
    default:
        return 0;
    }
    return 0;
}

int fn_80063128(register Controller *self, Contact *contact)
{
    Ent &e = *fn_80436900(contact->f20);
    if (&e && gameThing_IsProp(&e)) {
    }
    if ((fn_800CC6AC(self) == 3 || fn_800CC6AC(self) == 4) && !contact->f24) {
        Vector vel;
        fn_80067050(*Controller_GetActor(self), &vel);
        float speed = Vector_NormalizeLen(&vel);
        float into = -Vector_Dot(&vel, &contact->normal);
        if (into >= 0.0f) {
            Vector side;
            Vector_Cross(&side, &contact->normal, &lbl_80593DE0);
            if (Vector_Dot(&vel, &side) < 0.0f)
                fn_80433FFC(&side);
            Vector dir;
            Vector_AddScaled(&dir, &vel, &contact->normal, into);
            Vector_AddScaledTo(&dir, &side, into);
            Vector_Normalize(&dir);
            if (into > 0.95f)
                speed *= 1.0f - (into - 0.95f) / (1.0f - 0.95f);
            fn_80435530(&dir, speed);
            fn_80065CB0(*Controller_GetActor(self), &dir);
        }
    }
    return 0;
}

void fn_8006337C(register Controller *self)
{
    if (fn_804365A0(fn_80318EB4(fn_800B24AC(*Controller_GetActor(self)))) < 0.3f)
        return;
    Contact *contact;
    for (unsigned short i = 0; i < 10; i++) {
        if (!fn_8043E148(&self->contacts, i))
            continue;
        contact = fn_8043E190(&self->contacts, i);
        if (fn_80063128(self, contact))
            break;
    }
}

__asm__(".section .rodata\n\t.float -0.11\n\t.text");

int fn_8006348C(register Controller *self, int a)
{
    return 1;
}
}
