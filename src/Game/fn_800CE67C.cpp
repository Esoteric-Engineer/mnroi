// More controller states: ledge, walls, flight, swing, zipline, wire pickup, hover (docs/controller.md row 9).

inline int sn_return_decl(int a) { return a; }

// .rodata 0x8048CD78-0x8048CF94, which nothing references
__asm__(".section .rodata\n\t.balign 4\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F99999A, 0x3F4CCCCD, 0x40000000, 0x3F000000\n"
        "\t.4byte 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000, 0x3FA00000\n"
        "\t.4byte 0x3F400000, 0x000007D0, 0x3C8EFA35, 0x00000000\n"
        "\t.4byte 0x3F800000, 0x3F800000, 0x00000000, 0x00000000\n"
        "\t.4byte 0x3F000000, 0x3FC00000, 0x00000000, 0x3F000000\n"
        "\t.4byte 0x40400000, 0x00000000\n"
        "\t.asciz \"invalid\"\n\t.balign 4\n"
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
        "\t.size unused_rodata,0x21C\n\t.text");

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

class Placement
{
public:
    char d[0x40];
    Placement();
};

class Surface
{
public:
    virtual void s0();
    virtual void s1();
    virtual int Kind(); // vtable +0x18
};

class Actor60
{
public:
    char pad[0x60];
    float x; // +0x60
    void clearX();
};

struct Clip;

struct Channel {
    int f0;
    float time; // +0x4
    char pad8[0x14];
    Clip *clip; // +0x1C
};

class Actor1F0
{
public:
    void clear();
};

struct Ent {
    int f0;
};

class ActorBase : public Ent
{
public:
    char pad4[0x194];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(Vector *out, int a); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0();
    virtual void vA8();
    virtual int vB0();
    virtual void vB8(); virtual void vC0(); virtual void vC8(); virtual void vD0(); virtual void vD8();
    virtual void vE0(); virtual void vE8(); virtual void vF0(); virtual void vF8(); virtual void v100();
    virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128();
    virtual void v130(); virtual void v138(); virtual void v140(); virtual void v148(); virtual void v150();
    virtual void v158(); virtual void v160(); virtual void v168(); virtual void v170(); virtual void v178();
    virtual void v180(); virtual void v188(); virtual void v190(); virtual void v198(); virtual void v1A0();
    virtual void v1A8(); virtual void v1B0(); virtual void v1B8(); virtual void v1C0(); virtual void v1C8();
};

class Actor : public ActorBase
{
public:
    virtual int v1D0(float t);
    virtual int v1D8(float a, Vector *v, float b);
};

struct Handle {
    char d[0xC8];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(float a, float b);
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); virtual void s55();
    virtual void s56(); // +0x1C8
};

struct Factors {
    char pad[0xB0];
    char *fB0;
};

class Controller // 0x3B0 bytes
{
public:
    char pad0[0x10];
    unsigned int f10;
    char pad14[4];
    unsigned int f18;
    char pad1C[0x20];
    int f3C;
    char pad40[0x98];
    float fD8;
    float fDC;
    char padE0[4];
    Actor *actor; // +0xE4
    char padE8[0x3A0 - 0xE8];
    Handle *f3A0;
    char pad3A4[8];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(int state);
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
    virtual void vB0();
    virtual void *vB8();
};

class ActorController : public Controller // 0x960 bytes
{
public:
    char pad3B0[0x59];
    unsigned char b409;
    unsigned char b40A;
    unsigned char b40B;
    unsigned char b40C;
    int f410;
    float f414;
    char pad418[0x488 - 0x418];
    float f488;
    char pad48C[0x514 - 0x48C];
    float f514;
    char pad518[0x534 - 0x518];
    void *f534;
    char pad538[0x904 - 0x538];
    int f904;
    char pad908[8];
    Vector f910;
    Vector f920;
    Vector f930;
    float f940;
    float f944;
    float f948;
    float f94C;
    float f950;
};

extern "C" {
int fn_800CC2E0(Controller *self);
Actor *Entity_GetActor(Controller *self);
Vector *fn_800B1724(Ent &actor);
Vector *fn_800B1750(Ent &actor);
void fn_800B16D8(Ent &actor, Vector *out);
void *fn_800B24AC(Ent &actor);
void *fn_800B1CC8(Ent &actor);
Vector *fn_8042FB28(Vector *v);
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Negate(Vector *dst, Vector *src);
void Vector_AddScaledTo(Vector *v, Vector *dir, float t);
int fn_8004A758(Vector *a, Vector *b, float r, int mask, Placement *p, void *d, void *e, int f, int g);
Vector *fn_80437168(Placement *p);
float fn_80434E0C(Placement *p);
void fn_8005A9B8(Ent &actor, Vector *dir);
int fn_80048EBC(void *a, Vector *v, int b, int c, int d, float f, int e);
int fn_800C8CCC(ActorController *self, int motion, float f, int a, Vector *to);
void fn_800C7FF4(ActorController *self, Vector *to, float time);
void fn_800C85C8(ActorController *self, Ent *thing, Ent *owner);
int fn_800489BC(Placement *p);
Ent &fn_80048A74(Placement *p);
ActorBase *fn_80048B44(Placement *p);
int fn_800B0CFC(Ent *e);
ActorBase *fn_80048958(Placement *p);
int fn_8010CDCC(Ent &actor, int event, void *target, int a3, int a4, int a5, int a6);
Controller *fn_80085928(void *actor);
int fn_80097CE8(Ent &actor, int anim, int mode, float speed, int set, float blend, float f);
void fn_800BD2D0(ActorController *self, unsigned int ms);
void fn_80066604(Ent &actor);
void fn_8006645C(Ent &actor, int a);
void fn_800CD7A8(Controller *self);
int fn_800CC60C(Controller *self);
void *fn_800CE5F4(ActorController *self);
Vector *fn_80430F74(void *body);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
void Vector_Normalize(Vector *v);
float Vector_Dot(Vector *a, void *b);
void fn_80446C58(void *p, float v);
void fn_800CA7C4(ActorController *self);
int fn_80085F4C(void *actor);
int fn_80086410(void *actor);
void fn_800CA754(ActorController *self);
int fn_8008643C(void *actor);
void fn_800C7BEC(ActorController *self);
int fn_800CC76C(Controller *self);
void fn_800C8358(ActorController *self);
void fn_800BDF20(ActorController *self);
int fn_800CC8BC(Controller *self);
int fn_800CB7A0(ActorController *self);
void fn_80065AF8(Ent &actor, int a, int b);
void fn_8009AEC8(Ent &actor, int v);
int fn_8004B940(void *actor, Vector *dir, float *out, float a, float b, float c, float d);
Actor60 *fn_8009AF80(Ent &actor);
void fn_8019A988(void *anim);
int fn_800C388C(ActorController *self, Vector *dir, Vector *out, float f, Vector *outPos);
void fn_800CD77C(Controller *self);
int fn_8008603C(void *actor);
int fn_800CC440(Controller *self);
int fn_80067050(Ent &actor, Vector *vel);
float Vector_NormalizeLen(Vector *v);
Vector *fn_804471A8(Placement *p);
void fn_801BE9C8(Vector *out, Vector *a, Vector *b);
void Vector_AddTo(Vector *dst, Vector *src);
void Vector_Scale(Vector *out, Vector *v, float f);
void fn_80066DC4(Ent &actor, Vector *v, int a, int b, int c);
Vector *fn_800B17A8(Ent &actor);
void fn_800BEAC0(void *self, int v);
int fn_800C4D70(void *self, int a, float f, int b);
void fn_80061CFC(void *actor);
int fn_800CC0BC(void *self, int id);
void fn_800E2970(void *self, int v);
int fn_800E07A4(void *self, int v);
int fn_800CBF20(void *self);
int fn_800CC148(void *self, int id);
int fn_800D2CF8(ActorController *self);
int fn_800861EC(void *actor);
Actor *fn_800CD9B0(Controller *self);
void fn_800CD514(Controller *self, int on);
int fn_800CC6DC(void *e);
int fn_800A4130(void *p);
int fn_800A4438(void *e);
Factors *fn_8009AD80(Ent &actor);
int fn_8044667C(void *axis, void *owner, float v, float w, int mode);
Ent *fn_800CE204(ActorController *self);
int fn_800ACD20(Ent &actor, int id);
void OSReport(const char *msg, ...);
Handle *fn_80393D0C(Ent &actor, int id, int a, int b);
int gameThing_GetHandle(Ent &actor);
void *fn_80114950(int a, int id);
void *fn_8009AE00(Ent &actor);
Clip *fn_8008FCEC(void *set, int a, int b, float f);
int fn_804470BC(void *self, void *a, void *b, float v, float w, int mode);
int fn_80085300(void *actor, void *node, float a, float b, float *out);
int fn_800A4408(void *c);
Handle *fn_80393B28(Ent &actor, Handle *h);
void fn_80114D70(void *p, int v);
float fn_800D9308(float a, float b, float c);
void *gameThing_AsProp(void *c);
int fn_800A43A0(void *c);
int fn_8008606C(void *actor);
float fn_800B1884(Ent &actor, int id);
int fn_80084B68(void *actor, float f);
Surface *fn_804471D4(Placement *p);
void *fn_80434ED0(Surface *s);
int *fn_80434E7C(Placement *p);
int fn_8008A5B4(void *a, int b);
int gameThing_IsProp(Ent *e);
int fn_800A4280(Ent *e);
int fn_8008612C(void *actor);
int fn_80086314(void *actor);
int fn_80086374(void *actor);
float fn_800B2670(Ent &actor);
int fn_800CDA20(void *self);
void fn_800CC3A4(void *self);
int fn_800664C0(Ent &actor);
int fn_8009B04C(Ent &actor);
void fn_800BDFFC(void *self);
void fn_800C05BC(void *self);
void fn_800CC3F4(void *self, int v);
float fn_800CC1D4(void *self, int id, Vector *stick);
unsigned int fn_80048C14(Placement *p, int v);
char *fn_8043289C(char *g);
float Clock_GetGameDelta(void *g);
int fn_80084A60(void *actor, float f);
int fn_800CCA88(void *self);
void fn_800DA884(void *self, int motion);
void fn_8005AB90(Ent &actor, Vector *v);
int fn_800E339C(void *self);
void fn_800C64A0(void *self, float z);
void fn_800F0C70(void *self, int a, int b, int c, int d);
float fn_80199F24(Clip *clip, int tag);
void fn_8019DB24(Channel *ch, float time);
void fn_8019C408(void *anim);
float fn_804442BC(Clip *clip, float frame);
double fabs(double x);
extern float fabsf(float x);
void *fn_80085980(void *actor);
void *AI_GetMover(void *ai);
void *fn_8044734C(void *mover);
int fn_804445A4(void *spot);
void *fn_80444904(void *spot, int i);
void *fn_80444984(void *spot, int i);
Vector *fn_80444688(void *node);
float fn_80434040(Vector *v);
void fn_800CD364(Controller *self, int on);
void fn_800C9208(ActorController *self);
void fn_8006668C(Ent &actor, float v);
float fn_8042FBB8(void *clock);
void Math_SinCosDeg(float deg, float *s, float *c);
void Vector_AddScaled(void *out, void *a, void *b, float s);
void Vector_Cross(void *out, void *a, void *b);
int fn_800CC70C(Controller *self);
int fn_8019E2CC(void *anim);
void *fn_800CE5B0(ActorController *self);
int fn_8043B2C8(void *slot);
Clip *fn_804355C0(Channel *ch);
void fn_8019C514(void *anim, int a, int b);
void fn_8019BA58(void *anim, int force, int root, int noTargets);
void fn_80065CB0(Ent &actor, Vector *v);
int fn_800CC338(Controller *self);
void fn_800C7BEC(ActorController *self);
void fn_800C8098(ActorController *self);
void fn_800CD3F4(Controller *self, int on);
void fn_800E8884(void *self);
void fn_800BE638(void *self);
int fn_8009AFC8(Ent &a);
int gameThing_IsActorK(void *thing);
void fn_800F8B90(void *self);
int fn_800860FC(void *actor);
int fn_800D5FEC(void *self, int a);
Actor *fn_800E9AF8(void *self, float a, float b, float c, int d, Vector *dir);
void fn_8003EE24(int id, int other, int a, int b);
unsigned int Clock_GetGameMs(void *clock);
void fn_8003F488(int id, int a, unsigned int ms);
void fn_8005A828(Ent &actor, Vector *p);
void fn_800BD3A8(void *self, unsigned int ms);
void fn_800F1644(void *self);
Actor *fn_800E89B0(void *self, float a, float b, int c, int d, int e);
float Vector_Distance(Vector *a, Vector *b);
void fn_800DDCB4(void *self, int a, int b);
void fn_800E8768(void *self, int index);
void fn_800E880C(void *self, int index);
void fn_800B9D64(void *self, Vector *v, float f, int z);
void fn_8044655C(void *axis, float v, float w);
}

ActorBase *fn_80048A74P(Placement *p) __asm__("fn_80048A74");

extern int lbl_8066F05C;
extern char lbl_80552110[];
extern char lbl_80593BE8[];
extern char lbl_80593DE0[];

extern "C" int fn_800CE67C(register ActorController *self, float a, Vector *to)
{
    if (fn_800CC2E0(self))
        return 0;
    float drop = fn_800B1724(*Entity_GetActor(self))->z - a;
    float lift = drop + 2.515f;
    Vector pos;
    fn_800B16D8(*Entity_GetActor(self), &pos);
    fn_8042FB28(&pos)->z -= lift;
    Vector from;
    Vector_Copy(&from, &pos);
    fn_8042FB28(&from)->z += 2.315f;
    Placement p;
    int hit = fn_8004A758(&from, to, 1.5f, 0x48041, &p, fn_800B24AC(*Entity_GetActor(self)),
                          fn_800B1CC8(*Entity_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    if ((fn_80437168(&p)->z < 0.0f ? -fn_80437168(&p)->z : fn_80437168(&p)->z) > 0.2f)
        return 0;
    Vector dir;
    Vector_Negate(&dir, fn_80437168(&p));
    hit = fn_8004A758(&from, &dir, 1.5f, 0x48041, &p, fn_800B24AC(*Entity_GetActor(self)),
                      fn_800B1CC8(*Entity_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    fn_8005A9B8(*Entity_GetActor(self), &dir);
    float dist = fn_80434E0C(&p) - 0.76f;
    Vector_AddScaledTo(&pos, fn_800B1750(*Entity_GetActor(self)), dist);
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Entity_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    pos.z += 0.45f;
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Entity_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    if (!fn_800C8CCC(self, 0x11A, 0.2f, 0, &pos))
        return 0;
    fn_800C7FF4(self, &pos, 0.1f);
    fn_800C85C8(self, 0, 0);
    if (fn_800489BC(&p) || fn_80048B44(&p)) {
        Ent *thing;
        thing = (Ent *)fn_80048A74P(&p);
        if (!thing)
            thing = (Ent *)fn_80048B44(&p);
        if (thing && fn_800B0CFC(thing))
            fn_800C85C8(self, thing, (Ent *)fn_80048958(&p));
    }
    fn_8010CDCC(*Entity_GetActor(self), 0x35, 0, 0, 0, 0, 0);
    fn_80085928(Entity_GetActor(self))->v30(9);
    int ms = fn_80097CE8(*Entity_GetActor(self), 0x11B, 0, 30.0f, 0, 7.5f, -1.0f);
    if (ms > 0)
        fn_800BD2D0(self, ms);
    return 1;
}

extern "C" int fn_800CED68(register ActorController *self, int from)
{
    int ms = fn_80097CE8(*Entity_GetActor(self), 0x11C, 1, 30.0f, 0, 7.5f, -1.0f);
    fn_80066604(*Entity_GetActor(self));
    fn_8006645C(*Entity_GetActor(self), 1);
    fn_800CD7A8(self);
    if (ms > 0)
        fn_800BD2D0(self, ms);
    if (!fn_800CC60C(self) && fn_800CE5F4(self)) {
        Vector away;
        Vector_Sub(&away, fn_800B1724(*Entity_GetActor(self)), fn_80430F74(fn_800CE5F4(self)));
        Vector_Normalize(&away);
        if (Vector_Dot(&away, fn_800B1750(*Entity_GetActor(self))) < 0.0f)
            fn_80446C58(fn_800CE5F4(self), -60.0f);
        else
            fn_80446C58(fn_800CE5F4(self), -10.0f);
    }
    fn_800CA7C4(self);
    self->f10 = 0;
    if (fn_80085F4C(Entity_GetActor(self)))
        self->f10 |= 4;
    else
        fn_80086410(Entity_GetActor(self));
    return 1;
}

extern "C" int fn_800CEF80(register ActorController *self, int to)
{
    fn_80066604(*Entity_GetActor(self));
    fn_8006645C(*Entity_GetActor(self), 0);
    if (!fn_800CC60C(self) && fn_800CE5F4(self))
        fn_80446C58(fn_800CE5F4(self), 0.0f);
    fn_800CA754(self);
    if (!(self->f10 & 4))
        fn_8008643C(Entity_GetActor(self));
    return 1;
}

extern "C" void fn_800CF058(register ActorController *self)
{
    fn_800C7BEC(self);
    if (fn_800CC76C(self))
        fn_800C8358(self);
    if (fn_800CC2E0(self)) {
        fn_800BDF20(self);
        if (fn_800CC8BC(self) && fn_800CB7A0(self)) {
            fn_800CD7A8(self);
            fn_80065AF8(*Entity_GetActor(self), 1, 0);
        }
    } else {
        fn_8006645C(*Entity_GetActor(self), 0);
        fn_80066604(*Entity_GetActor(self));
        fn_8009AEC8(*Entity_GetActor(self), 0);
        self->v30(2);
        return;
    }
}

extern "C" int fn_800CF190(register ActorController *self, float height)
{
    float top;
    if (!fn_8004B940(Entity_GetActor(self), fn_800B1750(*Entity_GetActor(self)), &top, height + 0.1f, 1.5f,
                     height + 0.2f, 1.0f))
        return 0;
    return fn_800CE67C(self, top, fn_800B1750(*Entity_GetActor(self)));
}

extern "C" int fn_800CF27C(register ActorController *self, int from)
{
    fn_8009AEC8(*Entity_GetActor(self), 0);
    int ms = fn_80097CE8(*Entity_GetActor(self), 0x11A, 1, 30.0f, 0, 7.5f, -1.0f);
    if (ms < 0)
        return 0;
    fn_800BD2D0(self, ms);
    fn_8006645C(*Entity_GetActor(self), 1);
    fn_80066604(*Entity_GetActor(self));
    fn_80065AF8(*Entity_GetActor(self), 1, 0);
    return 1;
}

extern "C" int fn_800CF378(register ActorController *self, int to)
{
    fn_8006645C(*Entity_GetActor(self), 0);
    return 1;
}

extern "C" void fn_800CF3CC(register ActorController *self)
{
    fn_800C7BEC(self);
    fn_800BDF20(self);
    if (fn_800CC2E0(self))
        return;
    fn_8006645C(*Entity_GetActor(self), 0);
    fn_80066604(*Entity_GetActor(self));
    fn_8019A988(fn_8009AF80(*Entity_GetActor(self)));
    if (fn_800C388C(self, 0, 0, 0.7f, 0))
        self->v30(2);
    else
        self->v30(5);
}

extern "C" int fn_800CF4FC(register ActorController *self, int a, int type, int c, int d)
{
    switch (type) {
    case 0x10:
        fn_800CD77C(self);
        break;
    case 0x12:
        fn_800CD77C(self);
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800CF584(register ActorController *self, Vector *normal)
{
    Vector pos;
    Vector_Copy(&pos, fn_800B1724(*Entity_GetActor(self)));
    if (!fn_8008603C(Entity_GetActor(self)))
        return 0;
    if (fn_800CC440(self))
        return 0;
    pos.z += 1.0f;
    if (Entity_GetActor(self)->v1D0(0.0f))
        return 0;
    Vector dir;
    fn_80067050(*self->actor, &dir);
    dir.z = 0.0f;
    float speed = Vector_NormalizeLen(&dir);
    float dist = 0.0f;
    float range = 1.5f;
    Placement p;
    if (fn_8004A758(&pos, &dir, range, 1, &p, 0, 0, 0, 10)) {
        dist = fn_80434E0C(&p);
        Vector_Copy(&self->f930, fn_804471A8(&p));
    } else {
        return 0;
    }
    if (dist > 0.1f && dist <= 2.0f) {
        if (normal)
            Vector_Copy(normal, fn_80437168(&p));
        return 1;
    }
    return 0;
}

extern "C" int fn_800CF7E8(register ActorController *self, Vector *normal, int mode)
{
    fn_8009AEC8(*Entity_GetActor(self), 0);
    self->f904 = mode;
    Vector out, side, push;
    Vector_Copy(&out, normal);
    out.z = 0.0f;
    Vector_Normalize(&out);
    fn_801BE9C8(&side, &out, fn_800B1750(*Entity_GetActor(self)));
    float dot = Vector_Dot(&side, &out);
    int anim = 0x10F;
    switch (mode) {
    case 0:
        anim = 0x10F;
        break;
    case 1:
    case 2:
        anim = 0x111;
        Vector_Copy(&side, &out);
        Vector_AddTo(&side, fn_800B1750(*Entity_GetActor(self)));
        Vector_Normalize(&side);
        fn_8005A9B8(*Entity_GetActor(self), &side);
        Vector_Scale(&push, &side, 2.0f);
        fn_80066DC4(*Entity_GetActor(self), &push, 1, 0, 0);
        break;
    case 3: {
        float d = Vector_Dot(fn_800B17A8(*Entity_GetActor(self)), &side);
        if (d > 0.0f) {
            self->f904 = 5;
            anim = 0x111;
        } else {
            self->f904 = 4;
            anim = 0x111;
        }
        fn_8005A9B8(*Entity_GetActor(self), &side);
        Vector_Scale(&push, &side, 2.0f);
        fn_80066DC4(*Entity_GetActor(self), &push, 1, 0, 0);
        break;
    }
    default:
        break;
    }
    self->fD8 = fn_800B1724(*Entity_GetActor(self))->z;
    fn_8010CDCC(*Entity_GetActor(self), 0x2C, 0, 0, 0, 0, 0);
    self->v30(0x1B);
    fn_80097CE8(*Entity_GetActor(self), 0xB, 1, 30.0f, 0, 7.5f, -1.0f);
    int ms = fn_80097CE8(*Entity_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f);
    if (ms > 100)
        ms -= 100;
    fn_800BD2D0(self, ms);
    Vector_Copy(&self->f910, &side);
    return 0;
}

extern "C" int fn_800CFBDC(register ActorController *self, int from)
{
    fn_8009AEC8(*Entity_GetActor(self), 0);
    fn_80065AF8(*Entity_GetActor(self), 0, 0);
    return 1;
}

extern "C" int fn_800CFC54(register ActorController *self, int to)
{
    switch (self->f904) {
    case 0:
        fn_8005A9B8(*Entity_GetActor(self), &self->f910);
        break;
    case 1:
    case 2:
        break;
    case 3:
        break;
    case 4:
    case 5:
        break;
    default:
        break;
    }
    Vector vel;
    fn_80067050(*Entity_GetActor(self), &vel);
    fn_80065AF8(*Entity_GetActor(self), 1, 0);
    return 1;
}

extern "C" void fn_800CFD2C(register ActorController *self)
{
    if (fn_800CC76C(self) != 0) {
        fn_800C8358(self);
    }
    fn_800BEAC0(self, 0);
    fn_800BDF20(self);
    if (fn_800C4D70(self, 0, 0.0f, 0) != 0) {
        if (self->f904 == 0) {
            fn_8009AF80(*Entity_GetActor(self))->clearX();
        }
        return;
    }
    if (fn_800CC8BC(self) != 0) {
        fn_80061CFC(Entity_GetActor(self));
        if (fn_800CC0BC(self, 5) != 0) {
            Vector v;
            if (fn_800CF584(self, &v) != 0) {
                fn_800CF7E8(self, &v, 3);
                return;
            }
        }
        if (fn_800CC0BC(self, 2) != 0) {
            fn_800E2970(self, 1);
            return;
        }
        if (fn_800CC0BC(self, 0x12) != 0 && fn_800E07A4(self, 0) != 0) {
            return;
        }
        if (fn_800CBF20(self) != 0 && fn_800CC148(self, 9) != 0 && fn_800D2CF8(self) != 0) {
            self->v30(0x17);
            return;
        }
        if (fn_8008606C(Entity_GetActor(self)) != 0 && fn_800CC148(self, 9) != 0) {
            if (fn_80084B68(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x1E)) != 0) {
                self->v30(0x1E);
                return;
            }
        }
    }
    if (fn_800CC2E0(self) != 0) {
        return;
    }
    self->v30(5);
}

extern "C" int fn_800D0020(register ActorController *self, int ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
    case 0x1E:
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800D0084(register ActorController *self, Placement *p)
{
    if (fn_804471D4(p)->Kind() == 0x18) {
        if (fn_8008A5B4(fn_80434ED0(fn_804471D4(p)), *fn_80434E7C(p)))
            return 0;
    } else {
        Ent &e = fn_80048A74(p);
        if (&e && gameThing_IsProp(&e) && fn_800A4280(&e))
            return 0;
    }
    return 1;
}

extern "C" int fn_800D01A4(register ActorController *self)
{
    if (fn_800CC440(self))
        return 0;
    if (!fn_8008603C(Entity_GetActor(self)))
        return 0;
    if (fn_8008612C(Entity_GetActor(self)) && !fn_800CC148(self, 7) && !fn_800CC148(self, 0x18))
        return 0;
    if (fn_80086314(Entity_GetActor(self))) {
        if (!fn_800CC148(self, 7) && !fn_800CC148(self, 0x18))
            return 0;
    } else if (!fn_8008612C(Entity_GetActor(self)) && !fn_800CC148(self, 8) && !fn_800CC148(self, 0x18)) {
        return 0;
    }
    float f8 = 2.0f * fn_800B2670(*Entity_GetActor(self));
    Placement p;
    Vector v50;
    Vector_Copy(&v50, fn_800B1724(*Entity_GetActor(self)));
    v50.z += 0.25f;
    Vector v60;
    Vector_Copy(&v60, fn_800B1750(*Entity_GetActor(self)));
    if (!fn_8004A758(&v50, &v60, f8, 1, &p, 0, 0, 0, 10))
        return 0;
    if (!fn_800D0084(self, &p))
        return 0;
    return 1;
}

extern "C" int fn_800D0454(register ActorController *self, int unused)
{
    if (fn_800CDA20(self))
        return 0;
    fn_80066604(*Entity_GetActor(self));
    fn_8009AEC8(*Entity_GetActor(self), 0);
    fn_80097CE8(*Entity_GetActor(self), 0x122, 1, 30.0f, 0, 7.5f, -1.0f);
    fn_80065AF8(*Entity_GetActor(self), 0, 0);
    fn_800CC3A4(self);
    fn_800CD7A8(self);
    return 1;
}

extern "C" int fn_800D0544(register ActorController *self, int unused)
{
    fn_80065AF8(*Entity_GetActor(self), 1, 0);
    fn_8006645C(*Entity_GetActor(self), 0);
    return 1;
}

extern "C" void fn_800D05BC(register ActorController *self)
{
    Vector v8;
    Vector v18;
    Vector v28;
    float f38;
    int f3C = 0;
    int f40 = 0;
    fn_800BEAC0(self, 0);
    if (fn_8009B04C(*Entity_GetActor(self)) == 0x64) {
        if (fn_800C4D70(self, 0, 0.0f, 0))
            return;
        fn_800BDFFC(self);
        return;
    }
    self->f10 &= ~0x1000;
    if (fn_8008612C(Entity_GetActor(self)) || fn_80086314(Entity_GetActor(self))) {
        if (!fn_800CC148(self, 7) && !fn_800CC148(self, 0x18)) {
            fn_800C05BC(self);
            self->v30(5);
            fn_800CC3F4(self, 0xFA);
            return;
        }
    } else if (!fn_800CC148(self, 8) && !fn_800CC148(self, 0x18)) {
        self->v30(5);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    fn_800C7BEC(self);
    f38 = fn_800CC1D4(self, 7, &v18);
    float f44 = 2.0f * fn_800B2670(*Entity_GetActor(self));
    Placement p;
    Vector v88;
    Vector_Copy(&v88, fn_800B1750(*Entity_GetActor(self)));
    if (!fn_8004A758(fn_800B1724(*Entity_GetActor(self)), &v88, f44, 1, &p, 0, 0, 0, 10)) {
        self->v30(5);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    lbl_8066F05C = fn_80048C14(&p, 0);
    if (!fn_800D0084(self, &p)) {
        self->v30(5);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    Vector v98;
    Vector_Copy(&v98, fn_800B1724(*Entity_GetActor(self)));
    v98.z += 2.1f;
    if (!fn_8004A758(&v98, &v88, f44, 1, &p, 0, 0, 0, 10)) {
        if (fn_800C8CCC(self, 0x11A, 0.2f, 1, 0)) {
            self->v30(10);
        } else {
            Vector vA8;
            Vector_Negate(&vA8, &v88);
            fn_800CF7E8(self, &vA8, 3);
            fn_800CC3F4(self, 0xFA);
        }
        return;
    }
    Vector vA8;
    Vector_Copy(&vA8, fn_80437168(&p));
    float fB8 = v18.z;
    float fBC = v18.x;
    if (Vector_Dot(fn_800B1750(*Entity_GetActor(self)), fn_8043289C(lbl_80552110) + 0x370) < -0.2f)
        fBC = -fBC;
    if (!fn_80084A60(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x1E) * 0.5f * Clock_GetGameDelta(lbl_80593BE8))) {
        fn_800CF7E8(self, &vA8, 3);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    if (fn_800CC0BC(self, 5) && !fn_800CC148(self, 0x18)) {
        fn_800CF7E8(self, &vA8, 3);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        if (fn_80086374(Entity_GetActor(self)) && fn_800CCA88(self)) {
            if (fn_800CC2E0(self))
                return;
            fn_800DA884(self, 0x64);
            if (!fn_80084B68(Entity_GetActor(self), self->f414)) {
                fn_8005AB90(*Entity_GetActor(self), fn_800B1750(*Entity_GetActor(self)));
                fn_800E339C(self);
                return;
            }
            self->b40A = 0;
            self->b409 = 0;
            self->b40B = 1;
            self->b40C = 0x15;
            self->f410 = 0xCA;
            f3C = fn_80097CE8(*Entity_GetActor(self), 0x64, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_8006645C(*Entity_GetActor(self), 0);
            if (f3C > 0) {
                fn_800BD2D0(self, f3C);
                return;
            }
        }
        fn_8005AB90(*Entity_GetActor(self), fn_800B1750(*Entity_GetActor(self)));
        fn_800E339C(self);
        return;
    }
    if (!fn_800CC2E0(self) || fn_800CC8BC(self)) {
        if (fabsf(fB8) > fabs(fBC)) {
            if (fB8 < -0.1f)
                f40 = 0x11E;
            else if (fB8 > 0.1f)
                f40 = 0x11F;
        } else {
            if (fBC > 0.1f)
                f40 = 0x120;
            else if (fBC < -0.1f)
                f40 = 0x121;
        }
        if (f40)
            f3C = fn_80097CE8(*Entity_GetActor(self), f40, 0, 30.0f, 0, 7.5f, -1.0f);
        if (f3C > 0) {
            fn_800CD7A8(self);
            fn_800BD2D0(self, f3C);
            if (fn_800664C0(*Entity_GetActor(self)))
                fn_8006645C(*Entity_GetActor(self), 0);
        }
    }
    Vector vC0;
    Vector_Negate(&vC0, &vA8);
    fn_8042FB28(&vC0)->z = 0.0f;
    float fD0 = Vector_NormalizeLen(&vC0);
    if (fD0 > 0.1f)
        fn_8005A9B8(*Entity_GetActor(self), &vC0);
    if (fn_800CC2E0(self)) {
        fn_800BDF20(self);
        if (fn_8009B04C(*Entity_GetActor(self)) == 0x11E) {
            Vector vD8;
            if (Entity_GetActor(self)->v1D8(0.7f, &vD8, 0.2f) && !fn_800CC148(self, 0x18)) {
                fn_800C64A0(self, 0.0f);
                return;
            }
        }
    } else {
        if (!fn_800664C0(*Entity_GetActor(self)))
            fn_8006645C(*Entity_GetActor(self), 1);
        fn_80066604(*Entity_GetActor(self));
    }
}

extern "C" int fn_800D10D0(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
        self->f10 |= 1;
        fn_800CC3A4(self);
        break;
    case 0x4F:
        self->b40B = value;
        if (extra)
            self->b40C = extra;
        else
            self->b40C = 0x15;
        break;
    case 0x50:
        self->b40A = (unsigned int)(value - 1) < 3 ? (unsigned int)(value - 1) : 3;
        break;
    case 0x4E:
        self->b409 = (unsigned int)(value - 1) < 3 ? (unsigned int)(value - 1) : 3;
        break;
    case 0x12:
        fn_800CD77C(self);
        break;
    case 0x4:
        fn_800F0C70(self, 0, 1, 1, 0);
        break;
    case 0x10: {
        Vector stick;
        float mag = fn_800CC1D4(self, 7, &stick);
        float up = stick.z;
        float side = stick.x;
        int go = 0;
        if (Vector_Dot(fn_800B1750(*Entity_GetActor(self)), fn_8043289C(lbl_80552110) + 0x370) < -0.2f)
            side = -side;
        switch (fn_8009B04C(*Entity_GetActor(self))) {
        case 0x120:
            if (fabsf(side) > fabs(up) && side > 0.1f)
                go = 1;
            break;
        case 0x121:
            if (fabsf(side) > fabs(up) && side < -0.1f)
                go = 1;
            break;
        case 0x11F:
            if (fabsf(up) > fabs(side) && up > 0.1f)
                go = 1;
            break;
        case 0x11E:
            if (fabsf(up) > fabs(side) && up < -0.1f)
                go = 1;
            break;
        }
        if (go) {
            fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
            fn_8019C408(fn_8009AF80(*Entity_GetActor(self)));
            fn_800BD2D0(self, (unsigned int)(fn_804442BC(ch->clip, 30.0f) * 1000.0f));
            self->f10 |= 1;
        }
        break;
    }
    case 0x1E:
        self->f10 |= 1;
        break;
    }
    return 1;
}

extern "C" int fn_800D14F0(register ActorController *self)
{
    Placement p;
    Vector pos, vel, dir;
    if (fn_800CC440(self))
        return 0;
    if (fn_800CDA20(self))
        return 0;
    if (!fn_80084B68(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x1E)))
        return 0;
    fn_80067050(*Entity_GetActor(self), &vel);
    Vector_Copy(&dir, fn_800B1750(*Entity_GetActor(self)));
    fn_800B16D8(*Entity_GetActor(self), &pos);
    pos.z += 1.0f;
    Vector_AddScaledTo(&pos, fn_800B1750(*Entity_GetActor(self)), 0.1f);
    float range = 1.5f;
    if (!fn_8004A758(&pos, &dir, range, 1, &p, 0, 0, 0, 10))
        return 0;
    if (!fn_800D0084(self, &p))
        return 0;
    float facing = Vector_Dot(fn_80437168(&p), &dir);
    float up = Vector_Dot(fn_80437168(&p), lbl_80593DE0);
    if (up > 0.8f)
        return 0;
    Vector_Copy(&self->f920, fn_80437168(&p));
    Vector_Copy(&self->f930, fn_804471A8(&p));
    if (fn_800CC60C(self)) {
        void *spot = fn_8044734C(AI_GetMover(fn_80085980(Entity_GetActor(self))));
        if (spot && fn_804445A4(spot)) {
            Vector d;
            Vector_Sub(&d, fn_80444688(fn_80444904(spot, 0)), fn_80444688(fn_80444984(spot, 0)));
            d.z = 0.0f;
            float len = fn_80434040(&d);
            float h = fn_80444688(fn_80444904(spot, 0))->z - fn_80444688(fn_80444984(spot, 0))->z < 0.0f
                          ? -(fn_80444688(fn_80444904(spot, 0))->z - fn_80444688(fn_80444984(spot, 0))->z)
                          : fn_80444688(fn_80444904(spot, 0))->z - fn_80444688(fn_80444984(spot, 0))->z;
            if (len < h)
                return 2;
            else
                return 1;
        }
    }
    if (facing < -0.9f)
        return 2;
    return 1;
}

extern "C" int fn_800D199C(register ActorController *self, int unused)
{
    fn_800CD364(self, 0);
    fn_800C9208(self);
    fn_80065AF8(*Entity_GetActor(self), 0, 0);
    fn_8006668C(*Entity_GetActor(self), 0.0f);
    fn_8009AEC8(*Entity_GetActor(self), 0);
    Vector vel;
    fn_80067050(*Entity_GetActor(self), &vel);
    fn_8042FB28(&vel)->z = 0.0f;
    self->f948 = fn_80434040(&vel);
    if (self->f948 < 10.0f)
        self->f948 = 10.0f;
    self->f940 = fn_800B1724(*Entity_GetActor(self))->z;
    self->f944 = fn_8042FBB8(lbl_80593BE8);
    float angle = 60.0f;
    float s, c;
    Math_SinCosDeg(angle, &s, &c);
    self->f94C = self->f948 * s;
    if (Vector_Dot(fn_800B17A8(*Entity_GetActor(self)), &self->f920) < 0.0f) {
        self->f10 = 0;
        fn_80097CE8(*Entity_GetActor(self), 0x10D, 1, 30.0f, 0, 7.5f, -1.0f);
    } else {
        self->f10 = 1;
        fn_80097CE8(*Entity_GetActor(self), 0x10C, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    return 1;
}

extern "C" void fn_800D1BEC(register ActorController *self)
{
    fn_800C7BEC(self);
    if (fn_800CC0BC(self, 2)) {
        Vector dir;
        Vector_AddScaled(&dir, fn_800B1750(*Entity_GetActor(self)), &self->f920, 1.0f);
        Vector_Normalize(&dir);
        fn_8005A9B8(*Entity_GetActor(self), &dir);
        if (fn_800E339C(self))
            return;
    }
    fn_800BDF20(self);
    Vector vel;
    fn_80067050(*Entity_GetActor(self), &vel);
    if (vel.z < 0.0f && fn_800C388C(self, 0, 0, 0.7f, 0)) {
        fn_800C64A0(self, vel.z);
        return;
    }
    if (fn_800CC70C(self)) {
        if (fn_8019E2CC(fn_8009AF80(*Entity_GetActor(self))))
            self->v30(5);
        return;
    }
    if (!fn_800CC148(self, 8) && (!fn_800CE5B0(self) || fn_8043B2C8(fn_800CE5B0(self)))) {
        Channel *ch = (Channel *)fn_8009AF80(*Entity_GetActor(self));
        Clip *clip = fn_804355C0(ch);
        float t = fn_80199F24(clip, 0x54);
        fn_8019C514(fn_8009AF80(*Entity_GetActor(self)), 1, 0);
        if (t >= ch->time) {
            fn_8019DB24(ch, t);
            fn_8019BA58(fn_8009AF80(*Entity_GetActor(self)), 1, 1, 0);
            ((Actor1F0 *)fn_8009AF80(*Entity_GetActor(self)))->clear();
            fn_800CD364(self, 1);
            return;
        }
    }
    if (!fn_80084A60(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x1E) * Clock_GetGameDelta(lbl_80593BE8))) {
        self->v30(5);
        return;
    }
    Vector normal;
    Placement p;
    Vector v78, v88, fwd;
    Vector_Copy(&fwd, fn_800B1750(*Entity_GetActor(self)));
    Vector_Negate(&normal, &self->f920);
    float range = fn_800B2670(*Entity_GetActor(self)) + 1.0f;
    Vector top, end;
    Vector_AddScaled(&top, fn_800B1724(*Entity_GetActor(self)), lbl_80593DE0, 0.2f);
    Vector_AddScaled(&end, &top, &normal, range);
    Vector pos;
    fn_800B16D8(*Entity_GetActor(self), &pos);
    pos.z += 1.0f;
    if (!fn_8004A758(&pos, &normal, range, 1, &p, 0, 0, 0, 10)) {
        self->v30(5);
        return;
    }
    lbl_8066F05C = fn_80048C14(&p, 0);
    if (!fn_800D0084(self, &p)) {
        self->v30(5);
        return;
    }
    if (fn_800CC0BC(self, 5)) {
        Vector away;
        Vector_Negate(&away, &normal);
        int mode = 1;
        float dot = Vector_Dot(fn_800B17A8(*Entity_GetActor(self)), &away);
        if (dot > 0.0)
            mode = 1;
        else
            mode = 2;
        fn_800CF7E8(self, &away, mode);
        return;
    }
    Vector_Copy(&self->f920, fn_80437168(&p));
    self->f920.z = 0.0f;
    Vector_Normalize(&self->f920);
    Vector_Copy(&self->f930, fn_804471A8(&p));
    Vector side;
    if (self->f10)
        Vector_Cross(&side, lbl_80593DE0, &self->f920);
    else
        Vector_Cross(&side, &self->f920, lbl_80593DE0);
    float gap = fn_80434E0C(&p) - (fn_800B2670(*Entity_GetActor(self)) + 0.1f);
    fn_8042FB28(&side)->z = 0.0f;
    Vector_Normalize(&side);
    fn_8005A9B8(*Entity_GetActor(self), &side);
    if (gap > 0.0f)
        Vector_AddScaledTo(&vel, &self->f920, -gap * 10.0f);
    fn_80065CB0(*Entity_GetActor(self), &vel);
}

extern "C" int fn_800D23E0(register ActorController *self, int unused)
{
    fn_80065AF8(*Entity_GetActor(self), 1, 0);
    fn_800CC3F4(self, 1000);
    return 1;
}

extern "C" int fn_800D244C(register ActorController *self, int unused)
{
    fn_80065AF8(*Entity_GetActor(self), 0, 0);
    fn_8006668C(*Entity_GetActor(self), 0.0f);
    Vector vel;
    fn_80067050(*Entity_GetActor(self), &vel);
    fn_8042FB28(&vel)->z = 0.0f;
    self->f948 = fn_80434040(&vel);
    if (self->f948 < 10.0f)
        self->f948 = 10.0f;
    self->f940 = fn_800B1724(*Entity_GetActor(self))->z;
    self->f944 = fn_8042FBB8(lbl_80593BE8);
    fn_8009AEC8(*Entity_GetActor(self), 0);
    fn_80097CE8(*Entity_GetActor(self), 0x10E, 1, 30.0f, 0, 7.5f, -1.0f);
    return 1;
}

extern "C" void fn_800D25CC(register ActorController *self)
{
    fn_800C7BEC(self);
    if (!fn_800CC148(self, 8)) {
        fn_800CC3F4(self, 1000);
        self->v30(5);
        return;
    }
    if (!fn_80084A60(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x1E) * Clock_GetGameDelta(lbl_80593BE8))) {
        fn_800CC3F4(self, 1000);
        self->v30(5);
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        Vector v;
        fn_8005AB90(*Entity_GetActor(self), fn_800B1750(*Entity_GetActor(self)));
        if (fn_800E339C(self)) {
            self->f3C = 400;
            return;
        }
    }
    Vector normal;
    Placement p;
    Vector v58, v68, fwd;
    float range = fn_800B2670(*Entity_GetActor(self)) + 1.0f;
    Vector_Copy(&fwd, fn_800B1750(*Entity_GetActor(self)));
    Vector_Negate(&normal, &self->f920);
    if (self->f948 < 8.0f && fn_800CC148(self, 7) && fn_8008603C(Entity_GetActor(self))) {
        fn_800BEAC0(self, 0);
        if (fn_800CCA88(self)) {
            self->v30(8);
            return;
        }
    } else if (self->f948 < 0.5f) {
        Vector away;
        Vector_Negate(&away, &normal);
        fn_800CF7E8(self, &away, 3);
        return;
    }
    if (fn_800CC0BC(self, 5)) {
        Vector away;
        Vector_Negate(&away, &normal);
        fn_800CF7E8(self, &away, 3);
        return;
    }
    Vector pos;
    fn_800B16D8(*Entity_GetActor(self), &pos);
    pos.z += 1.0f;
    if (!fn_8004A758(&pos, &normal, range, 1, &p, 0, 0, 0, 10)) {
        self->v30(5);
        return;
    }
    lbl_8066F05C = fn_80048C14(&p, 0);
    if (!fn_800D0084(self, &p)) {
        self->v30(5);
        return;
    }
    pos.z += 1.1f;
    if (!fn_8004A758(&pos, &normal, range, 1, &p, 0, 0, 0, 10)) {
        if (!fn_800CF190(self, pos.z - fn_800B1724(*Entity_GetActor(self))->z)) {
            Vector away;
            Vector_Negate(&away, &normal);
            fn_800CF7E8(self, &away, 3);
            fn_800CC3F4(self, 0xFA);
        }
        return;
    }
    Vector_Copy(&self->f920, fn_80437168(&p));
    self->f920.z = 0.0f;
    Vector_Normalize(&self->f920);
    Vector_Copy(&self->f930, fn_804471A8(&p));
    Vector up;
    Vector_Copy(&up, (Vector *)lbl_80593DE0);
    float gap = fn_80434E0C(&p) - (fn_800B2670(*Entity_GetActor(self)) + 0.1f);
    fn_8005A9B8(*Entity_GetActor(self), &normal);
    Vector v;
    Vector_Scale(&v, &up, self->f948);
    if (gap > 0.0f)
        Vector_AddScaledTo(&v, &self->f920, -gap * 10.0f);
    v.z = self->f948;
    self->f948 -= Clock_GetGameDelta(lbl_80593BE8) * 9.0f;
    fn_80065CB0(*Entity_GetActor(self), &v);
}

extern "C" int fn_800D2C98(register ActorController *self, int unused)
{
    fn_80065AF8(*Entity_GetActor(self), 1, 0);
    return 1;
}

extern "C" int fn_800D2CF8(register ActorController *self)
{
    if (fn_800861EC(Entity_GetActor(self)) != 0)
        return 1;
    register Actor *b;
    register Actor *a = Entity_GetActor(self);
    b = Entity_GetActor(self);
    if (fn_80084B68(a, fn_800B1884(*b, 0x29)) == 0)
        return 0;
    return 1;
}

extern "C" int fn_800D2DA8(register ActorController *self, int unused)
{
    int anim = 0x21;
    Ent *held = (Ent *)fn_800CD9B0(self);
    self->f18 &= ~0x1000000;
    fn_800CD514(self, 1);
    fn_80065AF8(*Entity_GetActor(self), 0, 0);
    fn_8009AEC8(*Entity_GetActor(self), 0);
    self->f10 = 0;
    if (fn_800CC6DC(self) == 2 || fn_800CC6DC(self) == 3 || fn_800CC6DC(self) == 4) {
        if (held && gameThing_IsProp(held)) {
            if (fn_800A4130(held))
                anim = 0xF8;
            else if (fn_800A4438(held))
                anim = 0xDF;
            else
                anim = 0xDC;
        }
        if (fn_80097CE8(*Entity_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f) > 0)
            self->f10 |= 1;
        else
            goto other;
    } else {
    other:
        if (held && gameThing_IsProp(held)) {
            if (fn_800A4130(held))
                fn_80097CE8(*Entity_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            else if (fn_800A4438(held))
                fn_80097CE8(*Entity_GetActor(self), 0xDE, 1, 30.0f, 0, 7.5f, -1.0f);
            else
                fn_80097CE8(*Entity_GetActor(self), 0xDB, 1, 30.0f, 0, 7.5f, -1.0f);
        } else {
            fn_80097CE8(*Entity_GetActor(self), 0x1E, 1, 30.0f, 0, 7.5f, -1.0f);
        }
    }
    self->f514 = fn_800B1884(*Entity_GetActor(self), 0xC9);
    fn_8006668C(*Entity_GetActor(self), 0.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Entity_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Vector vel;
    fn_80067050(*Entity_GetActor(self), &vel);
    self->fDC = vel.z;
    self->fDC = self->fDC >= -4.0f ? (self->fDC <= 8.0f ? self->fDC : 8.0f) : -4.0f;
    if (fn_800CE204(self))
        fn_800C85C8(self, 0, 0);
    fn_800C9208(self);
    OSReport("Activating flight effect %s\n", fn_800ACD20(*Entity_GetActor(self), 0x65), 0, 0, 0);
    self->f3A0 = fn_80393D0C(*Entity_GetActor(self), fn_800ACD20(*Entity_GetActor(self), 0x65), 0xFF, 0xFF);
    if (self->f3A0)
        self->f3A0->s56();
    self->f534 = fn_80114950(gameThing_GetHandle(*Entity_GetActor(self)), 0x34);
    fn_80393D0C(*Entity_GetActor(self), fn_800ACD20(*Entity_GetActor(self), 0x66), 0xFF, 0xFF);
    fn_804470BC((char *)fn_8009AF80(*Entity_GetActor(self)) + 0x104,
                fn_8008FCEC(fn_8009AE00(*Entity_GetActor(self)), 0x132, 0, -1.0f),
                fn_8008FCEC(fn_8009AE00(*Entity_GetActor(self)), 0x133, 0, -1.0f), 0.0f, 0.0f, 0);
    return 1;
}

extern "C" int fn_800D3398(register ActorController *self)
{
    Vector v8;
    float f18 = 0.5f;
    Vector v20;
    float f30 = 0.0f;
    int f34;
    float f38 = -fn_800B1884(*Entity_GetActor(self), 0x28);
    float f3C = fn_800B1884(*Entity_GetActor(self), 0x27);
    float f40 = fn_800B1884(*Entity_GetActor(self), 0x2A);
    int f44 = 0;
    float f48;
    int f4C = fn_800CC148(self, 0x10);
    int f50 = fn_80085300(Entity_GetActor(self), fn_800B1724(*Entity_GetActor(self)), 0.7f, f40 + 1.0f, &f48);
    if (f50)
        self->f950 = f48;
    else
        self->f950 = -1.0f;
    fn_80067050(*Entity_GetActor(self), &v20);
    self->fDC = v20.z;
    if (f4C) {
        fn_80084A60(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x9E) * Clock_GetGameDelta(lbl_80593BE8));
        f18 = 1.0f;
    } else if (!fn_800861EC(Entity_GetActor(self))) {
        if (f50 && self->fDC < 1.0f) {
            if (f48 < f40) {
                f18 = 1.0f;
                f44 = 1;
            } else {
                f18 = 0.5f;
            }
            self->f950 = f48;
        } else {
            f18 = 0.0f;
        }
    } else {
        f18 = 0.0f;
    }
    if (fn_800CDA20(self)) {
        Actor &f54 = *fn_800CD9B0(self);
        if (gameThing_IsProp(&f54)) {
            if (fn_800A4438(&f54)) {
                f3C = f3C * 0.25f;
                f38 = 2.0f * f38;
            } else if (fn_800A4408(&f54)) {
                f3C = f3C * 0.5f;
                f38 = f38 * 1.5f;
            }
        }
    }
    self->f3A0 = fn_80393B28(*Entity_GetActor(self), self->f3A0);
    if (self->f3A0) {
        float f58 = f18 * 0.7f + 0.3f;
        if (f48 < f40)
            f58 = 1.0f;
        self->f3A0->s17(f58, -1.0f);
        fn_80114D70(self->f534, (int)(f58 * 1000.0f));
    }
    if (f18 >= 1.0f)
        f30 = f3C;
    else if (f18 < 0.5f)
        f30 = f38;
    if (fn_800664C0(*Entity_GetActor(self)))
        f30 = 0.0f;
    self->fDC = fn_800D9308(self->fDC, f30, Clock_GetGameDelta(lbl_80593BE8) * 10.0f);
    v20.z = self->fDC;
    if (!fn_800664C0(*Entity_GetActor(self)))
        fn_80065CB0(*Entity_GetActor(self), &v20);
    if (fn_800CD9B0(self)) {
        if (fn_800A4130(gameThing_AsProp(fn_800CD9B0(self))))
            f34 = 0xF6;
        else if (fn_800A43A0(gameThing_AsProp(fn_800CD9B0(self))))
            f34 = 0xDB;
        else
            f34 = 0xDE;
    } else if (f44) {
        f34 = 0x1F;
    } else if (f30 > 1.0f && !f44) {
        f34 = 0x1E;
    } else if (f30 < -1.0f) {
        f34 = 0x1F;
    } else {
        f34 = 0x20;
    }
    fn_80097CE8(*Entity_GetActor(self), f34, 1, 30.0f, 0, 7.5f, -1.0f);
    return 0;
}

extern "C" int fn_800D39D0(register ActorController *self)
{
    Vector v8;
    float f18 = fn_800CC1D4(self, 0, &v8);
    Vector v20;
    int f30 = 0;
    float f34 = fn_800B1884(*Entity_GetActor(self), 0xC9);
    if (!(self->f10 & 1) || (fn_800CC8BC(self) && fn_800CC148(self, 0x10))) {
        f30 = fn_800D3398(self);
        fn_800CD7A8(self);
        self->f10 &= ~1;
    }
    if (fn_800CC2E0(self))
        return f30;
    fn_80067050(*Entity_GetActor(self), &v20);
    float f38 = v20.z;
    Vector v40;
    Vector v50;
    if (fn_800CC338(self))
        f18 = 0.0f;
    f18 = f18 >= 0.0f ? (f18 <= 1.0f ? f18 : 1.0f) : 0.0f;
    float f60 = Vector_Dot(&v8, fn_800B1750(*Entity_GetActor(self)));
    f60 = f60 > 0.0f ? f60 : 0.0f;
    if (fn_800861EC(Entity_GetActor(self))) {
        v40.x = v8.x * f34 * f60 * f18;
        v40.y = v8.y * f34 * f60 * f18;
    } else {
        v40.x = fn_800B1750(*Entity_GetActor(self))->x * f34 * f60 * f18;
        v40.y = fn_800B1750(*Entity_GetActor(self))->y * f34 * f60 * f18;
    }
    v40.z = v20.z;
    if (f18 > 0.0f)
        fn_800B9D64(self, &v8, fn_800B1884(*Entity_GetActor(self), 0x42), 0);
    else
        fn_8044655C((char *)fn_8009AF80(*Entity_GetActor(self)) + 0x104, 0.0f, 1.0f);
    if (!fn_800664C0(*Entity_GetActor(self)))
        fn_80065CB0(*Entity_GetActor(self), &v40);
    if (v40.z < -1.0f)
        fn_80061CFC(Entity_GetActor(self));
    return f18 > 0.0f;
}

extern "C" void fn_800D3DC0(register ActorController *self)
{
    int f8;
    int fc;
    int f10 = -1;
    if (self->f10 & 1) {
        Vector v18;
        fn_800BDF20(self);
        fn_80067050(*Entity_GetActor(self), &v18);
        self->fDC = v18.z;
    }
    fn_800BEAC0(self, 0);
    float f28 = fn_800B1884(*Entity_GetActor(self), 0x29) * Clock_GetGameDelta(lbl_80593BE8);
    if (fn_800CDA20(self)) {
        Actor &f2c = *fn_800CD9B0(self);
        if (gameThing_IsProp(&f2c)) {
            if (fn_800A4438(&f2c))
                f28 = 2.0f * f28;
            else if (fn_800A4408(&f2c))
                f28 = f28 * 1.5f;
        }
    }
    fn_800C7BEC(self);
    if (fn_800CC76C(self))
        fn_800C8098(self);
    f8 = fn_800D39D0(self);
    fc = fn_800CC148(self, 9);
    fn_800CD3F4(self, f8);
    if (!fn_800861EC(Entity_GetActor(self)) && (!fn_80084A60(Entity_GetActor(self), f28) || !fc)
        && (fn_8009B04C(*Entity_GetActor(self)) != 0x63 || !fn_800CC2E0(self))) {
        self->v30(5);
        return;
    }
    if (fn_800CC2E0(self)) {
        fn_800E8884(self);
        fn_800BE638(self);
        return;
    }
    if (fn_800CDA20(self)) {
        if (fn_800A4130(gameThing_AsProp(fn_800CD9B0(self))) && fn_800CC0BC(self, 2)) {
            fn_800DA884(self, 0xF7);
            f10 = fn_80097CE8(*Entity_GetActor(self), 0xF7, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_800BD2D0(self, f10);
            if (fn_8009AFC8(*Entity_GetActor(self)) != 0xF6)
                fn_80097CE8(*Entity_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            return;
        }
        if (fn_800CC0BC(self, 10) || fn_800CC0BC(self, 6)) {
            Actor *f2c = fn_800CD9B0(self);
            if (f2c && gameThing_IsActorK(f2c)) {
                fn_800F8B90(self);
                return;
            }
        }
    } else {
        if (fn_800CC0BC(self, 0x12) && fn_800E07A4(self, 0))
            return;
        if (fn_800CC0BC(self, 4) && fn_800860FC(Entity_GetActor(self)) && fn_800CCA88(self) && fn_800D5FEC(self, 0))
            return;
    }
    if (fn_800CC0BC(self, 1) && !fn_800CDA20(self)) {
        self->f10 &= ~1;
        if (fn_800861EC(Entity_GetActor(self))
            || (fn_800CCA88(self) && fn_80084A60(Entity_GetActor(self), fn_800B1884(*Entity_GetActor(self), 0x20)))) {
            Vector v18;
            Vector v30;
            float f40 = fn_800CC1D4(self, 0, &v30);
            if (f40 > 0.5f)
                Vector_Copy(&v18, &v30);
            else
                Vector_Copy(&v18, fn_800B1750(*Entity_GetActor(self)));
            Actor *f2c = fn_800E9AF8(self, fn_800B1884(*Entity_GetActor(self), 0xE), fn_800B1884(*Entity_GetActor(self), 0xD),
                                     fn_800B1884(*Entity_GetActor(self), 0x14), 0, &v18);
            int f44 = 0;
            if (f2c)
                f44 = gameThing_GetHandle(*f2c);
            fn_8003EE24(gameThing_GetHandle(*Entity_GetActor(self)), f44, 0, 0);
            f10 = fn_80097CE8(*Entity_GetActor(self), 0x63, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_8003F488(gameThing_GetHandle(*Entity_GetActor(self)), 1, Clock_GetGameMs(lbl_80593BE8) + f10);
            self->b40A = 0;
            self->b409 = 0;
            self->b40B = 1;
            self->b40C = 0x15;
            self->f410 = 0xCA;
            if (!fn_800861EC(Entity_GetActor(self)) && f2c)
                fn_8005A828(*Entity_GetActor(self), fn_800B1724(*f2c));
            if (f10 > 0) {
                fn_800BD2D0(self, f10);
                fn_800BD3A8(self, f10);
                self->f3A0 = fn_80393B28(*Entity_GetActor(self), self->f3A0);
                if (self->f3A0) {
                    self->f3A0->s54();
                    self->f3A0 = 0;
                }
            } else {
                fn_800F1644(self);
            }
            return;
        }
    }
    if (fn_800CC0BC(self, 2) && !fn_800CDA20(self)) {
        Actor *f44 = fn_800E89B0(self, fn_800B1884(*Entity_GetActor(self), 0xEA), fn_800B1884(*Entity_GetActor(self), 4), 1, 0, 0);
        Vector v30;
        int f2c = 0x3E;
        self->f10 &= ~1;
        if (f44) {
            if (Vector_Distance(fn_800B1724(*Entity_GetActor(self)), fn_800B1724(*f44)) > fn_800B1884(*Entity_GetActor(self), 3))
                f2c = 0x3F;
            f44->v30(&v30, 0);
            fn_8005A828(*Entity_GetActor(self), &v30);
        }
        fn_80066604(*Entity_GetActor(self));
        fn_800DDCB4(self, f2c, 0);
    }
    if (!fc && Entity_GetActor(self)->v1D0(0.15f))
        self->v30(5);
}

extern "C" int fn_800D4870(register ActorController *self, int to)
{
    fn_800CD514(self, 0);
    self->f3A0 = fn_80393B28(*Entity_GetActor(self), self->f3A0);
    if (self->f3A0) {
        self->f3A0->s54();
        self->f3A0 = 0;
    }
    fn_8044667C((char *)fn_8009AF80(*Entity_GetActor(self)) + 0x104, 0, 0.0f, 0.0f, 0);
    self->f950 = -1.0f;
    return 1;
}

extern "C" int fn_800D4970(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    if ((self->f10 & 1) && type == 0x14) {
        self->f10 &= ~1;
        fn_80066604(*Entity_GetActor(self));
        return 1;
    }
    switch (type) {
    case 0x10:
        if (fn_8009B04C(*Entity_GetActor(self)) == 0x63) {
            if (fn_800CC148(self, 1) && !fn_800CC2E0(self)) {
                fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
                fn_800BD3A8(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
                fn_800BD2D0(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
            }
        } else {
            fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
        }
        break;
    case 0x4:
        if (fn_8009B04C(*Entity_GetActor(self)) == 0x63) {
            fn_800F1644(self);
            self->f3A0 = fn_80393D0C(*Entity_GetActor(self), fn_800ACD20(*Entity_GetActor(self), 0x65), 0xFF, 0xFF);
            if (self->f3A0)
                self->f3A0->s56();
        }
        break;
    case 0x4E:
        self->b409 = (unsigned int)(value - 1) < 3 ? (unsigned int)(value - 1) : 3;
        break;
    case 0x4F:
        self->b40B = value;
        if (extra)
            self->b40C = extra;
        else
            self->b40C = 0x15;
        break;
    case 0x50:
        self->b40A = (unsigned int)(value - 1) < 3 ? (unsigned int)(value - 1) : 3;
        break;
    case 0x18:
        if (self->f18 & 0x1000)
            fn_800E8768(self, 0);
        else
            fn_800E8768(self, 2);
        break;
    case 0x39:
        if (self->f18 & 0x1000)
            fn_800E8768(self, 1);
        else
            fn_800E8768(self, 3);
        break;
    case 0x19:
        if (self->f18 & 0x1000)
            fn_800E880C(self, 0);
        else
            fn_800E880C(self, 2);
        break;
    case 0x3A:
        if (self->f18 & 0x1000)
            fn_800E880C(self, 1);
        else
            fn_800E880C(self, 3);
        break;
    case 0x12:
        fn_800CD77C(self);
        break;
    default:
        return 0;
    }
    return 1;
}
