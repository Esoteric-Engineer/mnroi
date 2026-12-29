// Pickup and throw: PickUpObject, MoveToPickUp, ThrowObject and their helpers, then the static initializer and
// _GLOBAL_.I (docs/combat.md row 12).

// .rodata 0x8048DED8-0x8048E09C, which nothing references
__asm__(".section .rodata\n\t.balign 8\n"
        "\t.type invalid_name,@object\ninvalid_name:\n\t.asciz \"invalid\"\n\t.size invalid_name,8\n"
        "\t.type debris_names,@object\ndebris_names:\n"
        "\t.asciz \"[MESHTYPEFLASH]\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib0\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib1\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib2\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib3\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib4\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock0\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock1\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock2\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock3\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock4\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_01\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_02\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_03\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_04\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_05\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_01\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_02\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_03\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood1\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood2\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood3\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood4\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood5\"\n\t.balign 4\n"
        "\t.asciz \"rock_debris\"\n\t.balign 4\n"
        "\t.asciz \"cellConc\"\n\t.balign 4\n"
        "\t.asciz \"debConc\"\n\t.balign 4\n"
        "\t.asciz \"generic_gibs\"\n\t.balign 4\n"
        "\t.asciz \"debWood\"\n\t.balign 4\n"
        "\t.size debris_names,0x1BC\n\t.text");

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

class Matrix
{
public:
    float m[16];
    Matrix() __asm__("fn_8042D7B0");
} __attribute__((aligned(8)));

class Placement // a ray's hit record
{
public:
    Vector d[4];
    Placement();
};

struct Ent {
    char pad0[0x2C];
    unsigned int f2C;
    char pad30[0x50 - 0x30];
    Vector box[2]; // +0x50
    char pad70[0xA8 - 0x70];
    Vector fA8;
    char padB8[0x198 - 0xB8];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(Vector *out, int mode);
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
    virtual int vB0();
    virtual void vB8(); virtual void vC0(); virtual void vC8(); virtual void vD0(); virtual void vD8();
    virtual void vE0(); virtual void vE8(void *holder); virtual void vF0(); virtual void vF8(); virtual void v100();
    virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128();
    virtual void v130(); virtual void v138(); virtual void v140(); virtual void v148(); virtual void v150();
    virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198(); virtual void v1A0();
    virtual void v1A8(); virtual void v1B0(); virtual void v1B8(); virtual void v1C0(); virtual void v1C8();
};

struct Actor : Ent {
    int pad;
    virtual int v1D0(float t);
};

struct Prop : Ent {
    char pad1A0[0x2D4 - 0x1A0];
    int f2D4;
    int f2D8;
};

class Controller // 0x3B0 bytes (docs/controller.md section 4.1)
{
public:
    char pad0[5];
    unsigned char b5;
    char pad6[2];
    unsigned char state; // +0x8
    char pad9[7];
    unsigned int f10;
    char pad14[4];
    unsigned int f18;
    char pad1C[0xB8 - 0x1C];
    unsigned int fB8; // a time on the Clock_GetGameMs clock
    char padBC[0xE8 - 0xBC];
    int fE8; // handle of the thing to pick up
    int fEC; // set for a thing taken as an actor
    int fF0; // handle of the held thing
    int fF4;
    float fF8[16];
    int f138;    // index of the attachment it is held by
    float f13C;  // yaw in the hand
    Vector f140; // the thing's angles and position when it was grabbed
    Vector f150;
    char pad160[0x10];
    unsigned int f170; // start and end times of the blend into the hand: height, position, angles
    unsigned int f174;
    unsigned int f178;
    unsigned int f17C;
    unsigned int f180;
    unsigned int f184;
    int f188;
    char pad18C[0x3AC - 0x18C];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(int state);
};

class ActorController : public Controller
{
public:
    int pad;
};

struct Model {
    int f0;
    unsigned int f4;
};

struct Attachment {
    char pad0[0x42];
    unsigned short f42;
};

struct Clip {
    char pad0[0x28];
    float length; // +0x28
};

struct Channel {
    float speed;
    float time;
    char pad8[0x1C - 0x8];
    Clip *clip; // +0x1C
};

struct HkBody {
    int f0;
};

struct HkRef { // 4 bytes, returned by value
    int f0;
    int fn_80436294() __asm__("fn_80436294");
};

#define FLT_MAX 3.40282347e+38f
#define MIN(a, b) ((a) <= (b) ? (a) : (b))
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP01(x) ((x) >= 0.0f ? ((x) <= 1.0f ? (x) : 1.0f) : 0.0f)
#define ROW(m, i) ((Vector *)&(m) + (i))
#define CLASS_OF(t) (gameThing_IsProp(t) ? fn_800A4468(gameThing_AsProp(t)) : 0)
#define CLIP_TIME(ch, at) \
    (Clock_GetGameMs(lbl_80593BE8) + (unsigned int)(((at) - (ch)->time) * (1.0f / (ch)->speed) * 1000.0f))
#define PROGRESS(from, to) (((float)Clock_GetGameMs(lbl_80593BE8) - (float)(from)) / (float)((to) - (from)))

extern "C" {
float lbl_8066BAA4 = 0.0f; // distance of the nearest attachment so far
float lbl_80553010[4] __attribute__((aligned(8))); // the hand's up, set for fn_800F804C; a Vector

extern char lbl_80593BE8[];
extern char lbl_8064AA80[];
extern char lbl_80593DD0[];

Actor *Controller_GetActor(void *self);
Actor *Controller_GetHeld(void *self);
Ent *Controller_GetHeldE(void *self) __asm__("Controller_GetHeld");
int Controller_IsHolding(void *self);
int Controller_IsAI(void *self);
int Controller_IsTimerActive(void *self);
int Controller_IsTimedMove(void *self);
void Controller_StartTimer(void *self, int ms);
void Controller_SetHeld(void *self, int handle, int b, int notify);
void Controller_SetTarget(void *self, void *thing, int b);
void Controller_SetTimedValue(void *self, int a, int b);
int gameThing_IsProp(void *c);
Prop *gameThing_AsProp(void *c);
int gameThing_IsActor(void *c);
void *gameThing_AsActor(void *c);
Ent *gameThing_AsActorK(void *c);
int gameThing_IsPlayerChar(void *c);
void *gameThing_AsPlayerChar(void *c);
int gameThing_GetHandle(Ent &c);
Actor *gameThing_FromHandle(int handle);
float gameThing_GetHeight(Ent &c);
void gameThing_Disable(void *c, int on);
void gameThing_Remove(void *c, int a, int b);
unsigned int Clock_GetGameMs(void *g);
void *memset(void *p, int c, unsigned long n);
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
void Vector_Add(Vector *out, Vector *a, Vector *b);
void Vector_AddTo(Vector *dst, Vector *src);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void Vector_AddScaledTo(Vector *out, Vector *dir, float s);
void Vector_Scale(Vector *out, Vector *v, float s);
void Vector_Set(Vector *v, float x, float y, float z);
void Vector_Normalize(Vector *v);
float Vector_NormalizeLen(Vector *v);
float Vector_Dot(Vector *a, Vector *b);
float Vector_Distance(Vector *a, Vector *b);
float Vector_Heading(Vector *v);
void Vector_TransformPoint(Vector *out, Vector *v, Matrix *m);
void Vector_Ctor(void *v) __asm__("__6Vector");
void Matrix_Copy(Matrix *dst, void *src);
void Matrix_Identity(void *m);
float Math_AngleDiff(float a, float b);
float Math_WrapAngle180(float a);
void Math_SinCosDeg(float deg, float *s, float *c);
int Math_LaunchAngles(Vector *from, Vector *to, float speed, float g, float *high, float *low);
void fn_8002FD50(void *a, void *b, int c, int d, float f, void *g, void *h, int i, int j, float k, int l, Vector *m, int n, int o);
int fn_800497CC(void *body, Vector *from, int a, void *ignore, int b, float f, int c);
int fn_8004A758(Vector *from, Vector *dir, float len, int mask, Placement *hit, void *ignore, void *world, int handle, int g);
void gameThing_FacePoint(Ent &c, Vector *p);
void gameThing_FaceDir(Ent &c, Vector *dir);
void fn_800629B4(void *self);
void Physics_SetVelocity(void *c, Vector *v);
void Physics_SetPosition(void *c, Vector *v);
void Physics_SetMatrix(void *c, void *m);
void Physics_SetKeyframed(void *c, int v);
int Physics_IsKeyframed(void *c);
void Physics_ZeroVelocity(Ent &c);
void Physics_SetFriction(Ent &c, float v);
void Physics_DisableCollision(Ent &c, void *thing);
void Physics_EnableCollision(Ent &c, void *thing);
void fn_8006EA0C(Matrix *out, void *m);
void *Ragdoll_Find(void *actor);
int Ragdoll_AttachToHand(void *grab, void *actor, int a, int b, int c, int d, int e, int f, int g);
void fn_80073ECC(void *grab, int a);
int fn_8007464C(void *grab);
void fn_8007FD34(void *c, void *holder);
int fn_8008572C(void *a, void *b);
int fn_8008582C(void *actor);
void *fn_80085928(void *actor);
void *fn_80085980(void *actor);
int fn_80085EBC(void *actor);
int fn_8008615C(void *actor);
int fn_80097CE8(Ent &c, int motion, int mode, float speed, void *set, float blend, float f);
int fn_8009AB64(void *c);
void fn_8009AD04(Ent &c, int v);
void fn_8009AD58(Ent &c, int v);
Model *fn_8009AD80(Ent &c);
void fn_8009AEC8(Ent &c, int v);
char *fn_8009AF80(Ent &c);
int fn_8009B04C(Ent &c);
int fn_8009B234(void *c);
Actor *fn_8009B270(void *c);
int fn_8009B2B4(void *c);
void fn_800A2B3C(void *c, int a, int b, int d, int e);
void fn_800A2F94(void *a, void *b, int c, int d, float f, Vector *pos, void *h, float k, int l);
float fn_800A4054(void *prop);
int fn_800A4130(void *prop);
int fn_800A4160(void *prop);
int fn_800A4370(void *prop);
int fn_800A4468(void *prop);
int fn_800A44D8(void *prop);
int fn_800A4598(void *prop);
Model *fn_800A45C8(void *prop);
void fn_800A4678(void *c, int v);
void fn_800AEBC8(void *c, int on);
void fn_800B0738(void *c);
void fn_800B07DC(void *c, int v);
int fn_800B0BEC(void *c);
int fn_800B10D8(void *c);
void fn_800B15E0(void *c, Matrix *m);
void fn_800B1624(void *c, Matrix *m);
void *fn_800B1668(Ent &c);
Vector *fn_800B1724(Ent &c);
Vector *fn_800B1750(Ent &c);
Vector *fn_800B177C(Ent &c);
float fn_800B1884(Ent &c, int id);
void *fn_800B1CC8(Ent &c);
int fn_800B1D48(void *c);
void fn_800B1F80(void *c);
int fn_800B23BC(void *c);
void *fn_800B24AC(Ent &c);
HkBody *fn_800B24ACA(Ent &c) __asm__("fn_800B24AC");
float fn_800B2670(Ent &c);
void fn_800B9CE8(void *a, int b, void *c, void *d);
void fn_800BDF20(void *self);
void fn_800BE638(void *self);
int fn_800C388C(void *self, Vector *dir, Vector *out, float f, Vector *outPos);
void fn_800C82A8(void *self, Vector *to, float time, float turn);
void fn_800C8358(void *self);
int fn_800CB7A0(void *self);
float fn_800CC1D4(void *self, int id, Vector *v);
void fn_800CC3A4(void *self);
void fn_800CC578(void *self, int a, int b);
int fn_800CC6AC(void *self);
int Controller_IsRooted(void *self);
int Controller_CanCancel(void *self);
int Controller_IsPowered(void *self);
void Controller_AllowCancel(void *self);
void Controller_DenyCancel(void *self);
ActorController *fn_800CD834(void *self);
int fn_800CD85C(void *self);
void fn_800CD894(void *self, int handle, int b);
Actor *fn_800CD930(void *self);
int fn_800CD974(void *self);
void fn_800D3398(void *self);
Ent *fn_800E9630(void *self, float range, Vector *dir, void *ignore, void *from);
int fn_8010CDCC(Ent &c, int event, void *target, int a3, int a4, int a5, int a6);
Ent *fn_80134870(void *a);
float fn_80199F24(Clip *clip, int tag);
Attachment *fn_801A4E5C(void *model, int id);
int fn_801A4F78(void *model, unsigned char kind, unsigned short index, Matrix *out, void *world);
int fn_801A5048(void *model, int id, Matrix *out, void *world);
int fn_801A5104(void *model, unsigned char kind, unsigned short index, Vector *out, void *world);
int fn_801A52D0(void *model, int id, Vector *out, void *world);
int fn_801A53C0(void *model, int (*visit)(void *, Attachment *, int, Matrix *, void *, int *), void *arg, int kind, int index, void *world);
int fn_801BA588(Vector *c, float r, void *m, Vector *box, float *dist);
void fn_801BC228(Matrix *m, Vector *out);
void fn_801BDF18(Vector *out, Vector *a, Vector *b);
void fn_801BEBBC(Vector *out, void *m, Vector *in);
HkRef fn_80317960(HkBody &body);
void *fn_80318E78(void *body);
void *fn_80318E84(void *body);
void *fn_80318EA8(void *body);
void fn_80393938(void *self, void *c, int flag);
void *fn_803A20D8(char *tbl, int a, void *self, int b, int c, int d, int e, float f);
void fn_8042D944(Matrix *m, Vector *rot, Vector *pos);
float *fn_8042FB28(Vector *v);
void fn_80434420(Matrix *dst, void *src);
void fn_80434BA4(Vector *out, void *v);
float fn_80434E0C(Placement *p);
void fn_80435530(Vector *v, float s);
void fn_80435754(Vector *v, void *m);
int Physics_IsLocked(void);
void fn_8043CEE4(Vector *out, Vector *v);
void fn_80446420(Matrix *m, Matrix *a);
void fn_80447218(void *box, void *m, int x, int y, int z, float *lo, float *hi);

int fn_800F64F0(register Controller *self, Ent *t, int now);
int Controller_DropHeld(register Controller *self, Ent *t, int push, int quiet);
int fn_800F880CA(Controller &self, Ent *t, int push, int quiet) __asm__("Controller_DropHeld");
int fn_800F92DC(register Controller *self, Ent *t, Vector *from, Vector *normal);

int fn_800F5CC8(register Controller *self, Ent *t, int any)
{
    switch (fn_800B0BEC(t)) {
    case 2:
    case 8: {
        HkBody *body = fn_800B24ACA(*t);
        if (!body)
            return 0;
        if (gameThing_IsProp(t) && !fn_800A4370(gameThing_AsProp(t)))
            return 0;
        if (fn_800B1D48(t) != 3)
            return 0;
        if (fn_80317960(*body).fn_80436294())
            return 0;
        if (Physics_IsKeyframed(t) && !fn_800B23BC(t))
            return 0;
        if (!any) {
            float reach = Controller_IsAI(self) ? 1.5f : 0.5f;
            if (!fn_801BA588(fn_800B1724(*Controller_GetActor(self)), fn_800B2670(*Controller_GetActor(self)) + reach, fn_800B1668(*t), t->box, 0))
                return 0;
            float lo = FLT_MAX;
            float hi = -FLT_MAX;
            fn_80447218(t->box, fn_800B1668(*t), 0, 0, 0, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 1, 1, 1, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 0, 0, 1, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 0, 1, 1, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 1, 1, 0, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 1, 0, 0, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 1, 0, 1, &lo, &hi);
            fn_80447218(t->box, fn_800B1668(*t), 0, 1, 0, &lo, &hi);
            float margin = (hi - lo) * 0.42f;
            margin = margin > 0.3f ? margin : 0.3f;
            float top = lo + margin;
            float bottom = Physics_IsKeyframed(t) ? lo - gameThing_GetHeight(*Controller_GetActor(self)) * 0.5f : lo - margin;
            float z = fn_800B1724(*Controller_GetActor(self))->z;
            if (!(z >= bottom ? z <= top : 0))
                return 0;
        }
        return 1;
        break;
    }
    default:
        return 0;
    }
    return 0;
}

void fn_800F61B4(register Controller *self, Ent *t, int asActor, int notify)
{
    if (asActor) {
        if (gameThing_IsActor(t) && fn_80085EBC(gameThing_AsActor(t))) {
            void *grab = Ragdoll_Find(gameThing_AsActor(t));
            if (!grab)
                return;
            if (Ragdoll_AttachToHand(grab, Controller_GetActor(self), 8, 2, 0, 0, 0, 0x21, 0)) {
                fn_800AEBC8(t, 1);
                fn_8009AD80(*t)->f4 |= 0x80;
            }
            fn_800CD894(self, 0, 0);
            Controller_SetHeld(self, gameThing_GetHandle(*t), 1, notify);
        }
    } else {
        t->vE8(Controller_GetActor(self));
        Physics_DisableCollision(*Controller_GetActor(self), t);
        fn_800B07DC(t, 1);
        Physics_SetKeyframed(t, 1);
        Physics_ZeroVelocity(*t);
        t->f2C = t->f2C | 0x80000000;
        fn_800CD894(self, 0, 0);
        Controller_SetHeld(self, gameThing_GetHandle(*t), 0, notify);
        fn_8007FD34(t, Controller_GetActor(self));
    }
}

int fn_800F63DC(register Controller *self, int handle, int now)
{
    Ent *t = (Ent *)gameThing_FromHandle(handle);
    if (!t || !fn_800F5CC8(self, t, 1))
        return 0;
    if (fn_800CC6AC(self) != 2 && fn_800CC6AC(self) != 3 && fn_800CC6AC(self) != 4)
        return 0;
    if (!fn_800F64F0(self, t, now))
        return 0;
    if (now)
        fn_800F61B4(self, t, 0, 1);
    return 1;
}

int fn_800F64F0(register Controller *self, Ent *t, int now)
{
    if (!t)
        return 0;
    if (self->fF0)
        Controller_DropHeld(self, gameThing_AsActorK(Controller_GetHeld(self)), 0, 0);
    if (fn_8009B234(t)) {
        Actor *holder = fn_8009B270(t);
        if (gameThing_IsPlayerChar(holder)) {
            void *c = fn_80085928(gameThing_AsPlayerChar(holder));
            if (!fn_800CD85C(c) || !fn_800F880CA(*fn_800CD834(c), t, 0, 0))
                return 0;
        }
    }
    int asActor = 0;
    if (gameThing_IsActor(t) && fn_80085EBC(gameThing_AsActor(t)))
        return 0;
    fn_800B1F80(t);
    fn_800CD894(self, gameThing_GetHandle(*t), asActor);
    if (!now)
        self->v30(0x14);
    return 1;
}

int fn_800F66C8(register Controller *self, int from)
{
    Controller_DenyCancel(self);
    if (!fn_800CD974(self))
        return 0;
    Ent *t = (Ent *)fn_800CD930(self);
    if (!t || !gameThing_IsProp(t))
        return 0;
    fn_8009AD04(*t, gameThing_GetHandle(*Controller_GetActor(self)));
    fn_8009AD58(*t, gameThing_GetHandle(*Controller_GetActor(self)));
    int size = fn_800A4468(t);
    int motion = 0xC4;
    self->f188 = 1;
    if (fn_800A4130(t)) {
        if (!fn_8008572C(Controller_GetActor(self), t)) {
            motion = 0xE8;
            self->f188 = 0;
        } else if (Physics_IsKeyframed(t)) {
            motion = 0xE9;
        } else {
            motion = 0xEA;
        }
    } else if (size) {
        if (fn_8008572C(Controller_GetActor(self), t) || (fn_8008615C(Controller_GetActor(self)) && Controller_IsPowered(self))) {
            motion = 0xCF;
        } else {
            motion = 0xE6;
            self->f188 = 0;
        }
    }
    int ms = fn_80097CE8(*Controller_GetActor(self), motion, 0, 30.0f, 0, 7.5f, -1.0f);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    if (ms > 0)
        Controller_StartTimer(self, ms);
    self->f10 = 0;
    return 1;
}

void fn_800F6960(register Controller *self)
{
    Ent *t = (Ent *)fn_800CD930(self);
    if (!t)
        t = (Ent *)Controller_GetHeld(self);
    if (!t || (fn_8009B234(t) && fn_8009B2B4(t) != gameThing_GetHandle(*Controller_GetActor(self)))) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(2);
        return;
    }
    fn_800BDF20(self);
    if (Controller_IsTimerActive(self)) {
        Model *model = fn_8009AD80(*t);
        if (!(self->f10 & 1) && (self->f10 & 2) == 0 && fn_800B24AC(*t))
            Physics_ZeroVelocity(*t);
        if (!(self->f10 & 1) && (self->f10 & 2)) {
            if (!fn_8009B04C(*Controller_GetActor(self))) {
                fn_800CD894(self, 0, 0);
                fn_800CC3A4(self);
                return;
            }
            self->f10 &= ~2;
            if (fn_800CD974(self) && t) {
                int asActor = self->fEC;
                if (asActor && gameThing_IsActor(t) && fn_80085EBC(gameThing_AsActor(t))) {
                    fn_800F61B4(self, t, 1, 0);
                } else {
                    if (gameThing_IsProp(t)) {
                        if (fn_800A4160(gameThing_AsProp(t))) {
                            fn_8002FD50(Controller_GetActor(self), t, 4, 3, 20.0f, fn_800B1724(*t), 0, 0x100, 1, 0.0f, 0, 0, 0xFF, 0xFF);
                            return;
                        }
                        if (gameThing_AsProp(t)->f2D4)
                            fn_80393938(t, fn_803A20D8(lbl_8064AA80, 0, t, 0, gameThing_AsProp(t)->f2D4, 0, 0, 0.0f), 1);
                        if (Physics_IsKeyframed(t) && gameThing_AsProp(t)->f2D8)
                            fn_80393938(t, fn_803A20D8(lbl_8064AA80, 0, t, 0, gameThing_AsProp(t)->f2D8, 0, 0, 0.0f), 1);
                        fn_800A2B3C(gameThing_AsProp(t), 1, 0, 0, 0);
                    }
                    fn_8010CDCC(*t, Physics_IsKeyframed(t) ? 0x82 : 0x83, t, 0, 0, 0, 0);
                    fn_800F61B4(self, t, 0, 0);
                    self->f18 |= 0x40000;
                    Matrix hand;
                    unsigned short size = CLASS_OF(t);
                    fn_801A4F78(fn_8009AD80(*Controller_GetActor(self)), 0x24, size, &hand, fn_800B1668(*Controller_GetActor(self)));
                    Matrix grip;
                    if (!fn_801A5048(model, self->f138, &grip, fn_800B1668(*t)))
                        Matrix_Copy(&grip, fn_800B1668(*t));
                    self->f10 |= 4;
                    Channel *ch = (Channel *)(fn_8009AF80(*Controller_GetActor(self)) + 0x2C);
                    float at = fn_80199F24(ch->clip, 0x2D);
                    if (at <= ch->time)
                        at = (ch->clip->length - ch->time) * 0.5f + ch->time;
                    self->f174 = CLIP_TIME(ch, at);
                    self->f174 = MIN(self->fB8 - 10, self->f174);
                    at = fn_80199F24(ch->clip, 0x2C);
                    if (at < 0.0f)
                        at = ch->time;
                    self->f170 = CLIP_TIME(ch, at);
                    self->f170 = MIN(self->f174, self->f170);
                    at = fn_80199F24(ch->clip, 0x30);
                    if (at <= ch->time)
                        at = ch->clip->length;
                    self->f17C = CLIP_TIME(ch, at);
                    self->f17C = MIN(self->fB8 - 10, self->f17C);
                    at = fn_80199F24(ch->clip, 0x2F);
                    if (at <= ch->time)
                        at = (ch->clip->length - ch->time) * 0.5f + ch->time;
                    self->f178 = CLIP_TIME(ch, at);
                    self->f178 = MIN(self->f17C, self->f178);
                    at = fn_80199F24(ch->clip, 0x33);
                    if (at <= ch->time)
                        at = ch->clip->length;
                    self->f184 = CLIP_TIME(ch, at);
                    self->f184 = MIN(self->fB8 - 10, self->f184);
                    at = fn_80199F24(ch->clip, 0x32);
                    if (at <= ch->time)
                        at = (ch->clip->length - ch->time) * 0.5f + ch->time;
                    self->f180 = CLIP_TIME(ch, at);
                    self->f180 = MIN(self->f184, self->f180);
                    Vector_Copy(&self->f150, ROW(grip, 3));
                    fn_801BC228(&grip, &self->f140);
                    at = Vector_Heading(ROW(hand, 1));
                    self->f13C = Math_AngleDiff(at, fn_8042FB28(&self->f140)[2]);
                    if (gameThing_IsProp(t)) {
                        if (fn_800A4130(gameThing_AsProp(t))) {
                            self->f13C = 180.0f;
                        } else if (fn_800A44D8(gameThing_AsProp(t))) {
                            float yaw = Vector_Heading(ROW(grip, 1));
                            float front = Math_AngleDiff(at, yaw);
                            float back = Math_AngleDiff(at, yaw + 180.0f);
                            self->f13C = MINF(front, back);
                            yaw = Vector_Heading(ROW(grip, 0));
                            front = Math_AngleDiff(at, yaw);
                            self->f13C = MINF(self->f13C, front);
                            back = Math_AngleDiff(at, yaw + 180.0f);
                            self->f13C = MINF(self->f13C, back);
                        }
                    }
                }
            }
            self->f10 |= 1;
        } else if ((self->f10 & 4) && (self->f18 & 0x40000)) {
            Matrix hand;
            unsigned short size = CLASS_OF(t);
            fn_801A4F78(fn_8009AD80(*Controller_GetActor(self)), 8, 2, &hand, fn_800B1668(*Controller_GetActor(self)));
            Matrix grip;
            if (!fn_801A5048(model, self->f138, &grip, fn_800B1668(*t)))
                Matrix_Copy(&grip, fn_800B1668(*t));
            Vector move;
            Vector turn;
            Vector goal;
            Vector unused;
            Vector pos;
            Vector rot;
            memset(&move, 0, sizeof(move));
            memset(&turn, 0, sizeof(turn));
            float height = PROGRESS(self->f170, self->f174);
            height = CLAMP01(height);
            float flat = PROGRESS(self->f178, self->f17C);
            flat = CLAMP01(flat);
            float angle = PROGRESS(self->f180, self->f184);
            angle = CLAMP01(angle);
            float cosine;
            Math_SinCosDeg(height * 90.0f, &height, &cosine);
            Math_SinCosDeg(flat * 90.0f, &flat, &cosine);
            if (height > 0.0f)
                move.z = (hand.m[14] - self->f150.z) * height;
            if (flat > 0.0f) {
                move.x = (hand.m[12] - self->f150.x) * flat;
                move.y = (hand.m[13] - self->f150.y) * flat;
            }
            if (angle > 0.0f) {
                *fn_8042FB28(&goal) = 0.0f;
                fn_8042FB28(&goal)[2] = self->f13C + Vector_Heading(ROW(hand, 1));
                fn_8042FB28(&goal)[1] = 0.0f;
                fn_801BDF18(&turn, &self->f140, &goal);
                fn_80435530(&turn, angle);
            }
            Vector_Add(&pos, &self->f150, &move);
            Vector_Add(&rot, &self->f140, &turn);
            Matrix m;
            fn_8042D944(&m, &rot, &pos);
            Attachment *a = fn_801A4E5C(model, self->f138);
            if (a) {
                Matrix inverse;
                fn_80434420(&inverse, a);
                fn_80446420(&m, &inverse);
            }
            fn_800B15E0(t, &m);
            if (height >= 1.0f && flat >= 1.0f && height >= 1.0f)
                self->f18 &= ~0x40000;
        }
        if (Controller_CanCancel(self) && (self->f10 & 1)) {
            fn_800CB7A0(self);
            self->f18 &= ~0x40000;
        }
        return;
    }
    if (self->f10 & 4)
        self->f18 &= ~0x40000;
    fn_8009AEC8(*Controller_GetActor(self), 0);
    if (Controller_GetActor(self)->v1D0(0.15f))
        self->v30(2);
    else
        self->v30(5);
}

int fn_800F7E90(register Controller *self, int to)
{
    if (Controller_IsHolding(self))
        fn_800629B4(self);
    if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self))) {
        fn_8009AD04(*gameThing_AsProp(Controller_GetHeld(self)), 0);
        fn_8009AD58(*gameThing_AsProp(Controller_GetHeld(self)), 0);
    }
    fn_800CD894(self, 0, 0);
    self->f18 &= ~0x40000;
    return 1;
}

int fn_800F7F88(register Controller *self, int channel, int event, int a, int b)
{
    switch (event) {
    case 5:
    case 0x2C:
    case 0x2F:
    case 0x32:
        if (!(self->f10 & 1))
            self->f10 |= 2;
        break;
    case 0x12:
        Controller_AllowCancel(self);
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_800F804C(void *model, Attachment *a, int index, Matrix *m, void *arg, int *best)
{
    Controller *self = (Controller *)arg;
    Ent *t = (Ent *)fn_800CD930(self);
    if (a->f42 != (unsigned short)fn_8009AB64(t))
        return 0;
    if (*best == -1)
        *best = index;
    if (Vector_Dot(ROW(*m, 2), (Vector *)lbl_80553010) < 0.85f)
        return 0;
    float d = Vector_Distance(ROW(*m, 3), fn_800B1724(*Controller_GetActor(self)));
    if (d < lbl_8066BAA4) {
        *best = index;
        lbl_8066BAA4 = d;
    }
    return 0;
}

void fn_800F8190(register Controller *self, Ent *t)
{
    Matrix hand;
    unsigned short size = CLASS_OF(t);
    fn_801A4F78(fn_8009AD80(*Controller_GetActor(self)), 0x24, size, &hand, fn_800B1668(*Controller_GetActor(self)));
    Vector_Copy((Vector *)lbl_80553010, ROW(hand, 2));
    lbl_8066BAA4 = FLT_MAX;
    Model *model = 0;
    if (gameThing_IsProp(t) && fn_800A4598(gameThing_AsProp(t)))
        model = fn_800A45C8(gameThing_AsProp(t));
    if (!model)
        model = fn_8009AD80(*t);
    self->f138 = fn_801A53C0(model, fn_800F804C, self, 0x12, -1, fn_800B1668(*t));
}

int fn_800F8334(register Controller *self, int from)
{
    if (!fn_800CD974(self))
        return 0;
    Matrix m;
    Vector pos;
    Vector unused;
    Ent *t = (Ent *)fn_800CD930(self);
    if (!t)
        return 0;
    if (t && !fn_8009AD80(*t))
        return 0;
    fn_800B1624(t, &m);
    pos = ((Vector *)&m)[3];
    if (self->fEC) {
        Matrix_Identity(self->fF8);
        Vector dir;
        Vector_Sub(&dir, &pos, fn_800B1724(*Controller_GetActor(self)));
        Vector_Normalize(&dir);
        Vector to;
        Vector_AddScaled(&to, &pos, &dir, -(fn_800B2670(*Controller_GetActor(self)) + fn_800B2670(*t) / 2.0f));
        float want = Vector_Heading(&dir);
        float yaw = Vector_Heading(fn_800B1750(*Controller_GetActor(self)));
        float turn = Math_WrapAngle180(want - yaw);
        fn_800C82A8(self, &to, 0.1f, turn);
    } else {
        fn_800F8190(self, t);
        Vector dir;
        if (self->f138 == -1) {
            Vector_Sub(&dir, fn_800B1724(*t), fn_800B1724(*Controller_GetActor(self)));
        } else {
            Model *model = 0;
            if (gameThing_IsProp(t) && fn_800A4598(gameThing_AsProp(t)))
                model = fn_800A45C8(gameThing_AsProp(t));
            if (!model)
                model = fn_8009AD80(*t);
            Vector at;
            fn_801A52D0(model, self->f138, &at, 0);
            Vector_Sub(&dir, &at, fn_800B1724(*Controller_GetActor(self)));
        }
        Vector_Normalize(&dir);
        float want = Vector_Heading(&dir);
        float yaw = Vector_Heading(fn_800B1750(*Controller_GetActor(self)));
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
    }
    return 1;
}

void fn_800F8710(register Controller *self)
{
    if (Controller_IsTimedMove(self)) {
        fn_800C8358(self);
        return;
    }
    self->v30(0x13);
}

int fn_800F8798(register Controller *self, int to)
{
    return 1;
}

int fn_800F87CC(register Controller *self, int channel, int event, int a, int b)
{
    return 0;
}

int Controller_DropHeld(register Controller *self, Ent *t, int push, int quiet)
{
    if (!self->fF0)
        return 0;
    if (!t || gameThing_GetHandle(*t) != self->fF0)
        return 0;
    if (fn_8009B270(t) != Controller_GetActor(self))
        return 0;
    if (self->fF4) {
        void *grab = Ragdoll_Find(gameThing_AsActor(t));
        if (!grab)
            goto fail;
        if (fn_8007464C(grab) != gameThing_GetHandle(*Controller_GetActor(self)))
            goto fail;
        fn_80073ECC(grab, 0);
        fn_800AEBC8(t, 0);
        fn_8009AD80(*t)->f4 &= ~0x80;
    } else {
        Physics_SetMatrix(t, fn_800B1668(*t));
        Physics_EnableCollision(*Controller_GetActor(self), t);
        fn_800B0738(t);
        t->vE8(0);
        Physics_SetKeyframed(t, 0);
        Physics_ZeroVelocity(*t);
        t->f2C = t->f2C & 0x7FFFFFFF;
        if (!quiet) {
            Controller_SetTimedValue(self, gameThing_GetHandle(*t), 1000);
            Vector from;
            unsigned short size = CLASS_OF(t);
            fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x24, size, &from, fn_800B1668(*Controller_GetActor(self)));
            fn_800F92DC(self, t, &from, 0);
        }
    }
    if (push) {
        Vector v;
        Vector_Scale(&v, fn_800B177C(*Controller_GetActor(self)), 10.0f);
        Vector_AddScaledTo(&v, fn_800B1750(*Controller_GetActor(self)), -5.0f);
        Physics_SetVelocity(t, &v);
    }
    Controller_SetHeld(self, 0, 0, 1);
    return 1;
fail:
    Controller_SetHeld(self, 0, 0, 1);
    return 0;
}

int Controller_ThrowHeld(register Controller *self)
{
    if (self->state == 0x12)
        return 0;
    if (!Controller_IsHolding(self))
        return 0;
    self->v30(0x12);
    return 1;
}

int fn_800F8C34(register Controller *self, int from)
{
    float speed = 30.0f;
    float range;
    Vector dir;
    fn_800CC578(self, 0, 0);
    self->f10 = 0;
    Ent *held = (Ent *)Controller_GetHeld(self);
    if (!held)
        return 1;
    int size = CLASS_OF(held);
    if (Controller_IsPowered(self))
        range = fn_800B1884(*Controller_GetActor(self), size + 0x2E);
    else
        range = fn_800B1884(*Controller_GetActor(self), size + 0x31);
    Vector stick;
    float tilt = fn_800CC1D4(self, 0, &stick);
    if (tilt > 0.2f)
        Vector_Copy(&dir, &stick);
    else
        Vector_Copy(&dir, fn_800B1750(*Controller_GetActor(self)));
    Ent *target = 0;
    Controller_SetTarget(self, 0, 0);
    target = fn_800E9630(self, range, &dir, 0, 0);
    if (fn_8008582C(Controller_GetActor(self)))
        target = fn_80134870(fn_80085980(Controller_GetActor(self)));
    if (target)
        gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
    else
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
    if (Controller_IsPowered(self))
        speed = 45.0f;
    int ms = -1;
    if (self->state == 0x17 || self->state == 5) {
        int motion = 0xDA;
        self->b5 = self->state;
        if (fn_800A4130(gameThing_AsProp(held)))
            motion = 0xEE;
        else if (size)
            motion = 0xDD;
        ms = fn_80097CE8(*Controller_GetActor(self), motion, 0, speed, 0, 7.5f, -1.0f);
    }
    if (ms == -1) {
        int motion = 0xC8;
        if (fn_800A4130(gameThing_AsProp(held)))
            motion = 0xEE;
        else if (target && Vector_Distance(fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self))) < 2.0f)
            motion = 0xE7;
        else if (size)
            motion = 0xD3;
        ms = fn_80097CE8(*Controller_GetActor(self), motion, 0, speed, 0, 7.5f, -1.0f);
        Physics_ZeroVelocity(*Controller_GetActor(self));
    }
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    if (ms > 0)
        Controller_StartTimer(self, ms);
    return 1;
}

void fn_800F90CC(register Controller *self)
{
    if (self->b5 == 0x17)
        fn_800D3398(self);
    if (self->b5 == 5 && !Controller_IsHolding(self) && fn_800C388C(self, 0, 0, 0.7f, 0))
        goto end;
    if (Controller_IsRooted(self))
        Physics_ZeroVelocity(*Controller_GetActor(self));
    else
        fn_800BE638(self);
    if (Controller_IsTimerActive(self))
        return;
end:
    fn_800CC3A4(self);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    if (self->b5 == 0x17)
        self->v30(0x17);
    else
        self->v30(2);
}

int fn_800F924C(register Controller *self, int to)
{
    if (Controller_IsHolding(self)) {
        Physics_EnableCollision(*Controller_GetActor(self), Controller_GetHeld(self));
        Controller_SetHeld(self, 0, 0, 1);
    }
    return 1;
}

int fn_800F92DC(register Controller *self, Ent *t, Vector *from, Vector *normal)
{
    if (Physics_IsLocked())
        return 0;
    int hit = 0;
    Vector center;
    fn_80434BA4(&center, fn_80318E84(fn_800B24AC(*t)));
    Vector start;
    Vector_Copy(&start, from);
    from->z = center.z;
    Vector dir;
    Vector_Sub(&dir, &center, from);
    float len = Vector_NormalizeLen(&dir);
    Placement p;
    if (fn_8004A758(from, &dir, len, 0x8001, &p, 0, fn_800B1CC8(*Controller_GetActor(self)), gameThing_GetHandle(*Controller_GetActor(self)), 10)) {
        Vector stop;
        Vector_AddScaled(&stop, from, &dir, fn_80434E0C(&p) - 0.1f);
        Matrix m;
        fn_8006EA0C(&m, fn_80318EA8(fn_800B24AC(*t)));
        Matrix inverse;
        fn_80434420(&inverse, &m);
        Vector local;
        Vector_TransformPoint(&local, &stop, &inverse);
        Vector offset;
        fn_80434BA4(&offset, fn_80318E78(fn_800B24AC(*t)));
        Vector move;
        Vector_Sub(&move, &local, &offset);
        fn_80435754(&move, &m);
        Vector_AddTo(&t->fA8, &move);
        Physics_SetPosition(t, &t->fA8);
        hit = 1;
    }
    int r = fn_800497CC(fn_800B24AC(*t), from, 1, fn_800B24AC(*Controller_GetActor(self)), t->vB0(), -0.11f, 3);
    hit = hit || r != 3;
    if (gameThing_IsProp(t) && (r == 2 || r == 0))
        fn_800A2F94(gameThing_AsProp(t), 0, 7, 0, fn_800A4054(gameThing_AsProp(t)), 0, 0, 0.0f, 0);
    if (hit && normal) {
        Vector now;
        fn_80434BA4(&now, fn_80318E84(fn_800B24AC(*t)));
        Vector_Sub(normal, &now, &center);
        Vector_Normalize(normal);
    }
    return hit;
}

void Controller_RemoveHeld(register Controller *self)
{
    if (!Controller_IsHolding(self))
        return;
    Ent *t = (Ent *)Controller_GetHeld(self);
    Controller_DropHeld(self, t, 0, 1);
    if (fn_800B10D8(t))
        gameThing_Disable(t, 1);
    else
        gameThing_Remove(t, 0, 1);
}

int fn_800F97F4(register Controller *self, int channel, int event, int a, int b)
{
    switch (event) {
    case 4: {
        if (!Controller_IsHolding(self) || !gameThing_IsProp(Controller_GetHeld(self)))
            return 0;
        Ent &c = *Controller_GetHeldE(self);
        int base = gameThing_IsProp(&c) ? fn_800A4468(gameThing_AsProp(&c)) : 0;
        Vector v20;
        Vector v30;
        float f40;
        Ent *p;
        float f48;
        if (Controller_IsPowered(self)) {
            f40 = fn_800B1884(*Controller_GetActor(self), base + 0x31);
            f48 = fn_800B1884(*Controller_GetActor(self), base + 0x71);
        } else {
            f40 = fn_800B1884(*Controller_GetActor(self), base + 0x2E);
            f48 = fn_800B1884(*Controller_GetActor(self), base + 0x6E);
        }
        fn_800A4678(&c, 0);
        p = fn_800E9630(self, f40, 0, 0, 0);
        Physics_SetKeyframed(&c, 0);
        fn_800B0738(&c);
        fn_8009AD04(c, gameThing_GetHandle(*Controller_GetActor(self)));
        fn_8009AD58(c, gameThing_GetHandle(*Controller_GetActor(self)));
        c.f2C = c.f2C & 0x7FFFFFFF;
        c.vE8(0);
        Physics_SetMatrix(&c, fn_800B1668(c));
        int f4c = 0;
        Vector v50;
        {
            Vector v60;
            unsigned short s70 = gameThing_IsProp(&c) ? fn_800A4468(gameThing_AsProp(&c)) : 0;
            fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x24, s70, &v60, fn_800B1668(*Controller_GetActor(self)));
            f4c = fn_800F92DC(self, &c, &v60, &v50);
        }
        fn_80434BA4(&v20, fn_80318E84(fn_800B24AC(c)));
        if (p) {
            Vector v60;
            Vector v78;
            float f88;
            float f8c;
            float f90;
            float f94;
            p->v30(&v60, 0);
            Vector_Sub(&v78, &v60, &v20);
            f94 = Vector_NormalizeLen(&v78);
            if (!Math_LaunchAngles(&v20, &v60, f48, 20.0f, &f8c, &f90))
                goto steer;
            f88 = f8c;
            if (f88 < -50.0f)
                goto steer;
            {
                Vector v98;
                *fn_8042FB28(&v98) = f88;
                fn_8042FB28(&v98)[2] = Vector_Heading(&v78);
                fn_8042FB28(&v98)[1] = 0.0f;
                fn_801BEBBC(&v30, lbl_80593DD0, &v98);
                fn_80435530(&v30, f48);
                if (gameThing_IsActor(p) && fn_80085928(gameThing_AsActor(p)))
                    fn_800B9CE8(fn_80085928(gameThing_AsActor(p)), 2, &c, Controller_GetActor(self));
            }
        } else {
        steer:
            Vector_Copy(&v30, fn_800B1750(*Controller_GetActor(self)));
            v30.z += 0.2f;
            Vector_Normalize(&v30);
            fn_80435530(&v30, f48);
        }
        if (f4c) {
            Vector v98;
            fn_8043CEE4(&v98, &v30);
            if (Vector_Dot(&v98, &v50) < -0.2f)
                Vector_Set(&v30, 0.0f, 0.0f, 5.0f);
        }
        Physics_SetVelocity(&c, &v30);
        Controller_SetTimedValue(self, gameThing_GetHandle(c), 1000);
        fn_8010CDCC(*Controller_GetActor(self), 0x22, &c, 0, 0, 0, 0);
        break;
    }
    default:
        return 0;
    }
    return 1;
}

void fn_800F9ED8(int init, int priority)
{
    if (priority == 0xFFFF && init) {
        Vector_Ctor(lbl_80553010);
    } else {
    }
}

void fn_800F9F44(void)
{
    fn_800F9ED8(1, 65535);
}
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800F9F44;

// .rodata 0x8048E154-0x8048E1C8, which nothing references
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F800000, 0x3C8EFA35, 0x00000000, 0x3F800000, 0x00000000\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F800000\n"
        "\t.4byte 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x3F800000\n"
        "\t.4byte 0x3F99999A, 0x3F4CCCCD, 0x40000000, 0x3F000000, 0x3F4CCCCD\n"
        "\t.4byte 0x3F4CCCCD, 0x3F800000, 0x3FA00000, 0x3F400000, 0x000007D0\n"
        "\t.4byte 0x00000000, 0x3F800000, 0x3F000000, 0x3FC00000\n"
        "\t.size unused_rodata,0x74\n\t.text");
