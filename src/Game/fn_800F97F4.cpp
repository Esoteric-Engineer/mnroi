// A PLAYER state's lunge step: picks a target and steers the entity toward it (tuning fields 0x2E-0x31, 0x6E-0x71).

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct Ent {
    char pad0[0x2C];
    unsigned int f2C; // +0x2C
    char pad1[0x168];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28(int a); // vtable +0xE8
};

struct PEnt : Ent { // matching_notes 44
    int x;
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

struct Factors;

extern char lbl_80593DD0[];

extern "C" {
PEnt *Controller_GetActor(void *self);
int Controller_IsHolding(void *self);
Ent *Controller_GetHeld(void *self);
int gameThing_IsProp(Ent *c);
Ent *gameThing_AsProp(Ent *c);
int fn_800A4468(Ent *p);
int fn_800CCA88(void *self);
float fn_800B1884(Ent &actor, int id);
void fn_800A4678(Ent *c, int v);
Target *fn_800E9630(void *self, float f, Vector *v, void *a, void *b);
void fn_8006645C(void *self, int v);
void fn_800B0738(Ent *c);
int gameThing_GetHandle(Ent &actor);
void fn_8009AD04(Ent *c, int v);
void fn_8009AD58(Ent *c, int v);
int fn_800B1668(Ent &c);
void fn_80065F28(Ent *c, int v);
Factors *fn_8009AD80(Ent &actor);
int fn_801A5104(void *f, int kind, int a, void *vec, int e);
int fn_800F92DC(void *self, Ent *c, Vector *a, Vector *b);
void *fn_800B24AC(Ent *c);
void *fn_80318E84(void *p);
void fn_80434BA4(Vector *out, void *v);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
float Vector_NormalizeLen(Vector *v);
int Math_LaunchAngles(Vector *a, Vector *b, float f, float g, float *f30, float *f34);
float *fn_8042FB28(void *p);
float Vector_Heading(Vector *v);
void fn_801BEBBC(Vector *out, void *m, Vector *in);
void fn_80435530(Vector *v, float s);
int gameThing_IsActor(void *node);
void *gameThing_AsActor(void *node);
void *fn_80085928(void *p);
void fn_800B9CE8(void *a, int b, void *c, void *d);
Vector *fn_800B1750(Ent &actor);
void Vector_Copy(Vector *dst, void *src);
void Vector_Normalize(Vector *v);
void fn_8043CEE4(Vector *out, Vector *v);
float Vector_Dot(Vector *a, Vector *b);
void Vector_Set(Vector *v, float x, float y, float z);
void fn_80065CB0(Ent *c, Vector *v);
void Controller_SetTimedValue(void *self, int a, int b);
int fn_8010CDCC(Ent &self, int event, Ent *target, int a3, int a4, int a5, int a6);
}

extern "C" int fn_800F97F4(register void *self, int a4, int kind, int a6, int a7)
{
    switch (kind) {
    case 4: {
        if (!Controller_IsHolding(self) || !gameThing_IsProp(Controller_GetHeld(self)))
            return 0;
        Ent &c = *Controller_GetHeld(self);
        int base = gameThing_IsProp(&c) ? fn_800A4468(gameThing_AsProp(&c)) : 0;
        Vector v20;
        Vector v30;
        float f40;
        Target *p;
        float f48;
        if (fn_800CCA88(self)) {
            f40 = fn_800B1884(*Controller_GetActor(self), base + 0x31);
            f48 = fn_800B1884(*Controller_GetActor(self), base + 0x71);
        } else {
            f40 = fn_800B1884(*Controller_GetActor(self), base + 0x2E);
            f48 = fn_800B1884(*Controller_GetActor(self), base + 0x6E);
        }
        fn_800A4678(&c, 0);
        p = fn_800E9630(self, f40, 0, 0, 0);
        fn_8006645C(&c, 0);
        fn_800B0738(&c);
        fn_8009AD04(&c, gameThing_GetHandle(*Controller_GetActor(self)));
        fn_8009AD58(&c, gameThing_GetHandle(*Controller_GetActor(self)));
        c.f2C = c.f2C & 0x7FFFFFFF;
        c.s28(0);
        fn_80065F28(&c, fn_800B1668(c));
        int f4c = 0;
        Vector v50;
        {
            Vector v60;
            unsigned short s70 = gameThing_IsProp(&c) ? fn_800A4468(gameThing_AsProp(&c)) : 0;
            fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x24, s70, &v60, fn_800B1668(*Controller_GetActor(self)));
            f4c = fn_800F92DC(self, &c, &v60, &v50);
        }
        fn_80434BA4(&v20, fn_80318E84(fn_800B24AC(&c)));
        if (p) {
            Vector v60;
            Vector v78;
            float f88;
            float f8c;
            float f90;
            float f94;
            p->s5(&v60, 0);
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
        fn_80065CB0(&c, &v30);
        Controller_SetTimedValue(self, gameThing_GetHandle(c), 1000);
        fn_8010CDCC(*Controller_GetActor(self), 0x22, &c, 0, 0, 0, 0);
        break;
    }
    default:
        return 0;
    }
    return 1;
}
