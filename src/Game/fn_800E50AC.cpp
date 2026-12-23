// fn_800E50AC starts the entity's two PLAYER effect handles (tuning fields 0xCB, 0xCC).
// fn_800E5308 is a PLAYER state update (tuning field 0x26) that scans nearby targets.

struct Ent {
    int pad;
};

struct PEnt : Ent { // matching_notes 44
    int x;
};

struct Handle {
    char d[0xC8];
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
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48(int a, int b);
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53(int a, int b);
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
};

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct EObj {
    char pad0[0xC8];
    int fC8; // +0xC8
    char padCC[0x3AC - 0xCC];
};

struct EBase : EObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(int mode); // vtable +0x30
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36();
    virtual int s37(int id, void *pos, int a, float f, int b, int c, int d, int e); // vtable +0x130
};

struct ESub : EBase {
    int pad;
};

struct State : EBase {
    int pad;
};

struct Slot {
    char d[0x30];
};

struct Query {
    char pad0[0x40];
    Slot slot[0x80]; // +0x40
    unsigned int count; // +0x1840
    int pad1844;
    unsigned int mask; // +0x1848
    int pad184c;
};

struct Obj {
    char pad0[0x10];
    unsigned int flags; // +0x10
    char pad14[0xB0];
    int fC4;
    int fC8;
    char padCC[0x3A4 - 0xCC];
    Handle *h; // +0x3A4
    char pad3A8[0x534 - 0x3A8];
    void *p534;
};

extern "C" {
PEnt *Controller_GetActor(void *self);
int fn_80097CE8(Ent &actor, int a, int mode, float speed, void *set, float blend, float f);
void fn_80066604(Ent &actor);
void fn_8006645C(Ent &actor, int a);
void fn_800BED04(void *self, int a, int b);
void fn_800C05BC(void *self);
int fn_800ACD20(Ent &actor, int id);
Handle *fn_80393D0C(Ent &actor, int id, int a, int b);
int gameThing_GetHandle(Ent &actor);
void *fn_80114950(int a, int id);
void fn_80114D70(void *p, int v);
float fn_800B1884(Ent &actor, int id);
int fn_800861BC(void *actor);
float Clock_GetGameDelta(void *g);
int fn_80084A60(void *actor, float f);
int fn_800C388C(void *self, int a, int b, float f, int c);
int fn_800CC148(void *self, int id);
int Controller_IsAI(void *self);
void fn_8009AEC8(Ent &actor, int v);
unsigned int fn_804324EC(void *g);
int fn_8008627C(void *actor);
void fn_8004E9C8(Query *q);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int bit);
void fn_80434D18(Query *q, void *actor);
void *fn_800B1724(Ent &actor);
void *fn_800B1724P(void *p) __asm__("fn_800B1724");
void *fn_800B1CC8(Ent &actor);
void fn_8004E4B4(Query *q, void *pos, float r, void *world);
void *fn_80434C2C(Slot *s);
int gameThing_IsActor(void *c);
void *gameThing_AsActor(void *c);
int fn_8003119C(void *p);
ESub *Actor_GetController(void *p);
PEnt *fn_80085954P(void *p) __asm__("Actor_GetController");
EBase *fn_80085954E(void *p) __asm__("Actor_GetController");
int fn_800CD21C(void *e);
int fn_800CCC28(void *e);
void fn_800CD4CC(void *e, int v);
int fn_8010CDCC(Ent &actor, int event, void *target, int a3, int a4, int a5, int a6);
void fn_800CD484(void *self, int a);
void *Controller_GetTarget(void *self);
int gameThing_IsPlayerChar(void *c);
void *gameThing_AsPlayerChar(void *c);
int fn_800CCCBC(Ent &e);
void Vector_Sub(Vector *out, void *a, void *b);
void Vector_Normalize(Vector *v);
Vector *fn_800B1750(Ent &actor);
float Vector_Dot(Vector *a, Vector *b);
void fn_8005A828(Ent &actor, void *p);
}

extern char lbl_80593BE8[];
extern "C" unsigned int lbl_8066C7D8;
extern "C" int lbl_8066F060;

extern "C" int fn_800E50AC(register Obj *self, int unused)
{
    self->fC8 = 1;
    self->fC4 = 0;
    fn_80097CE8(*Controller_GetActor(self), 0x55, 0, 30.0f, 0, 7.5f, -1.0f);
    fn_80097CE8(*Controller_GetActor(self), 0x55, 1, 30.0f, 0, 7.5f, -1.0f);
    self->flags = 0x80;
    fn_80066604(*Controller_GetActor(self));
    fn_8006645C(*Controller_GetActor(self), 1);
    self->flags |= 0x80;
    fn_800BED04(self, 1, 1);
    fn_800C05BC(self);
    self->h = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xCB), 0xFF, 0xFF);
    if (self->h)
        self->h->s56();
    self->p534 = fn_80114950(gameThing_GetHandle(*Controller_GetActor(self)), 0x35);
    fn_80114D70(self->p534, 1000);
    Handle *h = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xCC), 0xFF, 0xFF);
    if (h)
        h->s56();
    return 1;
}

extern "C" void fn_800E5308(register State *self)
{
    float scale = fn_800B1884(*Controller_GetActor(self), 0x26);
    if (fn_800861BC(Controller_GetActor(self)))
        scale = 0.0f;
    if (!fn_80084A60(Controller_GetActor(self), Clock_GetGameDelta(lbl_80593BE8) * scale)) {
        self->s5(2);
        return;
    }
    if (!fn_800C388C(self, 0, 0, 0.7f, 0)) {
        self->s5(5);
        return;
    }
    int ok;
    ok = fn_800CC148(self, 0) && ((fn_800CC148(self, 7) && !Controller_IsAI(self)) || fn_800CC148(self, 0x17));
    if (fn_800861BC(Controller_GetActor(self)))
        ok = fn_800CC148(self, 0);
    if (!ok) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->s5(2);
        return;
    }
    self->fC8 += fn_804324EC(lbl_80593BE8);
    if (!(lbl_8066C7D8 & 3) && fn_8008627C(Controller_GetActor(self))) {
        Query q;
        void *e;
        unsigned int i;
        ESub *other;
        fn_8004E9C8(&q);
        fn_80434C88(&q);
        fn_80434CDC(&q, 0);
        fn_80434CDC(&q, 7);
        fn_80434CDC(&q, 4);
        fn_80434D18(&q, Controller_GetActor(self));
        fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), 1.5f, fn_800B1CC8(*Controller_GetActor(self)));
        for (i = 0; i < q.count; i++) {
            e = fn_80434C2C(&q.slot[i]);
            if (gameThing_IsActor(e) && fn_8003119C(gameThing_AsActor(e)) && Actor_GetController(gameThing_AsActor(e))) {
                other = Actor_GetController(gameThing_AsActor(e));
                if (!fn_800CD21C(other)
                    && fn_80085954E(gameThing_AsActor(e))->s37(0x6F, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0)
                    && fn_800CCC28(other))
                    fn_800CD4CC(other, 0);
            }
            lbl_8066F060 = 3;
            fn_8010CDCC(*Controller_GetActor(self), 0xE, 0, 0, 100, 0, 0);
        }
    }
    fn_800CD484(self, 1);
    void *t = Controller_GetTarget(self);
    if (t && gameThing_IsPlayerChar(t) && !fn_800CCCBC(*fn_80085954P(gameThing_AsPlayerChar(t)))) {
        Vector v;
        Vector_Sub(&v, fn_800B1724P(t), fn_800B1724(*Controller_GetActor(self)));
        v.z = 0.0f;
        Vector_Normalize(&v);
        if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &v) > 0.0f)
            fn_8005A828(*Controller_GetActor(self), fn_800B1724P(t));
    }
}
