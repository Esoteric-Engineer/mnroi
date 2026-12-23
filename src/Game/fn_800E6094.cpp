// A PLAYER state's steering step: finds a target and kicks the entity toward it (tuning fields 0x74-0x7D).
// fn_800E673C plays an effect from the table lbl_8064AA80, picked by its flag byte (PLAYER 79 + n).

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

class Vec4
{
public:
    float x;
    float y;
    float z;
    float w;
    Vec4(float a, float b, float c, float d);
} __attribute__((aligned(8)));

struct Ent {
    int pad;
};

struct PEnt : Ent { // matching_notes 44
    int x;
};

struct Other {
    char pad0[0x2D4];
    int f2D4;
    int f2D8;
};

struct Obj {
    char pad0[0x18];
    unsigned int f18;
    char pad1C[0x408 - 0x1C];
    unsigned char b408; // +0x408
};

struct Actor {
    char pad0[0x3DC];
    int f3DC; // +0x3DC
};

struct Target {
    char pad0[0x198];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5(Vector *out, int a); // vtable +0x30
};

extern char lbl_8064AA80[];
extern char lbl_80593DD0[];

extern "C" {
PEnt *Controller_GetActor(void *self);
int fn_800A4468(void *p);
int fn_800E5F04(void *self, void *other);
int fn_800CCA88(void *self);
float fn_800B1884(Ent &actor, int id);
void *fn_803A20D8(char *tbl, int a, void *self, int b, int c, int d, int e, float f);
void fn_80393938(void *self, void *c, int flag);
int fn_800664C0(void *self);
void fn_8006645C(void *self, int v);
void fn_800A2B3C(void *self, int a, int b, int c, int d);
Vector *fn_800B1750(Ent &actor);
Target *fn_800E9630(void *self, float f, Vector *v, void *a, void *b);
void *fn_800B24AC(void *self);
void *fn_80318E84(void *p);
void fn_80434BA4(Vector *out, void *v);
void Vector_Sub(Vector *out, Vector *a, void *b);
void Vector_Normalize(Vector *v);
int Math_LaunchAngles(Vector *a, Vector *b, float f, float g, float *f30, float *f34);
float *fn_8042FB28(void *p);
float Vector_Heading(Vector *v);
void fn_801BEBBC(Vector *out, void *m, Vector *in);
void fn_80435530(Vector *v, float s);
void fn_80065CB0(void *self, Vector *v);
int gameThing_IsActor(void *node);
void *gameThing_AsActor(void *node);
void *fn_80085928(void *p);
void fn_800B9CE8(void *a, int b, void *c, void *d);
void Vector_Copy(Vector *dst, void *src);
int fn_80171F8C(void);
void fn_803190C4(void *a, Vector *v);
int gameThing_GetHandle(void *self);
void Controller_SetTimedValue(void *self, int a, int b);
void *fn_800B14A0E(Ent &actor) __asm__("gameThing_AsActor");
int fn_8009ABC0(Ent &actor);
void Vector_Negate(Vector *v, void *e);
int fn_80086B6C(void *actor);
int fn_800ACD20(Ent &actor, int id);
void fn_8039F4D8(char *tbl, int a, void *n, int d, void *e, int one, float f1, float f2, int z1, int z2, float f3);
void fn_803A0588(char *tbl, int a, int b, void *n1, void *n2, int d, void *e, unsigned char fl);
void fn_803A0674(char *tbl, int a, int b, void *n1, void *n2, int d, void *e, unsigned char fl);
void fn_803A07C4(char *tbl, int a, int b, void *n1, void *n2, int d, void *e, unsigned char fl);
void fn_8039FF60(char *tbl, int a, int b, void *n, void *c, int d, void *e, unsigned char fl, unsigned char f2);
}

extern "C" int fn_800E6094(register void *self, Other *other)
{
    int base = fn_800A4468(other);
    float f10;
    float f14;
    Target *p = 0;
    int ret = 0;
    if (!fn_800E5F04(self, other))
        return 0;
    if (fn_800CCA88(self)) {
        f14 = fn_800B1884(*Controller_GetActor(self), base + 0x7D);
        f10 = fn_800B1884(*Controller_GetActor(self), base + 0x7A);
    } else {
        f10 = fn_800B1884(*Controller_GetActor(self), base + 0x74);
        f14 = fn_800B1884(*Controller_GetActor(self), base + 0x77);
    }
    if (other->f2D4) {
        fn_80393938(other, fn_803A20D8(lbl_8064AA80, 0, other, 0, other->f2D4, 0, 0, 0.0f), 1);
    }
    if (fn_800664C0(other) && other->f2D8) {
        fn_80393938(other, fn_803A20D8(lbl_8064AA80, 0, other, 0, other->f2D8, 0, 0, 0.0f), 1);
    }
    fn_8006645C(other, 0);
    fn_800A2B3C(other, 1, 0, 0, 0);
    if (f10 != 0.0f)
        p = fn_800E9630(self, f10, fn_800B1750(*Controller_GetActor(self)), other, other);
    if (p) {
        Vector v20;
        float f30;
        float f34;
        Vector v38;
        Vector v48;
        Vector v58;
        float f68;
        fn_80434BA4(&v20, fn_80318E84(fn_800B24AC(other)));
        p->s5(&v38, 0);
        Vector_Sub(&v58, &v38, &v20);
        Vector_Normalize(&v58);
        if (!Math_LaunchAngles(&v20, &v38, f14, 20.0f, &f30, &f34))
            goto steer;
        f68 = f34;
        if (f34 > 70.0f)
            f68 = f30;
        if (f68 < -50.0f)
            goto steer;
        *fn_8042FB28(&v48) = f68;
        fn_8042FB28(&v48)[2] = Vector_Heading(&v58);
        fn_8042FB28(&v48)[1] = 0.0f;
        {
            Vector v70;
            fn_801BEBBC(&v70, lbl_80593DD0, &v48);
            fn_80435530(&v70, f14);
            fn_80065CB0(other, &v70);
        }
        ret = 1;
        if (gameThing_IsActor(p) && fn_80085928(gameThing_AsActor(p)))
            fn_800B9CE8(fn_80085928(gameThing_AsActor(p)), 2, other, Controller_GetActor(self));
    } else {
    steer:
        Vector v70;
        Vector_Copy(&v70, fn_800B1750(*Controller_GetActor(self)));
        v70.z += 0.7f;
        v70.x += (float)fn_80171F8C() * 4.656612873077393e-10f * 0.4f - 0.2f;
        Vector_Normalize(&v70);
        fn_80435530(&v70, f14);
        fn_80065CB0(other, &v70);
        ret = 1;
    }
    if (fn_800B24AC(other)) {
        Vec4 w((float)fn_80171F8C() * 4.656612873077393e-10f * 15.0f, 0.0f, (float)fn_80171F8C() * 4.656612873077393e-10f * 20.0f, 0.0f);
        fn_803190C4(fn_800B24AC(other), (Vector *)&w);
    }
    Controller_SetTimedValue(self, gameThing_GetHandle(other), 1000);
    return ret;
}

extern "C" void fn_800E673C(register Obj *self, int a, int b, void *c, int d, void *e, unsigned char flags, unsigned char f2)
{
    unsigned char fl;
    int x;
    if (f2 && !(self->f18 & 0x1000))
        return;
    fl = 0;
    x = fn_8009ABC0(*Controller_GetActor(self));
    Vector v;
    Vector *pv = 0;
    if (e) {
        Vector_Negate(&v, e);
        pv = &v;
    }
    if (c && gameThing_IsActor(c)) {
        PEnt *act = Controller_GetActor(self);
        int g = ((Actor *)act)->f3DC;
        if (g) {
            if (fn_800CCA88(self))
                fl |= 1;
            if (fn_80086B6C(Controller_GetActor(self)))
                fl |= 2;
        }
        if (self->b408 && !(flags & 8))
            fn_8039F4D8(lbl_8064AA80, fn_800ACD20(*Controller_GetActor(self), self->b408 + 0x4F), gameThing_AsActor(c), d, e, 1, 0.0f, -99999.0f, 0, 0, 0.0f);
        if (flags & 0x10)
            fn_803A0588(lbl_8064AA80, a, b, fn_800B14A0E(*Controller_GetActor(self)), gameThing_AsActor(c), d, e, fl);
        else if (flags & 0x20)
            fn_803A0674(lbl_8064AA80, a, b, fn_800B14A0E(*Controller_GetActor(self)), gameThing_AsActor(c), d, e, fl);
        else if ((flags & 8) || (flags & 2))
            fn_803A07C4(lbl_8064AA80, a, b, fn_800B14A0E(*Controller_GetActor(self)), gameThing_AsActor(c), d, e, fl);
    } else {
        if (fn_800CCA88(self))
            fl |= 1;
        if (fn_80086B6C(Controller_GetActor(self)))
            fl |= 2;
        fn_8039FF60(lbl_8064AA80, a, b, fn_800B14A0E(*Controller_GetActor(self)), c, d, e, fl, f2);
    }
}
