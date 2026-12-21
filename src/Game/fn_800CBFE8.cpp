// The controller's static initializer and the in-class accessors and virtuals after it (docs/controller.md row 3).

class Controller;

typedef void (Controller::*StateFn)();
typedef int (Controller::*EventFn)(void *ch, int type, int value, int extra);

struct State { // 0x54 bytes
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
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual int v50(int button);
    virtual void v58();
    virtual int v60(int button);
    virtual void v68();
    virtual float v70(int button, void *out);
};

struct Ent {
    int f0;
};

struct Actor : Ent {
    int f4;
};

class Controller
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
    char pad10[4];
    unsigned int f14;
    unsigned int flags; // +0x18
    char pad1C[0x14];
    float f30;
    char pad34[8];
    int f3C;
    char pad40[0x70];
    int fB0;
    unsigned int fB4;
    unsigned int fB8;
    unsigned int fBC;
    unsigned int fC0;
    char padC4[0x20];
    Actor *actor; // +0xE4
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    char padF8[0x90];
    int f188;
    int f18C;
    char pad190[4];
    int f194;
    char pad198[0xC];
    Input *input; // +0x1A4
    char pad1A8[0x204];
    virtual void v08(); // vptr +0x3AC
};

class ActorController : public Controller
{
public:
    char pad3B0[4];
    int f3B4[9];
    float f3D8;
    float f3DC;
    char pad3E0[0xF];
    unsigned char f3EF;
    char pad3F0[8];
    float f3F8;
    int f3FC;
    char pad400[0x20];
    int f420;
    int f424;
    char pad428[0x58];
    int f480;
    char pad484[0xDC];
    int f560;
    int f564;
    int f568;
    char pad56C[0x3B4];
    char f920[0x40];
};

extern char lbl_80593BE8[]; // the clock
extern State lbl_8066A160[];
extern float lbl_8066BA58, lbl_8066BA5C;
extern float lbl_8066D6E0, lbl_8066D6E4, lbl_8066D6E8, lbl_8066D6EC;

extern "C" {
unsigned int Clock_GetGameMs(void *clock);
char *strncpy(char *dst, const char *src, unsigned n);
void *gameThing_FromHandle(int handle);
int gameThing_GetHandle(void *e);
int fn_80442774(void *slot);
int fn_8009B04C(Ent &actor);
int fn_8009AFC8(Ent &actor);
void fn_800629B4(Controller *self);
void fn_80061DF4(Controller *self);
int fn_800BD86C(Controller *self, void *ch, int type, int value, int extra);
void fn_800BB2D0();
void *fn_80085AF0(Actor *actor);
void *fn_80085B1C(Actor *actor);
void *fn_800CE5B0(ActorController *self);

void fn_800CBFE8(int init, int priority)
{
    if (priority == 0xFFFF && init) {
        lbl_8066D6E0 = 320.0f - lbl_8066BA58 * 0.5f;
        lbl_8066D6E4 = lbl_8066D6E0 + lbl_8066BA58 * 0.5f;
        lbl_8066D6E8 = 240.0f - lbl_8066BA5C * 0.5f;
        lbl_8066D6EC = lbl_8066BA5C * 0.5f + lbl_8066D6E8 - 12.0f;
    } else {
    }
}

// 0x8048CCE8-0x8048CD58: a word per pool entry no code here loads (tools/extern_pool.py)
__asm__(".section .rodata\n\t.fill 28, 4, 0x6F727068\n\t.text");

inline int sn_return_decl(int a) { return a; }

int fn_800CC0BC(register Controller *self, register int button)
{
    if (!self->input) {
        return 0;
    }
    return self->input->v50(button);
}

int fn_800CC148(register Controller *self, register int button)
{
    if (!self->input) {
        return 0;
    }
    return self->input->v60(button);
}

float fn_800CC1D4(register Controller *self, register int button, register void *out)
{
    if (!self->input || !out) {
        return 0.0f;
    }
    return self->input->v70(button, out);
}

void fn_800CC278(register Controller *self, register int a)
{
    self->f9 = self->f9 <= 9 ? self->f9 : 9;
}

unsigned int fn_800CC2B4(register Controller *self)
{
    return self->fB8;
}

int fn_800CC2E0(register Controller *self)
{
    return self->fB8 > Clock_GetGameMs(lbl_80593BE8);
}

int fn_800CC338(register Controller *self)
{
    return self->fBC > Clock_GetGameMs(lbl_80593BE8) || self->f18C;
}

void fn_800CC3A4(register Controller *self)
{
    self->fB8 = 0;
}

void fn_800CC3CC(register Controller *self)
{
    self->f3C = 0;
}

void fn_800CC3F4(register Controller *self, register int ms)
{
    self->fC0 = Clock_GetGameMs(lbl_80593BE8) + ms;
}

int fn_800CC440(register Controller *self)
{
    return self->fC0 > Clock_GetGameMs(lbl_80593BE8);
}

unsigned int fn_800CC498(register Controller *self)
{
    return Clock_GetGameMs(lbl_80593BE8) - self->fC;
}

unsigned int fn_800CC4E8(register Controller *self)
{
    return self->f14;
}

unsigned int fn_800CC514(register Controller *self)
{
    return self->flags;
}

void fn_800CC540(register Controller *self)
{
    self->f30 = 1.0f;
    self->flags &= ~0x8;
}

void fn_800CC578(register Controller *self, register int a, register int b)
{
    self->f6 = a;
    self->f7 = b;
}

int fn_800CC5B0(register Controller *self)
{
    return self->f6;
}

Actor *Entity_GetActor(register Controller *self)
{
    return self->actor;
}

int fn_800CC60C(register Controller *self)
{
    return !fn_800CE5B0((ActorController *)self) || fn_80442774(fn_800CE5B0((ActorController *)self));
}

void fn_800CC684(register Controller *self, register Actor *actor)
{
    self->actor = actor;
}

int fn_800CC6AC(register Controller *self)
{
    return self->state;
}

int fn_800CC6DC(register Controller *self)
{
    return self->state;
}

int fn_800CC70C(register Controller *self)
{
    return self->flags & 0x1;
}

int fn_800CC73C(register Controller *self)
{
    return self->flags & 0x10;
}

int fn_800CC76C(register Controller *self)
{
    return self->flags & 0x8;
}

int fn_800CC79C(register Controller *self)
{
    return self->flags & 0x4;
}

int fn_800CC7CC(register Controller *self)
{
    return self->flags & 0x20;
}

int fn_800CC7FC(register Controller *self)
{
    return self->flags & 0x2000;
}

int fn_800CC82C(register Controller *self)
{
    return self->flags & 0x80000;
}

int fn_800CC85C(register Controller *self)
{
    return self->flags & 0x100000;
}

int fn_800CC88C(register Controller *self)
{
    return self->flags & 0x200000;
}

int fn_800CC8BC(register Controller *self)
{
    return self->flags & 0x4000;
}

int fn_800CC8EC(register Controller *self)
{
    return fn_800CC6DC(self) == 0x8 || fn_800CC6DC(self) == 0x9 || fn_800CC6DC(self) == 0xA;
}

int fn_800CC96C(register Controller *self)
{
    return fn_800CC6DC(self) == 0x19 || fn_800CC6DC(self) == 0x1A;
}

int fn_800CC9D8(register Controller *self)
{
    return self->flags & 0x100;
}

int fn_800CCA08(register Controller *self)
{
    return fn_800CC6DC(self) == 0x16;
}

int fn_800CCA58(register Controller *self)
{
    return self->flags & 0x200;
}

int fn_800CCA88(register Controller *self)
{
    return self->flags & 0x400;
}

int fn_800CCAB8(register Controller *self)
{
    return self->flags & 0x40000000;
}

int fn_800CCAE8(register Controller *self)
{
    return fn_800CC6DC(self) == 0x1E;
}

int fn_800CCB38(register Controller *self)
{
    return fn_800CC6DC(self) == 0x8;
}

int fn_800CCB88(register Controller *self)
{
    return fn_800CC6DC(self) == 0x21;
}

int fn_800CCBD8(register Controller *self)
{
    return fn_800CC6DC(self) == 0x7;
}

int fn_800CCC28(register Controller *self)
{
    return self->flags & 0x8000 || fn_8009B04C(*Entity_GetActor(self)) == 0x7E || fn_8009B04C(*Entity_GetActor(self)) == 0x7D;
}

int fn_800CCCBC(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    int last = fn_8009AFC8(*Entity_GetActor(self));
    return last == 0x58 || last == 0x59 || last == 0x5A || last == 0x56 || last == 0x2E || last == 0x36 || clip == 0x5C;
}

int fn_800CCD8C(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return clip > 0x64 && clip <= 0x98;
}

int fn_800CCE00(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return clip == 0xC8 || clip == 0xD3;
}

int fn_800CCE78(register Controller *self)
{
    return fn_800CC6DC(self) == 0xD && self->flags & 0x2000000 && self->flags & 0x4000000;
}

int fn_800CCEEC(register Controller *self)
{
    return fn_800CC6DC(self) == 0xD && self->flags & 0x2000000 && !(self->flags & 0x4000000);
}

int fn_800CCF60(register Controller *self)
{
    return self->flags & 0x8000000;
}

int fn_800CCF90(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return clip == 0x72 || (clip > 0x7E && clip <= 0x9E);
}

int fn_800CD014(register Controller *self)
{
    return fn_800CC6DC(self) == 0x18;
}

int fn_800CD064(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return fn_800CC6DC(self) == 0xB && clip > 0x9E && clip <= 0xBC;
}

int fn_800CD0EC(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return fn_800CC6DC(self) == 0xC && clip > 0xA5 && clip <= 0xBF;
}

int fn_800CD174(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return (fn_800CC6DC(self) == 0xC && clip > 0xA8 && clip <= 0xAB) || (clip > 0xB5 && clip <= 0xB9);
}

int fn_800CD21C(register Controller *self)
{
    return fn_800CC6DC(self) == 0xC || fn_800CC6DC(self) == 0xD;
}

int fn_800CD288(register Controller *self)
{
    return self->flags & 0x20000000;
}

int fn_800CD2B8(register Controller *self)
{
    return self->flags & 0x10000000;
}

int fn_800CD2E8(register Controller *self)
{
    int clip = fn_8009B04C(*Entity_GetActor(self));
    return fn_800CC6DC(self) == 0xC && clip == 0x50;
}

void fn_800CD364(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x1;
    } else {
        self->flags &= ~0x1;
    }
}

void fn_800CD3AC(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x2;
    } else {
        self->flags &= ~0x2;
    }
}

void fn_800CD3F4(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x10;
    } else {
        self->flags &= ~0x10;
    }
}

void fn_800CD43C(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x2000;
    } else {
        self->flags &= ~0x2000;
    }
}

void fn_800CD484(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x100;
    } else {
        self->flags &= ~0x100;
    }
}

void fn_800CD4CC(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x8000;
    } else {
        self->flags &= ~0x8000;
    }
}

void fn_800CD514(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x200;
    } else {
        self->flags &= ~0x200;
    }
}

void fn_800CD55C(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x400;
    } else {
        self->flags &= ~0x400;
    }
}

void fn_800CD5A4(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x200000;
    } else {
        self->flags &= ~0x200000;
    }
}

void fn_800CD5EC(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x80000;
    } else {
        self->flags &= ~0x80000;
    }
}

void fn_800CD634(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x20000000;
    } else {
        self->flags &= ~0x20000000;
    }
}

void fn_800CD67C(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x10000000;
    } else {
        self->flags &= ~0x10000000;
    }
}

void fn_800CD6C4(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x100000;
    } else {
        self->flags &= ~0x100000;
    }
}

void fn_800CD70C(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x4;
    } else {
        self->flags &= ~0x4;
    }
}

void fn_800CD754(register Controller *self, register int a)
{
    self->f18C = a;
}

void fn_800CD77C(register Controller *self)
{
    self->flags |= 0x4000;
}

void fn_800CD7A8(register Controller *self)
{
    self->flags &= ~0x4000;
}

int fn_800CD7D4(register Controller *self)
{
    return self->flags & 0x10000;
}

int fn_800CD804(register Controller *self)
{
    return self->flags & 0x40000;
}

Controller *fn_800CD834(register Controller *self)
{
    return self;
}

int fn_800CD85C(register Controller *self)
{
    return self->kind == 1;
}

void fn_800CD894(register Controller *self, register int handle, register int b)
{
    self->fE8 = handle;
    self->fEC = b;
    self->f188 = 1;
}

void fn_800CD8CC(register Controller *self, register int handle, register int b, register int notify)
{
    if (self->fF0 == handle) {
        return;
    }
    self->fF0 = handle;
    self->fF4 = b;
    if (notify) {
        fn_800629B4(self);
    }
}

void *fn_800CD930(register Controller *self)
{
    return gameThing_FromHandle(self->fE8);
}

int fn_800CD974(register Controller *self)
{
    return self->fE8 != 0;
}

void *fn_800CD9B0(register Controller *self)
{
    return gameThing_FromHandle(self->fF0);
}

int fn_800CD9F4(register Controller *self)
{
    return self->fF0;
}

int fn_800CDA20(register Controller *self)
{
    if (self->fF0 && !gameThing_FromHandle(self->fF0)) {
        self->fF0 = 0;
    }
    return self->fF0 != 0;
}

Input *fn_800CDA94(register Controller *self)
{
    return self->input;
}

void fn_800CDAC0(register Controller *self, register int a, register int b, register int c, register int d)
{
}

void fn_800CDAF0(register Controller *self)
{
}

void fn_800CDB10(register Controller *self)
{
}

void fn_800CDB30(register Controller *self)
{
}

void fn_800CDB50(register Controller *self)
{
}

void fn_800CDB70(register Controller *self)
{
}

void fn_800CDB90(register Controller *self, register int a, register int b, register int c)
{
}

void fn_800CDBBC(register Controller *self, register int a, register int b)
{
}

int fn_800CDBE4(register Controller *self)
{
    return self->f194;
}

void fn_800CDC10(register Controller *self)
{
}

int fn_800CDC30(register Controller *self)
{
    return self->state != 0xD;
}

float fn_800CDC70(register Controller *self)
{
    return 1.0f;
}

int fn_800CDC9C(register Controller *self)
{
    return 0;
}

void fn_800CDCC4(register Controller *self, register int a)
{
}

void fn_800CDCE8(register Controller *self)
{
}

int fn_800CDD08(register Controller *self)
{
    return 0;
}

int fn_800CDD30(register Controller *self)
{
    return 1;
}

int fn_800CDD58(register Controller *self)
{
    return self->fB0;
}

void fn_800CDD84(register Controller *self, register int a, register int ms)
{
    self->fB0 = a;
    self->fB4 = Clock_GetGameMs(lbl_80593BE8) + ms;
}

void fn_800CDDD8(register int id, register StateFn enter, register StateFn update, register StateFn run, register const char *name, register StateFn exit, register EventFn events, register StateFn contact)
{
    lbl_8066A160[id].run = run;
    lbl_8066A160[id].update = update;
    lbl_8066A160[id].enter = enter;
    lbl_8066A160[id].events = events;
    lbl_8066A160[id].exit = exit;
    lbl_8066A160[id].contact = contact;
    strncpy(lbl_8066A160[id].name, name, 0x20);
    lbl_8066A160[id].name[0x1F] = 0;
}

void fn_800CDF4C(register int id, register int a)
{
    lbl_8066A160[id].f50 = a;
}

void fn_800CDF84(register ActorController *self, register void *ch, register int type, register int value, register int extra)
{
    if (lbl_8066A160[self->state].events) {
        if ((self->*lbl_8066A160[self->state].events)(ch, type, value, extra)) {
            return;
        }
    }
    fn_800BD86C(self, ch, type, value, extra);
}

void *fn_800CE0FC(register ActorController *self)
{
    if (self->f424) {
        return gameThing_FromHandle(self->f424);
    } else {
        return 0;
    }
}

void fn_800CE158(register ActorController *self, register void *e)
{
    if (e) {
        self->f424 = gameThing_GetHandle(e);
    } else {
        self->f424 = 0;
    }
}

int fn_800CE1B0(register ActorController *self)
{
    return self->f420;
}

void fn_800CE1DC(register ActorController *self, register int a)
{
    self->f568 = a;
}

int fn_800CE204(register ActorController *self)
{
    return self->f480;
}

void *fn_800CE230(register ActorController *self)
{
    return self->f920;
}

int fn_800CE25C(register ActorController *self, register int i)
{
    return self->f3B4[i];
}

int fn_800CE298(register ActorController *self)
{
    return fn_800CE25C(self, 4);
}

int fn_800CE2E0(register ActorController *self)
{
    return self->f194;
}

void fn_800CE30C(register ActorController *self)
{
    self->f560 = 0;
}

int fn_800CE334(register ActorController *self)
{
    return self->f560;
}

int fn_800CE360(register ActorController *self)
{
    return self->f564;
}

void fn_800CE38C(register ActorController *self)
{
    fn_80061DF4(self);
}

int fn_800CE3C4(register ActorController *self)
{
    return self->f3FC;
}

// 0x8048CD64-0x8048CD74
__asm__(".section .rodata\n\t.fill 4, 4, 0x6F727068\n\t.text");

void fn_800CE3F0(register ActorController *self)
{
    self->f3D8 = 0.0f;
    self->f3DC = 0.0f;
}

void fn_800CE428(register ActorController *self)
{
    fn_800BB2D0();
}

int fn_800CE45C(register ActorController *self)
{
    return self->state == 0xB || self->state == 0x18 || self->state == 0x11 || self->state == 0x12;
}

int fn_800CE4D0(register ActorController *self)
{
    return self->state == 0x1E || self->state == 0x7 || self->state == 0x5 || self->state == 0x11 || self->state == 0x17;
}

int fn_800CE554(register ActorController *self)
{
    return self->f3EF;
}

float fn_800CE584(register ActorController *self)
{
    return self->f3F8;
}

void *fn_800CE5B0(register ActorController *self)
{
    return fn_80085AF0(self->actor);
}

void *fn_800CE5F4(register ActorController *self)
{
    return fn_80085B1C(self->actor);
}

inline void sn_label_decl() { clear:; }

void fn_800CE638(void)
{
    fn_800CBFE8(1, 65535);
}
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800CE638;
