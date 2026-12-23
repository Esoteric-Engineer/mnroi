// Melee state (0xB) update: faces the target, carries it while flag 0x400 is set (event 0x59), and routes combo inputs.

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
    Vector(float x, float y, float z, float w) __asm__("Float4_Init");
} __attribute__((aligned(8)));

struct Ent {
    int pad;
};

struct PEnt : Ent { // matching_notes 44
    int x;
};

struct ActBase : Ent {
    char d[0x194];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55(); virtual void s56();
    virtual int s57(float t); // +0x1D0
    virtual int s58(float a, Vector *v, float b); // +0x1D8
};

struct EObj {
    char pad0[0x10];
    unsigned int flags; // +0x10
    char pad14[0x18 - 0x14];
    unsigned int f18;
    char pad1C[0x3AC - 0x1C];
};

struct Obj : EObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(int state); // +0x30
};

struct Melee : Obj {
    char pad3B0[0x400 - 0x3B0];
    int i400;
    char pad404[0x4E4 - 0x404];
    int h4E4;
};

extern char lbl_80593BE8[];

extern "C" {
PEnt *Controller_GetActor(void *self);
ActBase *Entity_GetActorV(void *self) __asm__("Controller_GetActor");
int fn_80085EEC(void *actor);
void fn_800C7BEC(void *self);
void fn_800C05BC(void *self);
int Controller_IsTimedMove(void *self);
void Controller_StepTimedMove(void *self);
int Controller_IsTimerActive(void *self);
int fn_8009B04C(Ent &actor);
void fn_800BDFFC(void *self);
int fn_8008582C(void *actor);
int fn_800C4D70(void *self, int a, float f, int b);
int fn_800CC79C(void *self);
int fn_800E0458(void *self);
void fn_80066604(Ent &actor);
void Controller_Land(void *self, float z);
int fn_80097CE8(Ent &actor, int a, int mode, float speed, void *set, float blend, float f);
void Controller_StartTimer(void *self, int handle);
int fn_800DDCB4(void *self, int a, int b);
void fn_800BEAC0(void *self, int v);
void fn_80067050(Ent &actor, Vector *v);
float fn_800B1884(Ent &actor, int id);
float Clock_GetGameDelta(void *p);
int fn_80084A60(void *actor, float f);
void fn_800D3398(void *self);
void fn_800BE638(void *self);
int fn_800861EC(void *actor);
void fn_8009AEC8(Ent &actor, int v);
Ent *Controller_GetTarget(void *self);
int gameThing_IsActor(void *c);
void *gameThing_AsActor(void *c);
PEnt *Actor_GetController(void *p);
int fn_800CCCBC(Ent &c);
int fn_800CC85C(void *self);
void fn_800BE2F8(void *self, Vector *v);
Vector *fn_800B1724(Ent &actor);
Vector *fn_800B1750(Ent &actor);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
float Vector_NormalizeLen(Vector *v);
float Vector_Dot(Vector *a, Vector *b);
void fn_8005A9B8(Ent &actor, Vector *dir);
int Controller_GetState(Ent &c);
void fn_80065E54(void *p, Vector *v);
void fn_80065CB0(void *p, Vector *v);
void fn_800E8884(void *self);
int fn_800CC0BC(void *self, int id);
void fn_800DD3F8(void *self);
int Controller_TryJump(void *self, int v);
int fn_800DF03C(void *self, int a, int b);
int fn_800E07A4(void *self, int v);
int fn_800CC8BC(void *self);
int Controller_IsHolding(void *self);
int fn_800CC148(void *self, int id);
int fn_800E4048(void *self);
float fn_800CC1D4(void *self, int id, Vector *v);
int fn_800CBF20(void *self);
void *gameThing_FromHandle(int handle);
void fn_80066A48(Ent &actor, void *p);
}

extern "C" void fn_800DBF1C(register Melee *self)
{
    int f8 = 1;
    int fc = 0;
    Vector v10 = Vector(0.0f, 0.0f, 1.0f, 1.0f);
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->s5(1);
        return;
    }
    fn_800C7BEC(self);
    fn_800C05BC(self);
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    if (Controller_IsTimerActive(self)) {
        int f20 = 0;
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x37:
        case 0x38:
        case 0x3B:
        case 0xF0:
            self->f18 |= 0x80000000;
            fn_800BDFFC(self);
            fc = 1;
            if (fn_8008582C(Controller_GetActor(self)))
                f8 = 1;
            if (fn_800C4D70(self, 0, 0.0f, 0))
                return;
            break;
        case 0x48:
        case 0x49:
        case 0x4A:
        case 0x4B:
            self->f18 |= 0x80000000;
            fn_800BDFFC(self);
            fc = 1;
            if (!fn_800CC79C(self) && Entity_GetActorV(self)->s57(0.15f) && !fn_800E0458(self)) {
                fn_80066604(*Controller_GetActor(self));
                Controller_Land(self, 0.0f);
                return;
            }
            break;
        case 0x39:
            self->f18 |= 0x80000000;
            fn_800BDFFC(self);
            fc = 1;
            if (fn_800C4D70(self, 1, 0.0f, 0)) {
                fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
                Controller_StartTimer(self, 0);
                fn_800DDCB4(self, 0x3A, 0);
                return;
            }
            break;
        case 0x3C:
            self->f18 |= 0x80000000;
            fn_800BDFFC(self);
            fc = 1;
            if (fn_800C4D70(self, 1, 0.0f, 0)) {
                fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
                Controller_StartTimer(self, 0);
                fn_800DDCB4(self, 0x3D, 0);
                return;
            }
            break;
        case 0xAC:
        case 0xAD:
        case 0xAE:
        case 0xB3:
        case 0xB4:
        case 0xB5:
            self->f18 |= 0x80000000;
            f8 = 0;
            if (!fn_800CC79C(self) && fn_800C4D70(self, 1, 0.0f, 0)) {
                fn_800BEAC0(self, 0);
                if (!fn_800E0458(self)) {
                    Vector v28;
                    fn_80067050(*Controller_GetActor(self), &v28);
                    Controller_Land(self, v28.z);
                }
            }
            fn_800BDFFC(self);
            fc = 1;
            break;
        case 0x50:
        case 0x5F:
        case 0x9F:
        case 0xA0:
        case 0xA1:
        case 0xA2:
        case 0xA3:
        case 0xA4:
        case 0xBA:
        case 0xBB:
        case 0xBC:
            self->f18 &= ~0x80000000;
            f8 = 0;
            break;
        case 0x3E:
        case 0x3F:
        case 0x40:
            self->f18 |= 0x80000000;
            fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x29) * Clock_GetGameDelta(lbl_80593BE8));
            fn_800D3398(self);
            fn_800BE638(self);
            fc = 1;
            break;
        default:
            self->f18 &= ~0x80000000;
            if (!fn_800861EC(Controller_GetActor(self)) && !(self->flags & 2) && !Entity_GetActorV(self)->s58(0.7f, &v10, 0.7f)) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->s5(5);
                return;
            }
        }
        if (Controller_GetTarget(self) && gameThing_IsActor(Controller_GetTarget(self)) && Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))
            && fn_800CCCBC(*Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))))
            f8 = 0;
        if (fn_800CC85C(self)) {
            fn_80066604(*Controller_GetActor(self));
        } else if (!fc) {
            if (self->flags & 2)
                fn_800BDFFC(self);
            else
                fn_800BE2F8(self, &v10);
        }
        if (Controller_GetTarget(self)) {
            if (f8 && gameThing_IsActor(Controller_GetTarget(self)) && Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))
                && fn_800CCCBC(*Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))))
                f8 = 0;
            if (f8) {
                Vector v28;
                Vector_Sub(&v28, fn_800B1724(*Controller_GetTarget(self)), fn_800B1724(*Controller_GetActor(self)));
                v28.z = 0.0f;
                float f38 = Vector_NormalizeLen(&v28);
                if (f38 > 0.4f && Vector_Dot(&v28, fn_800B1750(*Controller_GetActor(self))) > 0.5f)
                    fn_8005A9B8(*Controller_GetActor(self), &v28);
            }
            if (gameThing_IsActor(Controller_GetTarget(self)) && Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))
                && Controller_GetState(*Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))) == 0xD)
                self->flags &= ~0x400;
            if (self->flags & 0x400) {
                void *f3c = gameThing_AsActor(Controller_GetTarget(self));
                Vector v28;
                if (f3c && gameThing_IsActor(f3c)) {
                    fn_80065E54(f3c, fn_800B1724(*Controller_GetActor(self)));
                    fn_80067050(*Controller_GetActor(self), &v28);
                    fn_80065CB0(f3c, &v28);
                }
            }
        }
        fn_800E8884(self);
        if (self->flags & 4) {
            if (fn_800CC0BC(self, 2) || self->flags & 0x800) {
                if (self->i400) {
                    fn_800DD3F8(self);
                    return;
                }
            }
            if (fn_800CC0BC(self, 5) || self->flags & 8) {
                if (Entity_GetActorV(self)->s57(0.15f)) {
                    fn_800BEAC0(self, 0);
                    if (Controller_TryJump(self, 0))
                        return;
                }
            }
            if (fn_800CC0BC(self, 0x12) || self->flags & 0x20000) {
                fn_800BEAC0(self, 0);
                if (Entity_GetActorV(self)->s57(0.15f)) {
                    if (fn_800DF03C(self, 0, 0))
                        return;
                } else {
                    if (fn_800E07A4(self, 0))
                        return;
                }
            }
        } else {
            if (fn_800CC0BC(self, 2) && self->i400) {
                self->flags |= 0x800;
                self->flags &= ~0x20008;
            }
            if (fn_800CC0BC(self, 5)) {
                self->flags |= 8;
                self->flags &= ~0x20800;
            }
            if (fn_800CC0BC(self, 0x12)) {
                self->flags |= 0x20000;
                self->flags &= ~0x808;
            }
        }
        if (self->flags & 0x10000) {
            if (fn_800CC0BC(self, 5) || self->flags & 8) {
                if (Entity_GetActorV(self)->s57(0.15f) && Controller_TryJump(self, 0))
                    return;
            }
        }
        if (fn_800CC8BC(self)) {
            if (fn_800CC0BC(self, 2)) {
                self->s5(2);
                if (fn_800DDCB4(self, 0, 0))
                    return;
            }
            if (fn_800CC0BC(self, 0x12)) {
                if (Entity_GetActorV(self)->s57(0.15f)) {
                    if (fn_800DF03C(self, 0, 0))
                        return;
                } else {
                    if (fn_800E07A4(self, 0))
                        return;
                }
            }
            if (Entity_GetActorV(self)->s57(0.15f)) {
                if (!Controller_IsHolding(self)) {
                    if (fn_800CC148(self, 0xC) && fn_800E4048(self))
                        return;
                    if (fn_800CC148(self, 0)) {
                        self->s5(0x15);
                        return;
                    }
                }
                if (fn_800CC148(self, 0xB) && !Controller_IsHolding(self)) {
                    self->s5(0xE);
                    return;
                }
                if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0)) {
                    self->f18 &= ~0x80;
                    return;
                }
                Vector v28;
                float f38 = fn_800CC1D4(self, 0, &v28);
                if (f38 > 0.1f) {
                    Controller_StartTimer(self, 0);
                    fn_8009AEC8(*Controller_GetActor(self), 0);
                    self->s5(4);
                }
            } else if (fn_800CC148(self, 9) && fn_800CBF20(self)) {
                if (fn_800861EC(Controller_GetActor(self)))
                    self->s5(0x25);
                else
                    self->s5(0x17);
            }
        }
        return;
    } else {
        self->f18 &= ~0x80000000;
    }
    switch (fn_8009B04C(*Controller_GetActor(self))) {
    case 0x9F:
    case 0xA0:
    case 0xA1:
    case 0xA2:
    case 0xA3:
    case 0xA4:
    case 0xAC:
    case 0xAD:
    case 0xAE:
    case 0xB3:
    case 0xB4:
    case 0xB5:
    case 0xBA:
    case 0xBB:
    case 0xBC: {
        void *f3c = gameThing_FromHandle(self->h4E4);
        if (f3c)
            fn_80066A48(*Controller_GetActor(self), f3c);
        break;
    }
    default:
        break;
    }
    if (Entity_GetActorV(self)->s57(0.15f))
        self->s5(2);
    else
        self->s5(5);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Controller_StartTimer(self, 0);
}
