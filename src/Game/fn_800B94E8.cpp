// The controller: constructors, destructors, turning and the helpers after them (docs/controller.md row 5).

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x, y, z, w;
} __attribute__((aligned(8)));

struct Matrix {
    float m[4][4];
};

class Controller;
class ActorController;

typedef void (ActorController::*StateFn)();
typedef int (ActorController::*EventFn)(void *ch, int type, int value, int extra);

struct StateEntry { // 0x54 bytes
    StateFn run; // +0x0
    StateFn update; // +0x8
    StateFn enter; // +0x10
    StateFn exit; // +0x18
    EventFn events; // +0x20
    StateFn contact; // +0x28
    char name[0x20]; // +0x30
    int f50; // +0x50
};

class Input
{
public:
    char pad0[0x5BC];
    virtual ~Input();
    virtual void v10();
    virtual void v18();
};

struct Ent {
    int f0;
};

class Actor : public Ent
{
public:
    char pad4[0x194];
    virtual void v08();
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
    virtual void v150();
    virtual void v158();
    virtual void v160();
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
    virtual int v1D0(float t); // vptr +0x198
};

class Player : public Actor
{
public:
    char pad19C[0x240];
    Controller *controller; // +0x3DC
};

class Controller // 0x3B0 bytes
{
public:
    int kind;
    char pad4[2];
    unsigned char f6;
    unsigned char f7;
    unsigned char state; // +0x8
    unsigned char f9;
    char padA[2];
    unsigned int fC;
    int f10;
    unsigned int f14;
    unsigned int flags; // +0x18
    char pad1C[4];
    Vector vec20;
    float f30;
    char pad34[8];
    int f3C;
    char f40[0x28];
    char f68[0x28];
    char pad90[0x10];
    Vector vecA0;
    int fB0;
    unsigned int fB4;
    unsigned int fB8;
    unsigned int fBC;
    unsigned int fC0;
    int fC4;
    int fC8;
    char padCC[8];
    int fD4;
    char padD8[0xC];
    Actor *actor; // +0xE4
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    Matrix mF8;
    char pad138[8];
    Vector vec140;
    Vector vec150;
    Vector vec160;
    char pad170[0x18];
    int f188;
    int f18C;
    char pad190[0xC];
    int f19C;
    int f1A0;
    Input *input; // +0x1A4
    char pad1A8[8];
    char f1B0[0x1E0];
    int f390;
    int f394;
    int f398;
    int f39C;
    int f3A0;
    int f3A4;
    int f3A8;
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30(int state);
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
    virtual void v128(); // vptr +0x3AC
};

class ActorController : public Controller // 0x960 bytes
{
public:
    char pad3B0[4];
    int f3B4[9];
    float f3D8;
    float f3DC;
    char pad3E0[4];
    int f3E4;
    char pad3E8[5];
    unsigned char f3ED;
    unsigned char f3EE;
    unsigned char f3EF;
    int f3F0;
    char pad3F4[0x3C];
    Vector vec430;
    Vector vec440;
    Vector vec450;
    char pad460[0x10];
    Vector heading; // +0x470
    int f480;
    char pad484[4];
    float f488;
    float f48C;
    Matrix m490;
    Vector vec4D0;
    char pad4E0[8];
    int f4E8;
    StateFn f4EC;
    char pad4F4[0xC];
    Vector vec500;
    char pad510[0x10];
    Vector vec520;
    int f530;
    int f534;
    char pad538[8];
    Vector vec540;
    int f550;
    char pad554[4];
    int f558;
    char pad55C[0xC];
    int f568;
    short f56C;
    char pad56E[2];
    int f570;
    char pad574[0xC];
    char f580[7][0x80];
    void *f900;
    char pad904[0xC];
    Vector vec910;
    Vector vec920;
    Vector vec930;
    char pad940[0x14];
    float f954;
    char pad958[8];
};

struct ControllerVptr {
    char pad0[0x3AC];
    void *vptr;
};

struct GameState {
    char pad[0x75C];
};

extern GameState lbl_80552110; // the game-state object G
extern char lbl_80593BE8[]; // the clock
extern StateEntry lbl_8066A160[38];
extern char lbl_804F54B0[], lbl_804F5348[]; // Controller's and ActorController's vtables
extern int lbl_8066B820;

__asm__(".section .rodata\n\t.4byte 0x6C696400\n\t.text"); // 8-aligns the claim: the tail of an "invalid" string no code reads

extern "C" {
void *memset(void *dst, int c, unsigned int n);
void __builtin_delete(void *p);
void Vector_Init(Vector *v) __asm__("__6Vector");
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Normalize(Vector *v);
float Vector_Heading(Vector *v);
void Vector_RotateZ(Vector *out, Vector *v, float angle);
void Matrix_Identity(Matrix *m);
float Math_WrapAngle180(float v);
unsigned int Clock_GetGameMs(void *clock);
float Clock_GetGameDelta(void *clock);
float fn_8043B3B0(void *clock);
void fn_8042D7B0(Matrix *m);
void fn_8006D418(void *p);
void fn_80446E10(void *p);
void fn_802368C4(void *p);
void fn_80446784(void *p);
void fn_8044655C(void *axis, float v, float w);

Player *fn_800945E4(GameState *g);
int fn_80432844(GameState *g);
int fn_80432870(GameState *g);
void fn_80092550(GameState *g, int unused);
int fn_80435878(GameState *g);
int fn_80432708(void *x);
void fn_8005736C(int a);
void fn_801AA328(void);
void fn_801336A0(int a, void *b, int c, int d);

Actor *Entity_GetActor(void *self);
void *fn_80085980(void *actor);
float fn_80085A04(void *actor);
int fn_80085EEC(void *actor);
int fn_80085F7C(void *actor);
int fn_800861EC(void *actor);
void fn_8005A9B8(Ent &actor, Vector *dir);
void fn_80066604(Ent &actor);
float fn_8008FDF0(void *model, int id);
int fn_80097CE8(Ent &actor, int anim, int mode, float speed, int set, float blend, float f);
void *fn_8009AD80(Ent &actor);
void *fn_8009AE00(Ent &actor);
void fn_8009AEC8(Ent &actor, int v);
char *fn_8009AF80(Ent &actor);
Vector *fn_800B1750(Ent &actor);
int gameThing_IsProp(void *thing);
int fn_800A4130(void *thing);
int fn_800A4438(void *thing);

void fn_800C98BC(void *self, void *target, int b);
void fn_800CA754(void *self);
int fn_800CC148(void *self, int id);
int fn_800CC60C(void *self);
int fn_800CC6DC(void *self);
int fn_800CD7D4(void *self);
Actor *fn_800CD9B0(void *self);
void *fn_800CDD30(void *self);
void fn_800CE30C(void *self);
void fn_800D93CC(void);
void fn_800E8474(void *self);

void fn_800B94E8(void)
{
    fn_800D93CC();
}

void fn_800B9518(void)
{
}

void fn_800B9534(void)
{
    if (fn_800945E4(&lbl_80552110) && fn_800945E4(&lbl_80552110)->controller) {
        fn_800945E4(&lbl_80552110)->controller->v40();
    }
}

void fn_800B95D4(void)
{
    if (fn_800945E4(&lbl_80552110) && fn_800945E4(&lbl_80552110)->controller) {
        fn_800945E4(&lbl_80552110)->controller->v50();
    }
}

Controller *fn_800B9674(register Controller *self)
{
    ((ControllerVptr *)self)->vptr = lbl_804F54B0;
    Vector_Init(&self->vec20);
    Vector_Init(&self->vecA0);
    fn_8042D7B0(&self->mF8);
    Vector_Init(&self->vec140);
    Vector_Init(&self->vec150);
    Vector_Init(&self->vec160);
    fn_8006D418(self->f1B0);
    self->kind = 0;
    self->state = 0;
    self->fC = 0;
    self->input = 0;
    self->f6 = 0;
    self->flags = 0;
    self->fB8 = 0;
    self->f1A0 = 0;
    self->f19C = 0;
    self->f3A4 = 0;
    self->fB0 = 0;
    self->fB4 = 0;
    self->f18C = 0;
    memset(self->f40, 0, sizeof(self->f40));
    memset(self->f68, 0, sizeof(self->f68));
    return self;
}

void fn_800B979C(register Controller *self, int inChrg)
{
    ((ControllerVptr *)self)->vptr = lbl_804F54B0;
    if (self->input) {
        delete self->input;
        self->input = 0;
    }
    if (inChrg & 1) {
        __builtin_delete(self);
    } else {
    }
}

ActorController *fn_800B9854(register ActorController *self, Actor *actor)
{
    fn_800B9674(self);
    ((ControllerVptr *)self)->vptr = lbl_804F5348;
    Vector_Init(&self->vec430);
    Vector_Init(&self->vec440);
    Vector_Init(&self->vec450);
    Vector_Init(&self->heading);
    fn_8042D7B0(&self->m490);
    Vector_Init(&self->vec4D0);
    Vector_Init(&self->vec500);
    Vector_Init(&self->vec520);
    Vector_Init(&self->vec540);
    {
        register char(*base)[0x80];
        register int n;
        register char(*p)[0x80];

        ({
            base = self->f580;
            p = self->f580;
        });
        n = 6;
        if (n != -1) {
            for (;;) {
                fn_80446E10(p);
                p++;
                n--;
                if (n == -1) {
                    break;
                }
            }
        }
    }
    Vector_Init(&self->vec910);
    Vector_Init(&self->vec920);
    Vector_Init(&self->vec930);
    self->kind = 1;
    memset(lbl_8066A160, 0, sizeof(lbl_8066A160));
    self->actor = actor;
    self->f10 = 0;
    self->f3ED = 0;
    self->f3C = 0;
    self->f480 = 0;
    self->f4EC = 0;
    self->f488 = 0.0f;
    self->f48C = 0.0f;
    self->f6 = 0;
    self->f7 = 0;
    self->f550 = 0;
    self->f558 = 0;
    self->fB0 = 0;
    self->fB4 = 0;
    self->f3E4 = 0;
    self->f568 = 0;
    self->f56C = 0;
    self->f570 = 0;
    self->f3F0 = 0;
    fn_800E8474(self);
    fn_800CE30C(self);
    fn_800CA754(self);
    self->f9 = 0;
    fn_800C98BC(self, 0, 1);
    self->fE8 = 0;
    self->fEC = 0;
    self->f188 = 1;
    self->fF0 = 0;
    self->fF4 = 0;
    Matrix_Identity(&self->mF8);
    self->f530 = 0;
    self->f534 = 0;
    memset(&self->vec540, 0, sizeof(self->vec540));
    self->f394 = 0;
    self->f390 = 0;
    self->f398 = 0;
    self->f39C = 0;
    self->f3A8 = 0;
    self->f900 = 0;
    self->fC8 = 0;
    self->fC4 = 0;
    self->fC0 = 0;
    self->fD4 = 0;
    self->f3A0 = 0;
    self->f4E8 = 0;
    return self;
}

void fn_800B9B24(register ActorController *self, int inChrg)
{
    ((ControllerVptr *)self)->vptr = lbl_804F5348;
    if (self->f900) {
        fn_802368C4(self->f900);
        self->f900 = 0;
    }
    self->f954 = 0.0f;
    if (self->input) {
        self->input->v18();
        delete self->input;
        self->input = 0;
    }
    fn_800B979C(self, inChrg);
}

void fn_800B9C28(register ActorController *self)
{
    self->f3B4[0] = 1;
    self->f3B4[8] = 7;
    self->f3B4[1] = 2;
    self->f3B4[2] = 3;
    self->f3B4[6] = 4;
    self->f3B4[3] = 6;
    self->f3B4[4] = 0xF;
    self->f3B4[5] = 0xF;
    self->f3B4[7] = 5;
    self->f3EE = 0;
}

int fn_800B9C98(register ActorController *self, int a)
{
    return 1;
}

void fn_800B9CC4(register ActorController *self, int a)
{
}

void fn_800B9CE8(register ActorController *self, int a, int b, int c)
{
    if (fn_800CC60C(self)) {
        fn_801336A0(a, fn_80085980(Entity_GetActor(self)), b, c);
    }
}

int fn_800B9D64(register ActorController *self, Vector *dir, float rate, int unused)
{
    float from;
    float to;
    float angle;
    float turn;
    Vector out;
    Vector want;

    Vector_Init(&out);
    Vector_Init(&want);
    Vector_Copy(&want, dir);
    want.z = 0.0f;
    Vector_Normalize(&want);
    if (self->flags & 0x1000000) {
        from = Vector_Heading(&self->heading);
    } else {
        from = Vector_Heading(fn_800B1750(*Entity_GetActor(self)));
    }
    to = Vector_Heading(&want);
    angle = to - from;
    angle = Math_WrapAngle180(angle);
    turn = __builtin_fabsf(angle) * 0.011111111f;
    turn = turn >= 0.4f ? (turn <= 1.0f ? turn : 1.0f) : 0.4f;
    turn *= fn_80085A04(Entity_GetActor(self)) * rate * Clock_GetGameDelta(lbl_80593BE8);
    angle = angle >= -turn ? (angle <= turn ? angle : turn) : -turn;
    if (angle != 0.0f) {
        Vector_RotateZ(&out, fn_800B1750(*Entity_GetActor(self)), angle);
        fn_8005A9B8(*Entity_GetActor(self), &out);
        if (self->flags & 0x1000000) {
            Vector_RotateZ(&self->heading, &self->heading, angle);
        }
    }
    if (fn_800CC6DC(self) == 0x17) {
        float lean = fn_8043B3B0(lbl_80593BE8) * angle / rate;

        if (__builtin_fabsf(lean) < 0.1f) {
            lean = 0.0f;
        } else if (fn_800CD9B0(self) && gameThing_IsProp(fn_800CD9B0(self))) {
            lean = 0.0f;
        }
        fn_8044655C(fn_8009AF80(*Entity_GetActor(self)) + 0x104, lean, fn_8008FDF0(fn_8009AE00(*Entity_GetActor(self)), 0x132));
    }
    return __builtin_fabsf(angle) > 0.01f;
}

__asm__(".section .rodata\n\t.float 0.0\n\t.long 0x3C360B61\n\t.float 0.25\n\t.float 1.0\n\t.float 0.0\n\t.long 0x3C360B61\n\t.float 0.25\n\t.float 1.0\n\t.text"); // 0x8048C33C-0x8048C35C, no code loads them

int fn_800BA0F8(register ActorController *self)
{
    if (fn_800CD7D4(self)) {
        return 0;
    }
    if (fn_8009AD80(*Entity_GetActor(self))) {
        fn_80446784(fn_8009AD80(*Entity_GetActor(self)));
    }
    self->flags |= 0x10000;
    if (Entity_GetActor(self)->v1D0(0.15f)) {
        fn_80066604(*Entity_GetActor(self));
        if (!fn_80085EEC(Entity_GetActor(self))) {
            if (fn_800861EC(Entity_GetActor(self))) {
                self->v30(0x25);
            } else {
                self->v30(2);
            }
        }
        fn_8009AEC8(*Entity_GetActor(self), 0);
    }
    return 1;
}

void fn_800BA2B8(register ActorController *self)
{
    self->flags &= ~0x10000;
    if (fn_800CC6DC(self) == 0x17 || (fn_80085F7C(Entity_GetActor(self)) && fn_800CC148(self, 9) && !Entity_GetActor(self)->v1D0(0.15f))) {
        Ent *target = (Ent *)fn_800CD9B0(self);

        if (target && gameThing_IsProp(target)) {
            if (fn_800A4130(target)) {
                fn_80097CE8(*Entity_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            } else if (fn_800A4438(target)) {
                fn_80097CE8(*Entity_GetActor(self), 0xDE, 1, 30.0f, 0, 7.5f, -1.0f);
            } else {
                fn_80097CE8(*Entity_GetActor(self), 0xDB, 1, 30.0f, 0, 7.5f, -1.0f);
            }
        } else {
            fn_80097CE8(*Entity_GetActor(self), 0x1E, 1, 30.0f, 0, 7.5f, -1.0f);
        }
    }
}

int fn_800BA4D8(register ActorController *self)
{
    if ((self->flags & 0x10000) == 0) {
        self->v120();
    }
    if (Clock_GetGameMs(lbl_80593BE8) < (unsigned int)lbl_8066B820) {
        return 0;
    }
    if (fn_80085EEC(Entity_GetActor(self)) != 0) {
        if (fn_80432844(&lbl_80552110) != 0 || fn_80432870(&lbl_80552110) != 0) {
            fn_80092550(&lbl_80552110, 0);
            return 1;
        }
    }
    if (fn_80435878(&lbl_80552110) == 0 && fn_80432708(fn_800CDD30(self)) != 0) {
        fn_8005736C(0);
        fn_801AA328();
        return 1;
    }
    return 0;
}
}
