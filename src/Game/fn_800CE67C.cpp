// More controller states: ledge, walls, flight, swing, zipline, wire pickup, hover, then the static initializer
// and _GLOBAL_.I (docs/controller.md row 9).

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
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(Vector *v); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(Vector *pos, int z); virtual void s29();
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

struct Tgt : Ent {
    char d[0x194];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(Vector *v, int z); // +0x30
};

struct Body {
    void *m() __asm__("fn_80317958");
};

struct PBody : Body {
    int pad;
};

struct PropBase : Ent {
    char pad4[0x2C - 4];
    unsigned int f2C;
    char pad30[0x198 - 0x30];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(int v); // +0xE8
};

struct Prop : PropBase {
    char pad19C[0x290 - 0x19C];
    unsigned int flags; // +0x290
    char pad294[0x2D4 - 0x294];
    int f2D4;
    int f2D8;
    float f2DC;
    int f2E0;
};

struct Act : Ent {
    char pad4[0x380 - 4];
    void *f380;
};

struct Slot {
    char pad0[0x20];
    float dist; // +0x20
    char pad24[0xC];
} __attribute__((aligned(8)));

struct Query {
    char pad0[0x40];
    Slot slot[0x80]; // +0x40
    unsigned int count; // +0x1840
    int pad1844;
    unsigned int mask; // +0x1848
    int pad184c;
};

extern "C" {
int Controller_IsTimerActive(Controller *self);
Actor *Controller_GetActor(Controller *self);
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
void gameThing_FaceDir(Ent &actor, Vector *dir);
int fn_80048EBC(void *a, Vector *v, int b, int c, int d, float f, int e);
int fn_800C8CCC(ActorController *self, int motion, float f, int a, Vector *to);
void Controller_StartTimedMove(ActorController *self, Vector *to, float time);
void Controller_Attach(ActorController *self, Ent *thing, Ent *owner);
int fn_800489BC(Placement *p);
Ent &fn_80048A74(Placement *p);
ActorBase *fn_80048B44(Placement *p);
int fn_800B0CFC(Ent *e);
ActorBase *fn_80048958(Placement *p);
int fn_8010CDCC(Ent &actor, int event, void *target, int a3, int a4, int a5, int a6);
Controller *fn_80085928(void *actor);
int fn_80097CE8(Ent &actor, int anim, int mode, float speed, int set, float blend, float f);
void Controller_StartTimer(ActorController *self, unsigned int ms);
void Physics_ZeroVelocity(Ent &actor);
void Physics_SetKeyframed(Ent &actor, int a);
void Controller_DenyCancel(Controller *self);
int Controller_IsAI(Controller *self);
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
int Controller_IsTimedMove(Controller *self);
void fn_800C8358(ActorController *self);
void fn_800BDF20(ActorController *self);
int Controller_CanCancel(Controller *self);
int fn_800CB7A0(ActorController *self);
void Physics_SetGravity(Ent &actor, int a, int b);
void fn_8009AEC8(Ent &actor, int v);
int fn_8004B940(void *actor, Vector *dir, float *out, float a, float b, float c, float d);
Actor60 *fn_8009AF80(Ent &actor);
void fn_8019A988(void *anim);
int fn_800C388C(ActorController *self, Vector *dir, Vector *out, float f, Vector *outPos);
void Controller_AllowCancel(Controller *self);
int fn_8008603C(void *actor);
int fn_800CC440(Controller *self);
int Physics_GetVelocity(Ent &actor, Vector *vel);
float Vector_NormalizeLen(Vector *v);
Vector *fn_804471A8(Placement *p);
void fn_801BE9C8(Vector *out, Vector *a, Vector *b);
void Vector_AddTo(Vector *dst, Vector *src);
void Vector_Scale(Vector *out, Vector *v, float f);
void Physics_ApplyImpulse(Ent &actor, Vector *v, int a, int b, int c);
Vector *fn_800B17A8(Ent &actor);
void fn_800BEAC0(void *self, int v);
int fn_800C4D70(void *self, int a, float f, int b);
void fn_80061CFC(void *actor);
int fn_800CC0BC(void *self, int id);
void Controller_TryJumpAttack(void *self, int v);
int Controller_TryAirThrow(void *self, int v);
int fn_800CBF20(void *self);
int fn_800CC148(void *self, int id);
int fn_800D2CF8(ActorController *self);
int fn_800861EC(void *actor);
Actor *Controller_GetHeld(Controller *self);
void Controller_SetFlying(Controller *self, int on);
int Controller_GetState(void *e);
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
int Controller_IsHolding(void *self);
void fn_800CC3A4(void *self);
int Physics_IsKeyframed(Ent &actor);
int fn_8009B04C(Ent &actor);
void fn_800BDFFC(void *self);
void fn_800C05BC(void *self);
void fn_800CC3F4(void *self, int v);
float fn_800CC1D4(void *self, int id, Vector *stick);
unsigned int fn_80048C14(Placement *p, int v);
char *fn_8043289C(char *g);
float Clock_GetGameDelta(void *g);
int fn_80084A60(void *actor, float f);
int Controller_IsPowered(void *self);
void Controller_SetupHit(void *self, int motion);
void gameThing_FaceAway(Ent &actor, Vector *v);
int fn_800E339C(void *self);
void Controller_Land(void *self, float z);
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
void Controller_SetMotionEnding(Controller *self, int on);
void Controller_SaveTakeoff(ActorController *self);
void Physics_SetFriction(Ent &actor, float v);
float fn_8042FBB8(void *clock);
void Math_SinCosDeg(float deg, float *s, float *c);
void Vector_AddScaled(void *out, void *a, void *b, float s);
void Vector_Cross(void *out, void *a, void *b);
int Controller_IsMotionEnding(Controller *self);
int fn_8019E2CC(void *anim);
void *fn_800CE5B0(ActorController *self);
int fn_8043B2C8(void *slot);
Clip *fn_804355C0(Channel *ch);
void fn_8019C514(void *anim, int a, int b);
void fn_8019BA58(void *anim, int force, int root, int noTargets);
void Physics_SetVelocity(Ent &actor, Vector *v);
int fn_800CC338(Controller *self);
void fn_800C7BEC(ActorController *self);
void Controller_StepTimedMove(ActorController *self);
void Controller_SetMoving(Controller *self, int on);
void fn_800E8884(void *self);
void fn_800BE638(void *self);
int fn_8009AFC8(Ent &a);
int gameThing_IsActorK(void *thing);
void Controller_ThrowHeld(void *self);
int fn_800860FC(void *actor);
int fn_800D5FEC(ActorController *self, int a);
Actor *Controller_FindRangedTarget(void *self, float a, float b, float c, int d, Vector *dir);
void fn_8003EE24(int id, int other, int a, int b);
unsigned int Clock_GetGameMs(void *clock);
void fn_8003F488(int id, int a, unsigned int ms);
void gameThing_FacePoint(Ent &actor, Vector *p);
void Controller_StartTimer2(void *self, unsigned int ms);
void fn_800F1644(void *self);
Actor *Controller_FindTarget(void *self, float a, float b, int c, int d, int e);
float Vector_Distance(Vector *a, Vector *b);
void Controller_StartAttack(void *self, int a, int b);
void Controller_StartVolume(void *self, int index);
void fn_800E880C(void *self, int index);
void fn_800CC578(Controller *self, int a, int b);
unsigned int fn_80097CE8U(Ent &actor, int anim, int mode, float speed, int set, float blend, float f) __asm__("fn_80097CE8");
int fn_804439A4(void *clock);
int Controller_TryJump(ActorController *self, int a);
void fn_800D5514(ActorController *self);
Handle *fn_80393A60(Ent &actor, int id, int a);
int fn_8039D3C0(Handle *h);
void fn_80393698(Ent &actor, Handle *h);
int fn_800B2054(void *e);
void *fn_804366AC(void *p);
float *fn_804352C8(void *v, int i);
Ent *gameThing_AsPropE(void *c) __asm__("gameThing_AsProp");
void fn_8004E9C8(Query *q);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int bit);
void fn_8004E4B4(Query *q, void *pos, float r, void *world);
Slot *fn_8004E334(Query *q);
Ent *fn_80434C2C(Slot *s);
Ent *fn_8008529C(void *actor);
Ent *fn_8008588C(void *actor);
int fn_800CE0FC(void *self);
void *gameThing_AsActorK(void *c);
int fn_800F5CC8(void *self, void *c, int a);
int fn_8008572C(void *a, void *b);
int fn_8008615C(void *actor);
int fn_8004AC84(Vector *a, Vector *b, int c, int d, int e);
void *fn_800B1668(void *p);
void fn_80447218(void *a, void *b, int x, int y, int z, float *lo, float *hi);
float gameThing_GetHeight(Ent &actor);
void fn_800CE158(void *self, void *p);
void Controller_SetTarget(void *self, void *node, int v);
int fn_8009B234(void *p);
void *AI_GetTargetList(void *p);
void fn_801501AC(void *a, void *b);
int Controller_IsFlying(void *self);
Act *Entity_GetActorA(void *self) __asm__("Controller_GetActor");
Prop *fn_800CE0FCP(void *self) __asm__("fn_800CE0FC");
void *fn_800B24ACP(void *p) __asm__("fn_800B24AC");
float *fn_8042FB28F(void *p) __asm__("fn_8042FB28");
Prop *gameThing_AsPropP(void *p) __asm__("gameThing_AsProp");
PBody *fn_800B24ACB(void *p) __asm__("fn_800B24AC");
int fn_800A4468(void *p);
int fn_800A4160(void *p);
void fn_8002FD50(void *a, void *b, int c, int d, float f, Vector *g, void *h, int i, int j, float k, int *l, int m, int n, int o);
void fn_8009AD58(void *p, int v);
void Physics_SetMatrix(void *p, void *v);
void fn_800B0738(void *p);
float fn_8043D930(void *p);
void fn_8007FD34(void *a, void *b);
double __ieee754_sqrt(double x);
int fn_800E9AF8I(void *self, float a, float b, float c, int d, int e) __asm__("Controller_FindRangedTarget");
void fn_8014BB4C(void *p, Vector *v);
int fn_80133630();
Tgt *Controller_GetTarget(void *self);
Tgt *fn_80134870(void *a);
void Float4_Init(void *v, float x, float y, float z, float w);
int gameThing_IsDisabled(void *p);
void fn_800A4678(void *p, int v);
Tgt *fn_800E9630(void *self, float f, int a, int b, int c);
void fn_80434BA4(Vector *out, void *v);
void *fn_80318E84(void *p);
void fn_8009AD04(void *p, int v);
int Math_LaunchAngles(Vector *a, Vector *b, float f1, float f2, float *o1, float *o2);
float Vector_Heading(Vector *v);
void fn_801BEBBC(Vector *out, void *basis, Vector *in);
void fn_80435530(Vector *v, float f);
int gameThing_IsActor(void *p);
void *gameThing_AsActor(void *p);
void fn_800B9CE8(void *a, int b, void *c, void *d);
int fn_800A4370(void *p);
int fn_800B1D48(void *p);
void *fn_803A20D8(char *tbl, int a, void *self, int b, int c, int d, int e, float f);
void fn_80393938(void *self, void *c, int flag);
void fn_800A2B3C(void *p, int a, int b, int c, int d);
void Controller_SetTimedValue(void *self, int a, int b);
void Controller_TurnTo(void *self, Vector *v, float f, int z);
void fn_8044655C(void *axis, float v, float w);
}

ActorBase *fn_80048A74P(Placement *p) __asm__("fn_80048A74");

extern int lbl_8066F05C;
extern char lbl_80552110[];
extern char lbl_80593BE8[];
extern char lbl_80593DE0[];
extern char lbl_80593DD0[];
extern char lbl_8064AA80[];
extern char lbl_80552BC0[0x10];
extern char lbl_80552BD0[0x10];

extern "C" int fn_800CE67C(register ActorController *self, float a, Vector *to)
{
    if (Controller_IsTimerActive(self))
        return 0;
    float drop = fn_800B1724(*Controller_GetActor(self))->z - a;
    float lift = drop + 2.515f;
    Vector pos;
    fn_800B16D8(*Controller_GetActor(self), &pos);
    fn_8042FB28(&pos)->z -= lift;
    Vector from;
    Vector_Copy(&from, &pos);
    fn_8042FB28(&from)->z += 2.315f;
    Placement p;
    int hit = fn_8004A758(&from, to, 1.5f, 0x48041, &p, fn_800B24AC(*Controller_GetActor(self)),
                          fn_800B1CC8(*Controller_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    if ((fn_80437168(&p)->z < 0.0f ? -fn_80437168(&p)->z : fn_80437168(&p)->z) > 0.2f)
        return 0;
    Vector dir;
    Vector_Negate(&dir, fn_80437168(&p));
    hit = fn_8004A758(&from, &dir, 1.5f, 0x48041, &p, fn_800B24AC(*Controller_GetActor(self)),
                      fn_800B1CC8(*Controller_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    gameThing_FaceDir(*Controller_GetActor(self), &dir);
    float dist = fn_80434E0C(&p) - 0.76f;
    Vector_AddScaledTo(&pos, fn_800B1750(*Controller_GetActor(self)), dist);
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    pos.z += 0.45f;
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    if (!fn_800C8CCC(self, 0x11A, 0.2f, 0, &pos))
        return 0;
    Controller_StartTimedMove(self, &pos, 0.1f);
    Controller_Attach(self, 0, 0);
    if (fn_800489BC(&p) || fn_80048B44(&p)) {
        Ent *thing;
        thing = (Ent *)fn_80048A74P(&p);
        if (!thing)
            thing = (Ent *)fn_80048B44(&p);
        if (thing && fn_800B0CFC(thing))
            Controller_Attach(self, thing, (Ent *)fn_80048958(&p));
    }
    fn_8010CDCC(*Controller_GetActor(self), 0x35, 0, 0, 0, 0, 0);
    fn_80085928(Controller_GetActor(self))->v30(9);
    int ms = fn_80097CE8(*Controller_GetActor(self), 0x11B, 0, 30.0f, 0, 7.5f, -1.0f);
    if (ms > 0)
        Controller_StartTimer(self, ms);
    return 1;
}

extern "C" int fn_800CED68(register ActorController *self, int from)
{
    int ms = fn_80097CE8(*Controller_GetActor(self), 0x11C, 1, 30.0f, 0, 7.5f, -1.0f);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetKeyframed(*Controller_GetActor(self), 1);
    Controller_DenyCancel(self);
    if (ms > 0)
        Controller_StartTimer(self, ms);
    if (!Controller_IsAI(self) && fn_800CE5F4(self)) {
        Vector away;
        Vector_Sub(&away, fn_800B1724(*Controller_GetActor(self)), fn_80430F74(fn_800CE5F4(self)));
        Vector_Normalize(&away);
        if (Vector_Dot(&away, fn_800B1750(*Controller_GetActor(self))) < 0.0f)
            fn_80446C58(fn_800CE5F4(self), -60.0f);
        else
            fn_80446C58(fn_800CE5F4(self), -10.0f);
    }
    fn_800CA7C4(self);
    self->f10 = 0;
    if (fn_80085F4C(Controller_GetActor(self)))
        self->f10 |= 4;
    else
        fn_80086410(Controller_GetActor(self));
    return 1;
}

extern "C" int fn_800CEF80(register ActorController *self, int to)
{
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    if (!Controller_IsAI(self) && fn_800CE5F4(self))
        fn_80446C58(fn_800CE5F4(self), 0.0f);
    fn_800CA754(self);
    if (!(self->f10 & 4))
        fn_8008643C(Controller_GetActor(self));
    return 1;
}

extern "C" void fn_800CF058(register ActorController *self)
{
    fn_800C7BEC(self);
    if (Controller_IsTimedMove(self))
        fn_800C8358(self);
    if (Controller_IsTimerActive(self)) {
        fn_800BDF20(self);
        if (Controller_CanCancel(self) && fn_800CB7A0(self)) {
            Controller_DenyCancel(self);
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        }
    } else {
        Physics_SetKeyframed(*Controller_GetActor(self), 0);
        Physics_ZeroVelocity(*Controller_GetActor(self));
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(2);
        return;
    }
}

extern "C" int fn_800CF190(register ActorController *self, float height)
{
    float top;
    if (!fn_8004B940(Controller_GetActor(self), fn_800B1750(*Controller_GetActor(self)), &top, height + 0.1f, 1.5f,
                     height + 0.2f, 1.0f))
        return 0;
    return fn_800CE67C(self, top, fn_800B1750(*Controller_GetActor(self)));
}

extern "C" int fn_800CF27C(register ActorController *self, int from)
{
    fn_8009AEC8(*Controller_GetActor(self), 0);
    int ms = fn_80097CE8(*Controller_GetActor(self), 0x11A, 1, 30.0f, 0, 7.5f, -1.0f);
    if (ms < 0)
        return 0;
    Controller_StartTimer(self, ms);
    Physics_SetKeyframed(*Controller_GetActor(self), 1);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    return 1;
}

extern "C" int fn_800CF378(register ActorController *self, int to)
{
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    return 1;
}

extern "C" void fn_800CF3CC(register ActorController *self)
{
    fn_800C7BEC(self);
    fn_800BDF20(self);
    if (Controller_IsTimerActive(self))
        return;
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    fn_8019A988(fn_8009AF80(*Controller_GetActor(self)));
    if (fn_800C388C(self, 0, 0, 0.7f, 0))
        self->v30(2);
    else
        self->v30(5);
}

extern "C" int fn_800CF4FC(register ActorController *self, int a, int type, int c, int d)
{
    switch (type) {
    case 0x10:
        Controller_AllowCancel(self);
        break;
    case 0x12:
        Controller_AllowCancel(self);
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800CF584(register ActorController *self, Vector *normal)
{
    Vector pos;
    Vector_Copy(&pos, fn_800B1724(*Controller_GetActor(self)));
    if (!fn_8008603C(Controller_GetActor(self)))
        return 0;
    if (fn_800CC440(self))
        return 0;
    pos.z += 1.0f;
    if (Controller_GetActor(self)->v1D0(0.0f))
        return 0;
    Vector dir;
    Physics_GetVelocity(*self->actor, &dir);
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

extern "C" int Controller_StartWallflip(register ActorController *self, Vector *normal, int mode)
{
    fn_8009AEC8(*Controller_GetActor(self), 0);
    self->f904 = mode;
    Vector out, side, push;
    Vector_Copy(&out, normal);
    out.z = 0.0f;
    Vector_Normalize(&out);
    fn_801BE9C8(&side, &out, fn_800B1750(*Controller_GetActor(self)));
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
        Vector_AddTo(&side, fn_800B1750(*Controller_GetActor(self)));
        Vector_Normalize(&side);
        gameThing_FaceDir(*Controller_GetActor(self), &side);
        Vector_Scale(&push, &side, 2.0f);
        Physics_ApplyImpulse(*Controller_GetActor(self), &push, 1, 0, 0);
        break;
    case 3: {
        float d = Vector_Dot(fn_800B17A8(*Controller_GetActor(self)), &side);
        if (d > 0.0f) {
            self->f904 = 5;
            anim = 0x111;
        } else {
            self->f904 = 4;
            anim = 0x111;
        }
        gameThing_FaceDir(*Controller_GetActor(self), &side);
        Vector_Scale(&push, &side, 2.0f);
        Physics_ApplyImpulse(*Controller_GetActor(self), &push, 1, 0, 0);
        break;
    }
    default:
        break;
    }
    self->fD8 = fn_800B1724(*Controller_GetActor(self))->z;
    fn_8010CDCC(*Controller_GetActor(self), 0x2C, 0, 0, 0, 0, 0);
    self->v30(0x1B);
    fn_80097CE8(*Controller_GetActor(self), 0xB, 1, 30.0f, 0, 7.5f, -1.0f);
    int ms = fn_80097CE8(*Controller_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f);
    if (ms > 100)
        ms -= 100;
    Controller_StartTimer(self, ms);
    Vector_Copy(&self->f910, &side);
    return 0;
}

extern "C" int fn_800CFBDC(register ActorController *self, int from)
{
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    return 1;
}

extern "C" int fn_800CFC54(register ActorController *self, int to)
{
    switch (self->f904) {
    case 0:
        gameThing_FaceDir(*Controller_GetActor(self), &self->f910);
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
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    return 1;
}

extern "C" void fn_800CFD2C(register ActorController *self)
{
    if (Controller_IsTimedMove(self) != 0) {
        fn_800C8358(self);
    }
    fn_800BEAC0(self, 0);
    fn_800BDF20(self);
    if (fn_800C4D70(self, 0, 0.0f, 0) != 0) {
        if (self->f904 == 0) {
            fn_8009AF80(*Controller_GetActor(self))->clearX();
        }
        return;
    }
    if (Controller_CanCancel(self) != 0) {
        fn_80061CFC(Controller_GetActor(self));
        if (fn_800CC0BC(self, 5) != 0) {
            Vector v;
            if (fn_800CF584(self, &v) != 0) {
                Controller_StartWallflip(self, &v, 3);
                return;
            }
        }
        if (fn_800CC0BC(self, 2) != 0) {
            Controller_TryJumpAttack(self, 1);
            return;
        }
        if (fn_800CC0BC(self, 0x12) != 0 && Controller_TryAirThrow(self, 0) != 0) {
            return;
        }
        if (fn_800CBF20(self) != 0 && fn_800CC148(self, 9) != 0 && fn_800D2CF8(self) != 0) {
            self->v30(0x17);
            return;
        }
        if (fn_8008606C(Controller_GetActor(self)) != 0 && fn_800CC148(self, 9) != 0) {
            if (fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E)) != 0) {
                self->v30(0x1E);
                return;
            }
        }
    }
    if (Controller_IsTimerActive(self) != 0) {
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
    if (!fn_8008603C(Controller_GetActor(self)))
        return 0;
    if (fn_8008612C(Controller_GetActor(self)) && !fn_800CC148(self, 7) && !fn_800CC148(self, 0x18))
        return 0;
    if (fn_80086314(Controller_GetActor(self))) {
        if (!fn_800CC148(self, 7) && !fn_800CC148(self, 0x18))
            return 0;
    } else if (!fn_8008612C(Controller_GetActor(self)) && !fn_800CC148(self, 8) && !fn_800CC148(self, 0x18)) {
        return 0;
    }
    float f8 = 2.0f * fn_800B2670(*Controller_GetActor(self));
    Placement p;
    Vector v50;
    Vector_Copy(&v50, fn_800B1724(*Controller_GetActor(self)));
    v50.z += 0.25f;
    Vector v60;
    Vector_Copy(&v60, fn_800B1750(*Controller_GetActor(self)));
    if (!fn_8004A758(&v50, &v60, f8, 1, &p, 0, 0, 0, 10))
        return 0;
    if (!fn_800D0084(self, &p))
        return 0;
    return 1;
}

extern "C" int fn_800D0454(register ActorController *self, int unused)
{
    if (Controller_IsHolding(self))
        return 0;
    Physics_ZeroVelocity(*Controller_GetActor(self));
    fn_8009AEC8(*Controller_GetActor(self), 0);
    fn_80097CE8(*Controller_GetActor(self), 0x122, 1, 30.0f, 0, 7.5f, -1.0f);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    fn_800CC3A4(self);
    Controller_DenyCancel(self);
    return 1;
}

extern "C" int fn_800D0544(register ActorController *self, int unused)
{
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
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
    if (fn_8009B04C(*Controller_GetActor(self)) == 0x64) {
        if (fn_800C4D70(self, 0, 0.0f, 0))
            return;
        fn_800BDFFC(self);
        return;
    }
    self->f10 &= ~0x1000;
    if (fn_8008612C(Controller_GetActor(self)) || fn_80086314(Controller_GetActor(self))) {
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
    float f44 = 2.0f * fn_800B2670(*Controller_GetActor(self));
    Placement p;
    Vector v88;
    Vector_Copy(&v88, fn_800B1750(*Controller_GetActor(self)));
    if (!fn_8004A758(fn_800B1724(*Controller_GetActor(self)), &v88, f44, 1, &p, 0, 0, 0, 10)) {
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
    Vector_Copy(&v98, fn_800B1724(*Controller_GetActor(self)));
    v98.z += 2.1f;
    if (!fn_8004A758(&v98, &v88, f44, 1, &p, 0, 0, 0, 10)) {
        if (fn_800C8CCC(self, 0x11A, 0.2f, 1, 0)) {
            self->v30(10);
        } else {
            Vector vA8;
            Vector_Negate(&vA8, &v88);
            Controller_StartWallflip(self, &vA8, 3);
            fn_800CC3F4(self, 0xFA);
        }
        return;
    }
    Vector vA8;
    Vector_Copy(&vA8, fn_80437168(&p));
    float fB8 = v18.z;
    float fBC = v18.x;
    if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), fn_8043289C(lbl_80552110) + 0x370) < -0.2f)
        fBC = -fBC;
    if (!fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E) * 0.5f * Clock_GetGameDelta(lbl_80593BE8))) {
        Controller_StartWallflip(self, &vA8, 3);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    if (fn_800CC0BC(self, 5) && !fn_800CC148(self, 0x18)) {
        Controller_StartWallflip(self, &vA8, 3);
        fn_800CC3F4(self, 0xFA);
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        if (fn_80086374(Controller_GetActor(self)) && Controller_IsPowered(self)) {
            if (Controller_IsTimerActive(self))
                return;
            Controller_SetupHit(self, 0x64);
            if (!fn_80084B68(Controller_GetActor(self), self->f414)) {
                gameThing_FaceAway(*Controller_GetActor(self), fn_800B1750(*Controller_GetActor(self)));
                fn_800E339C(self);
                return;
            }
            self->b40A = 0;
            self->b409 = 0;
            self->b40B = 1;
            self->b40C = 0x15;
            self->f410 = 0xCA;
            f3C = fn_80097CE8(*Controller_GetActor(self), 0x64, 0, 30.0f, 0, 7.5f, -1.0f);
            Physics_SetKeyframed(*Controller_GetActor(self), 0);
            if (f3C > 0) {
                Controller_StartTimer(self, f3C);
                return;
            }
        }
        gameThing_FaceAway(*Controller_GetActor(self), fn_800B1750(*Controller_GetActor(self)));
        fn_800E339C(self);
        return;
    }
    if (!Controller_IsTimerActive(self) || Controller_CanCancel(self)) {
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
            f3C = fn_80097CE8(*Controller_GetActor(self), f40, 0, 30.0f, 0, 7.5f, -1.0f);
        if (f3C > 0) {
            Controller_DenyCancel(self);
            Controller_StartTimer(self, f3C);
            if (Physics_IsKeyframed(*Controller_GetActor(self)))
                Physics_SetKeyframed(*Controller_GetActor(self), 0);
        }
    }
    Vector vC0;
    Vector_Negate(&vC0, &vA8);
    fn_8042FB28(&vC0)->z = 0.0f;
    float fD0 = Vector_NormalizeLen(&vC0);
    if (fD0 > 0.1f)
        gameThing_FaceDir(*Controller_GetActor(self), &vC0);
    if (Controller_IsTimerActive(self)) {
        fn_800BDF20(self);
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x11E) {
            Vector vD8;
            if (Controller_GetActor(self)->v1D8(0.7f, &vD8, 0.2f) && !fn_800CC148(self, 0x18)) {
                Controller_Land(self, 0.0f);
                return;
            }
        }
    } else {
        if (!Physics_IsKeyframed(*Controller_GetActor(self)))
            Physics_SetKeyframed(*Controller_GetActor(self), 1);
        Physics_ZeroVelocity(*Controller_GetActor(self));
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
        Controller_AllowCancel(self);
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
        if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), fn_8043289C(lbl_80552110) + 0x370) < -0.2f)
            side = -side;
        switch (fn_8009B04C(*Controller_GetActor(self))) {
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
            fn_8019C408(fn_8009AF80(*Controller_GetActor(self)));
            Controller_StartTimer(self, (unsigned int)(fn_804442BC(ch->clip, 30.0f) * 1000.0f));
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

extern "C" int Controller_FindRunWall(register ActorController *self)
{
    Placement p;
    Vector pos, vel, dir;
    if (fn_800CC440(self))
        return 0;
    if (Controller_IsHolding(self))
        return 0;
    if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E)))
        return 0;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    Vector_Copy(&dir, fn_800B1750(*Controller_GetActor(self)));
    fn_800B16D8(*Controller_GetActor(self), &pos);
    pos.z += 1.0f;
    Vector_AddScaledTo(&pos, fn_800B1750(*Controller_GetActor(self)), 0.1f);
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
    if (Controller_IsAI(self)) {
        void *spot = fn_8044734C(AI_GetMover(fn_80085980(Controller_GetActor(self))));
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
    Controller_SetMotionEnding(self, 0);
    Controller_SaveTakeoff(self);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    fn_8042FB28(&vel)->z = 0.0f;
    self->f948 = fn_80434040(&vel);
    if (self->f948 < 10.0f)
        self->f948 = 10.0f;
    self->f940 = fn_800B1724(*Controller_GetActor(self))->z;
    self->f944 = fn_8042FBB8(lbl_80593BE8);
    float angle = 60.0f;
    float s, c;
    Math_SinCosDeg(angle, &s, &c);
    self->f94C = self->f948 * s;
    if (Vector_Dot(fn_800B17A8(*Controller_GetActor(self)), &self->f920) < 0.0f) {
        self->f10 = 0;
        fn_80097CE8(*Controller_GetActor(self), 0x10D, 1, 30.0f, 0, 7.5f, -1.0f);
    } else {
        self->f10 = 1;
        fn_80097CE8(*Controller_GetActor(self), 0x10C, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    return 1;
}

extern "C" void fn_800D1BEC(register ActorController *self)
{
    fn_800C7BEC(self);
    if (fn_800CC0BC(self, 2)) {
        Vector dir;
        Vector_AddScaled(&dir, fn_800B1750(*Controller_GetActor(self)), &self->f920, 1.0f);
        Vector_Normalize(&dir);
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
        if (fn_800E339C(self))
            return;
    }
    fn_800BDF20(self);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    if (vel.z < 0.0f && fn_800C388C(self, 0, 0, 0.7f, 0)) {
        Controller_Land(self, vel.z);
        return;
    }
    if (Controller_IsMotionEnding(self)) {
        if (fn_8019E2CC(fn_8009AF80(*Controller_GetActor(self))))
            self->v30(5);
        return;
    }
    if (!fn_800CC148(self, 8) && (!fn_800CE5B0(self) || fn_8043B2C8(fn_800CE5B0(self)))) {
        Channel *ch = (Channel *)fn_8009AF80(*Controller_GetActor(self));
        Clip *clip = fn_804355C0(ch);
        float t = fn_80199F24(clip, 0x54);
        fn_8019C514(fn_8009AF80(*Controller_GetActor(self)), 1, 0);
        if (t >= ch->time) {
            fn_8019DB24(ch, t);
            fn_8019BA58(fn_8009AF80(*Controller_GetActor(self)), 1, 1, 0);
            ((Actor1F0 *)fn_8009AF80(*Controller_GetActor(self)))->clear();
            Controller_SetMotionEnding(self, 1);
            return;
        }
    }
    if (!fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E) * Clock_GetGameDelta(lbl_80593BE8))) {
        self->v30(5);
        return;
    }
    Vector normal;
    Placement p;
    Vector v78, v88, fwd;
    Vector_Copy(&fwd, fn_800B1750(*Controller_GetActor(self)));
    Vector_Negate(&normal, &self->f920);
    float range = fn_800B2670(*Controller_GetActor(self)) + 1.0f;
    Vector top, end;
    Vector_AddScaled(&top, fn_800B1724(*Controller_GetActor(self)), lbl_80593DE0, 0.2f);
    Vector_AddScaled(&end, &top, &normal, range);
    Vector pos;
    fn_800B16D8(*Controller_GetActor(self), &pos);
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
        float dot = Vector_Dot(fn_800B17A8(*Controller_GetActor(self)), &away);
        if (dot > 0.0)
            mode = 1;
        else
            mode = 2;
        Controller_StartWallflip(self, &away, mode);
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
    float gap = fn_80434E0C(&p) - (fn_800B2670(*Controller_GetActor(self)) + 0.1f);
    fn_8042FB28(&side)->z = 0.0f;
    Vector_Normalize(&side);
    gameThing_FaceDir(*Controller_GetActor(self), &side);
    if (gap > 0.0f)
        Vector_AddScaledTo(&vel, &self->f920, -gap * 10.0f);
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

extern "C" int fn_800D23E0(register ActorController *self, int unused)
{
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    fn_800CC3F4(self, 1000);
    return 1;
}

extern "C" int fn_800D244C(register ActorController *self, int unused)
{
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    fn_8042FB28(&vel)->z = 0.0f;
    self->f948 = fn_80434040(&vel);
    if (self->f948 < 10.0f)
        self->f948 = 10.0f;
    self->f940 = fn_800B1724(*Controller_GetActor(self))->z;
    self->f944 = fn_8042FBB8(lbl_80593BE8);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    fn_80097CE8(*Controller_GetActor(self), 0x10E, 1, 30.0f, 0, 7.5f, -1.0f);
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
    if (!fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E) * Clock_GetGameDelta(lbl_80593BE8))) {
        fn_800CC3F4(self, 1000);
        self->v30(5);
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        Vector v;
        gameThing_FaceAway(*Controller_GetActor(self), fn_800B1750(*Controller_GetActor(self)));
        if (fn_800E339C(self)) {
            self->f3C = 400;
            return;
        }
    }
    Vector normal;
    Placement p;
    Vector v58, v68, fwd;
    float range = fn_800B2670(*Controller_GetActor(self)) + 1.0f;
    Vector_Copy(&fwd, fn_800B1750(*Controller_GetActor(self)));
    Vector_Negate(&normal, &self->f920);
    if (self->f948 < 8.0f && fn_800CC148(self, 7) && fn_8008603C(Controller_GetActor(self))) {
        fn_800BEAC0(self, 0);
        if (Controller_IsPowered(self)) {
            self->v30(8);
            return;
        }
    } else if (self->f948 < 0.5f) {
        Vector away;
        Vector_Negate(&away, &normal);
        Controller_StartWallflip(self, &away, 3);
        return;
    }
    if (fn_800CC0BC(self, 5)) {
        Vector away;
        Vector_Negate(&away, &normal);
        Controller_StartWallflip(self, &away, 3);
        return;
    }
    Vector pos;
    fn_800B16D8(*Controller_GetActor(self), &pos);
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
        if (!fn_800CF190(self, pos.z - fn_800B1724(*Controller_GetActor(self))->z)) {
            Vector away;
            Vector_Negate(&away, &normal);
            Controller_StartWallflip(self, &away, 3);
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
    float gap = fn_80434E0C(&p) - (fn_800B2670(*Controller_GetActor(self)) + 0.1f);
    gameThing_FaceDir(*Controller_GetActor(self), &normal);
    Vector v;
    Vector_Scale(&v, &up, self->f948);
    if (gap > 0.0f)
        Vector_AddScaledTo(&v, &self->f920, -gap * 10.0f);
    v.z = self->f948;
    self->f948 -= Clock_GetGameDelta(lbl_80593BE8) * 9.0f;
    Physics_SetVelocity(*Controller_GetActor(self), &v);
}

extern "C" int fn_800D2C98(register ActorController *self, int unused)
{
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    return 1;
}

extern "C" int fn_800D2CF8(register ActorController *self)
{
    if (fn_800861EC(Controller_GetActor(self)) != 0)
        return 1;
    register Actor *b;
    register Actor *a = Controller_GetActor(self);
    b = Controller_GetActor(self);
    if (fn_80084B68(a, fn_800B1884(*b, 0x29)) == 0)
        return 0;
    return 1;
}

extern "C" int fn_800D2DA8(register ActorController *self, int unused)
{
    int anim = 0x21;
    Ent *held = (Ent *)Controller_GetHeld(self);
    self->f18 &= ~0x1000000;
    Controller_SetFlying(self, 1);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    self->f10 = 0;
    if (Controller_GetState(self) == 2 || Controller_GetState(self) == 3 || Controller_GetState(self) == 4) {
        if (held && gameThing_IsProp(held)) {
            if (fn_800A4130(held))
                anim = 0xF8;
            else if (fn_800A4438(held))
                anim = 0xDF;
            else
                anim = 0xDC;
        }
        if (fn_80097CE8(*Controller_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f) > 0)
            self->f10 |= 1;
        else
            goto other;
    } else {
    other:
        if (held && gameThing_IsProp(held)) {
            if (fn_800A4130(held))
                fn_80097CE8(*Controller_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            else if (fn_800A4438(held))
                fn_80097CE8(*Controller_GetActor(self), 0xDE, 1, 30.0f, 0, 7.5f, -1.0f);
            else
                fn_80097CE8(*Controller_GetActor(self), 0xDB, 1, 30.0f, 0, 7.5f, -1.0f);
        } else {
            fn_80097CE8(*Controller_GetActor(self), 0x1E, 1, 30.0f, 0, 7.5f, -1.0f);
        }
    }
    self->f514 = fn_800B1884(*Controller_GetActor(self), 0xC9);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    self->fDC = vel.z;
    self->fDC = self->fDC >= -4.0f ? (self->fDC <= 8.0f ? self->fDC : 8.0f) : -4.0f;
    if (fn_800CE204(self))
        Controller_Attach(self, 0, 0);
    Controller_SaveTakeoff(self);
    OSReport("Activating flight effect %s\n", fn_800ACD20(*Controller_GetActor(self), 0x65), 0, 0, 0);
    self->f3A0 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x65), 0xFF, 0xFF);
    if (self->f3A0)
        self->f3A0->s56();
    self->f534 = fn_80114950(gameThing_GetHandle(*Controller_GetActor(self)), 0x34);
    fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x66), 0xFF, 0xFF);
    fn_804470BC((char *)fn_8009AF80(*Controller_GetActor(self)) + 0x104,
                fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x132, 0, -1.0f),
                fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x133, 0, -1.0f), 0.0f, 0.0f, 0);
    return 1;
}

extern "C" int fn_800D3398(register ActorController *self)
{
    Vector v8;
    float f18 = 0.5f;
    Vector v20;
    float f30 = 0.0f;
    int f34;
    float f38 = -fn_800B1884(*Controller_GetActor(self), 0x28);
    float f3C = fn_800B1884(*Controller_GetActor(self), 0x27);
    float f40 = fn_800B1884(*Controller_GetActor(self), 0x2A);
    int f44 = 0;
    float f48;
    int f4C = fn_800CC148(self, 0x10);
    int f50 = fn_80085300(Controller_GetActor(self), fn_800B1724(*Controller_GetActor(self)), 0.7f, f40 + 1.0f, &f48);
    if (f50)
        self->f950 = f48;
    else
        self->f950 = -1.0f;
    Physics_GetVelocity(*Controller_GetActor(self), &v20);
    self->fDC = v20.z;
    if (f4C) {
        fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x9E) * Clock_GetGameDelta(lbl_80593BE8));
        f18 = 1.0f;
    } else if (!fn_800861EC(Controller_GetActor(self))) {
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
    if (Controller_IsHolding(self)) {
        Actor &f54 = *Controller_GetHeld(self);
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
    self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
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
    if (Physics_IsKeyframed(*Controller_GetActor(self)))
        f30 = 0.0f;
    self->fDC = fn_800D9308(self->fDC, f30, Clock_GetGameDelta(lbl_80593BE8) * 10.0f);
    v20.z = self->fDC;
    if (!Physics_IsKeyframed(*Controller_GetActor(self)))
        Physics_SetVelocity(*Controller_GetActor(self), &v20);
    if (Controller_GetHeld(self)) {
        if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self))))
            f34 = 0xF6;
        else if (fn_800A43A0(gameThing_AsProp(Controller_GetHeld(self))))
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
    fn_80097CE8(*Controller_GetActor(self), f34, 1, 30.0f, 0, 7.5f, -1.0f);
    return 0;
}

extern "C" int fn_800D39D0(register ActorController *self)
{
    Vector v8;
    float f18 = fn_800CC1D4(self, 0, &v8);
    Vector v20;
    int f30 = 0;
    float f34 = fn_800B1884(*Controller_GetActor(self), 0xC9);
    if (!(self->f10 & 1) || (Controller_CanCancel(self) && fn_800CC148(self, 0x10))) {
        f30 = fn_800D3398(self);
        Controller_DenyCancel(self);
        self->f10 &= ~1;
    }
    if (Controller_IsTimerActive(self))
        return f30;
    Physics_GetVelocity(*Controller_GetActor(self), &v20);
    float f38 = v20.z;
    Vector v40;
    Vector v50;
    if (fn_800CC338(self))
        f18 = 0.0f;
    f18 = f18 >= 0.0f ? (f18 <= 1.0f ? f18 : 1.0f) : 0.0f;
    float f60 = Vector_Dot(&v8, fn_800B1750(*Controller_GetActor(self)));
    f60 = f60 > 0.0f ? f60 : 0.0f;
    if (fn_800861EC(Controller_GetActor(self))) {
        v40.x = v8.x * f34 * f60 * f18;
        v40.y = v8.y * f34 * f60 * f18;
    } else {
        v40.x = fn_800B1750(*Controller_GetActor(self))->x * f34 * f60 * f18;
        v40.y = fn_800B1750(*Controller_GetActor(self))->y * f34 * f60 * f18;
    }
    v40.z = v20.z;
    if (f18 > 0.0f)
        Controller_TurnTo(self, &v8, fn_800B1884(*Controller_GetActor(self), 0x42), 0);
    else
        fn_8044655C((char *)fn_8009AF80(*Controller_GetActor(self)) + 0x104, 0.0f, 1.0f);
    if (!Physics_IsKeyframed(*Controller_GetActor(self)))
        Physics_SetVelocity(*Controller_GetActor(self), &v40);
    if (v40.z < -1.0f)
        fn_80061CFC(Controller_GetActor(self));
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
        Physics_GetVelocity(*Controller_GetActor(self), &v18);
        self->fDC = v18.z;
    }
    fn_800BEAC0(self, 0);
    float f28 = fn_800B1884(*Controller_GetActor(self), 0x29) * Clock_GetGameDelta(lbl_80593BE8);
    if (Controller_IsHolding(self)) {
        Actor &f2c = *Controller_GetHeld(self);
        if (gameThing_IsProp(&f2c)) {
            if (fn_800A4438(&f2c))
                f28 = 2.0f * f28;
            else if (fn_800A4408(&f2c))
                f28 = f28 * 1.5f;
        }
    }
    fn_800C7BEC(self);
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    f8 = fn_800D39D0(self);
    fc = fn_800CC148(self, 9);
    Controller_SetMoving(self, f8);
    if (!fn_800861EC(Controller_GetActor(self)) && (!fn_80084A60(Controller_GetActor(self), f28) || !fc)
        && (fn_8009B04C(*Controller_GetActor(self)) != 0x63 || !Controller_IsTimerActive(self))) {
        self->v30(5);
        return;
    }
    if (Controller_IsTimerActive(self)) {
        fn_800E8884(self);
        fn_800BE638(self);
        return;
    }
    if (Controller_IsHolding(self)) {
        if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self))) && fn_800CC0BC(self, 2)) {
            Controller_SetupHit(self, 0xF7);
            f10 = fn_80097CE8(*Controller_GetActor(self), 0xF7, 0, 30.0f, 0, 7.5f, -1.0f);
            Controller_StartTimer(self, f10);
            if (fn_8009AFC8(*Controller_GetActor(self)) != 0xF6)
                fn_80097CE8(*Controller_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            return;
        }
        if (fn_800CC0BC(self, 10) || fn_800CC0BC(self, 6)) {
            Actor *f2c = Controller_GetHeld(self);
            if (f2c && gameThing_IsActorK(f2c)) {
                Controller_ThrowHeld(self);
                return;
            }
        }
    } else {
        if (fn_800CC0BC(self, 0x12) && Controller_TryAirThrow(self, 0))
            return;
        if (fn_800CC0BC(self, 4) && fn_800860FC(Controller_GetActor(self)) && Controller_IsPowered(self) && fn_800D5FEC(self, 0))
            return;
    }
    if (fn_800CC0BC(self, 1) && !Controller_IsHolding(self)) {
        self->f10 &= ~1;
        if (fn_800861EC(Controller_GetActor(self))
            || (Controller_IsPowered(self) && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x20)))) {
            Vector v18;
            Vector v30;
            float f40 = fn_800CC1D4(self, 0, &v30);
            if (f40 > 0.5f)
                Vector_Copy(&v18, &v30);
            else
                Vector_Copy(&v18, fn_800B1750(*Controller_GetActor(self)));
            Actor *f2c = Controller_FindRangedTarget(self, fn_800B1884(*Controller_GetActor(self), 0xE), fn_800B1884(*Controller_GetActor(self), 0xD),
                                     fn_800B1884(*Controller_GetActor(self), 0x14), 0, &v18);
            int f44 = 0;
            if (f2c)
                f44 = gameThing_GetHandle(*f2c);
            fn_8003EE24(gameThing_GetHandle(*Controller_GetActor(self)), f44, 0, 0);
            f10 = fn_80097CE8(*Controller_GetActor(self), 0x63, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_8003F488(gameThing_GetHandle(*Controller_GetActor(self)), 1, Clock_GetGameMs(lbl_80593BE8) + f10);
            self->b40A = 0;
            self->b409 = 0;
            self->b40B = 1;
            self->b40C = 0x15;
            self->f410 = 0xCA;
            if (!fn_800861EC(Controller_GetActor(self)) && f2c)
                gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*f2c));
            if (f10 > 0) {
                Controller_StartTimer(self, f10);
                Controller_StartTimer2(self, f10);
                self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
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
    if (fn_800CC0BC(self, 2) && !Controller_IsHolding(self)) {
        Actor *f44 = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xEA), fn_800B1884(*Controller_GetActor(self), 4), 1, 0, 0);
        Vector v30;
        int f2c = 0x3E;
        self->f10 &= ~1;
        if (f44) {
            if (Vector_Distance(fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*f44)) > fn_800B1884(*Controller_GetActor(self), 3))
                f2c = 0x3F;
            f44->v30(&v30, 0);
            gameThing_FacePoint(*Controller_GetActor(self), &v30);
        }
        Physics_ZeroVelocity(*Controller_GetActor(self));
        Controller_StartAttack(self, f2c, 0);
    }
    if (!fc && Controller_GetActor(self)->v1D0(0.15f))
        self->v30(5);
}

extern "C" int fn_800D4870(register ActorController *self, int to)
{
    Controller_SetFlying(self, 0);
    self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
    if (self->f3A0) {
        self->f3A0->s54();
        self->f3A0 = 0;
    }
    fn_8044667C((char *)fn_8009AF80(*Controller_GetActor(self)) + 0x104, 0, 0.0f, 0.0f, 0);
    self->f950 = -1.0f;
    return 1;
}

extern "C" int fn_800D4970(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    if ((self->f10 & 1) && type == 0x14) {
        self->f10 &= ~1;
        Physics_ZeroVelocity(*Controller_GetActor(self));
        return 1;
    }
    switch (type) {
    case 0x10:
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x63) {
            if (fn_800CC148(self, 1) && !Controller_IsTimerActive(self)) {
                fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
                Controller_StartTimer2(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
                Controller_StartTimer(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
            }
        } else {
            fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
        }
        break;
    case 0x4:
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x63) {
            fn_800F1644(self);
            self->f3A0 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x65), 0xFF, 0xFF);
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
            Controller_StartVolume(self, 0);
        else
            Controller_StartVolume(self, 2);
        break;
    case 0x39:
        if (self->f18 & 0x1000)
            Controller_StartVolume(self, 1);
        else
            Controller_StartVolume(self, 3);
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
        Controller_AllowCancel(self);
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800D4DCC(register ActorController *self, int from)
{
    self->f10 = 0;
    fn_800CC578(self, 0, 0);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    int ms = fn_80097CE8U(*Controller_GetActor(self), 0x118, 1, 30.0f, 0, 7.5f, -1.0f);
    Controller_StartTimer(self, ms);
    self->fD8 = fn_800B1724(*Controller_GetActor(self))->z;
    Controller_SaveTakeoff(self);
    Controller_DenyCancel(self);
    fn_8010CDCC(*Controller_GetActor(self), 0x2F, 0, 0, 0, 0, 0);
    return 1;
}

extern "C" void fn_800D4F20(register ActorController *self)
{
    fn_800BDFFC(self);
    if (fn_804439A4(lbl_80593BE8))
        return;
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    Vector v8;
    float f18 = fn_800CC1D4(self, 0, &v8);
    if (f18 > 0.5f)
        Controller_TurnTo(self, &v8, fn_800B1884(*Controller_GetActor(self), 0x42) * 0.3f, 0);
    if (Controller_IsAI(self) && fn_800CC148(self, 0x15)) {
        Vector v20;
        Physics_GetVelocity(*Controller_GetActor(self), &v20);
        v20.z += 6.0f;
        Physics_SetVelocity(*Controller_GetActor(self), &v20);
    }
    fn_800C7BEC(self);
    if ((!fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E) * Clock_GetGameDelta(lbl_80593BE8))
         || !fn_800CC148(self, 9))
        && Controller_CanCancel(self)) {
        self->v30(5);
        return;
    }
    if (fn_800C4D70(self, 0, 0.0f, 0)) {
        Vector v20;
        Physics_GetVelocity(*Controller_GetActor(self), &v20);
        Controller_Land(self, v20.z);
        return;
    }
    if (Controller_CanCancel(self) && fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
        return;
    if (fn_800CC148(self, 7) && fn_8008603C(Controller_GetActor(self))) {
        switch (Controller_FindRunWall(self)) {
        case 1:
        case 2:
            self->v30(8);
            return;
        }
    }
    if (self->f10 & 1) {
        if (fn_800CC0BC(self, 0x12) && Controller_TryAirThrow(self, 0))
            return;
        if (fn_800CC0BC(self, 2) || (self->f10 & 2)) {
            Controller_TryJumpAttack(self, 0);
            return;
        }
    } else if (fn_800CC0BC(self, 2)) {
        self->f10 |= 2;
    }
}

extern "C" int fn_800D532C(register ActorController *self, int unused, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
        Controller_TryJump(self, 0x119);
        Controller_StartTimer(self, 0);
        break;
    case 0x2C:
        self->f10 |= 1;
        break;
    case 0x2D:
        self->f10 &= ~1;
        break;
    case 0x23: {
        Handle *f18 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0x15, 1);
        Vector v20;
        Vector_Copy(&v20, fn_800B1724(*Controller_GetActor(self)));
        Vector_AddScaledTo(&v20, fn_800B1750(*Controller_GetActor(self)), 3.0f);
        v20.z += 10.0f;
        if (f18)
            f18->s28(&v20, 0);
        break;
    }
    case 0x24:
        fn_800D5514(self);
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" void fn_800D5514(register ActorController *self)
{
    Handle *h = fn_80393A60(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0);
    if (h) {
        if (fn_8039D3C0(h))
            fn_80393698(*Controller_GetActor(self), h);
        h->s20();
        h->s44();
        Vector v;
        if (Physics_GetVelocity(*Controller_GetActor(self), &v))
            h->s22(&v);
    }
}

extern "C" int fn_800D569C(register ActorController *self, int to)
{
    fn_8019C514(fn_8009AF80(*Controller_GetActor(self)), 1, 0);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    fn_800D5514(self);
    return 1;
}

extern "C" int fn_800D572C(register ActorController *self)
{
    self->v30(0x21);
    return 1;
}

extern "C" int fn_800D579C(register ActorController *self, int unused)
{
    int handle = fn_80097CE8(*Controller_GetActor(self), 0x112, 0, 30.0f, 0, 7.5f, -1.0f);
    self->f10 = 0;
    if (handle < 0)
        return 0;
    fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xC4));
    Controller_StartTimer(self, 0x3E8);
    Controller_DenyCancel(self);
    fn_8010CDCC(*Controller_GetActor(self), 0x77, 0, 0, 0, 0, 0);
    return 1;
}

extern "C" void fn_800D58B0(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    if (Controller_CanCancel(self) && !fn_800CC148(self, 9)) {
        self->v30(5);
        return;
    }
    if ((self->f10 & 4) && fn_800C4D70(self, 0, 0.0f, 0))
        return;
    fn_800BDFFC(self);
    Vector v8;
    float f18 = fn_800CC1D4(self, 0, &v8);
    if (f18 > 0.5f && Vector_Dot(&v8, fn_800B1750(*Controller_GetActor(self))) > 0.0f)
        Controller_TurnTo(self, &v8, fn_800B1884(*Controller_GetActor(self), 0x42) * 0.3f, 0);
    fn_800C7BEC(self);
    fn_800BEAC0(self, 0);
    if (self->f10 & 1) {
        if (fn_800CC0BC(self, 0x12) && Controller_TryAirThrow(self, 0))
            return;
        if (fn_800CC0BC(self, 2) || (self->f10 & 0x80)) {
            Controller_TryJumpAttack(self, 0);
            return;
        }
    } else if (fn_800CC0BC(self, 2)) {
        self->f10 |= 0x80;
    }
    if (fn_800D01A4(self)) {
        switch (Controller_FindRunWall(self)) {
        case 1:
            self->v30(8);
            break;
        case 2:
            self->v30(8);
            break;
        }
    }
}

extern "C" int fn_800D5BC0(register ActorController *self, int to)
{
    fn_8019C514(fn_8009AF80(*Controller_GetActor(self)), 0, 0);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    self->f10 &= ~0x80;
    return 1;
}

struct Contact {
    char pad0[0x10];
    void *f10;
};

extern "C" int fn_800D5C54(register ActorController *self, void *other, Contact *c, int a, int d)
{
    if (!other || fn_800B2054(other)) {
        if (*fn_804352C8(fn_804366AC(c->f10), 2) < 0.7f)
            d = 0;
        else
            d = 1;
        if (d)
            return 0;
        if (fn_800D01A4(self)) {
            switch (Controller_FindRunWall(self)) {
            case 1:
                self->v30(8);
                break;
            case 2:
                self->v30(8);
                break;
            }
            return 1;
        }
    }
    return 0;
}

extern "C" int fn_800D5DC8(register ActorController *self, int unused, int type, int value, int extra)
{
    switch (type) {
    case 0x5A:
        self->f10 |= 4;
        break;
    case 0x14:
        self->v30(6);
        break;
    case 0x2C:
        self->f10 |= 1;
        break;
    case 0x2D:
        self->f10 &= ~1;
        break;
    case 0x23: {
        Handle *f18 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0x15, 1);
        Vector v20;
        Vector_Copy(&v20, fn_800B1724(*Controller_GetActor(self)));
        Vector_AddScaledTo(&v20, fn_800B1750(*Controller_GetActor(self)), 10.0f);
        v20.z += 3.0f;
        if (f18)
            f18->s28(&v20, 0);
        break;
    }
    case 0x24:
        fn_800D5514(self);
        break;
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800D5FEC(register ActorController *self, int mode)
{
    Query q;
    Slot *e;
    Ent *cand;
    fn_8004E9C8(&q);
    Vector v1868;
    Ent *f1878 = 0;
    Ent &me = *fn_8008529C(Controller_GetActor(self));
    if (Controller_IsHolding(self))
        return 0;
    if (mode) {
        if (Controller_IsAI(self)) {
            Ent *f1880 = fn_8008588C(Controller_GetActor(self));
            if (!f1880 || !gameThing_IsProp(f1880))
                return 0;
            f1878 = f1880;
        } else {
            f1878 = (Ent *)(Act *)fn_800CE0FC(self);
            if (!f1878 || !gameThing_IsProp(f1878))
                return 0;
        }
    } else {
        fn_80434C88(&q);
        fn_80434CDC(&q, 2);
        fn_80434CDC(&q, 8);
        fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), fn_800B1884(*Controller_GetActor(self), 0xF0), fn_800B1CC8(*Controller_GetActor(self)));
        while ((e = fn_8004E334(&q)) != 0) {
            cand = fn_80434C2C(e);
            if (!cand)
                continue;
            if (!gameThing_IsProp(cand) || !gameThing_IsActorK(cand) || !fn_800F5CC8(self, gameThing_AsActorK(cand), 1))
                continue;
            if (fn_800A4130(gameThing_AsPropE(cand)))
                continue;
            if (!fn_800F5CC8(self, gameThing_AsActorK(cand), 1))
                continue;
            if (!fn_8008572C(Controller_GetActor(self), gameThing_AsPropE(cand)) && !fn_8008615C(Controller_GetActor(self)))
                continue;
            if (cand == &me)
                continue;
            Vector v1888;
            Vector v1898;
            Vector_Copy(&v1888, fn_800B1724(*Controller_GetActor(self)));
            Vector_Copy(&v1898, fn_800B1724(*cand));
            v1888.z += 0.5f;
            v1898.z += 0.2f;
            if (fn_8004AC84(&v1888, &v1898, 0, gameThing_GetHandle(*cand), 0x55))
                continue;
            if (Controller_GetState(self) != 0x17) {
                float f18a8 = 3.4028235e38f;
                float f18ac = -3.4028235e38f;
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 0, 0, 0, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 1, 1, 1, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 0, 0, 1, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 0, 1, 1, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 1, 1, 0, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 1, 0, 0, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 1, 0, 1, &f18a8, &f18ac);
                fn_80447218((char *)cand + 0x50, fn_800B1668(cand), 0, 1, 0, &f18a8, &f18ac);
                float f18b0 = (f18ac - f18a8) * 0.3f;
                f18b0 = f18b0 > 0.3f ? f18b0 : 0.3f;
                float f18b4 = f18a8 + f18b0;
                float f18b8 = Physics_IsKeyframed(*cand) ? f18a8 - gameThing_GetHeight(*Controller_GetActor(self)) * 0.5f : f18a8 - f18b0;
                float f18bc = fn_800B1724(*Controller_GetActor(self))->z;
                if (!(f18bc >= f18b8 ? f18bc <= f18b4 : 0))
                    continue;
            }
            Vector_Sub(&v1868, fn_800B1724(*cand), fn_800B1724(*Controller_GetActor(self)));
            Vector_Normalize(&v1868);
            if (Vector_Dot(&v1868, fn_800B1750(*Controller_GetActor(self))) < fn_800B1884(*Controller_GetActor(self), 0xEF))
                continue;
            f1878 = gameThing_AsPropE(cand);
            break;
        }
        if (!f1878)
            return 0;
        fn_800CE158(self, f1878);
        Controller_SetTarget(self, f1878, 1);
    }
    if (fn_8009B234(f1878))
        return 0;
    if (!mode) {
        if (!fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xC4)))
            return 0;
    }
    gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*f1878));
    if (Controller_IsAI(self))
        fn_801501AC(AI_GetTargetList(Entity_GetActorA(self)->f380), f1878);
    if (Controller_IsFlying(self)) {
        self->v30(0x22);
        self->f10 |= 1;
        fn_80097CE8(*Controller_GetActor(self), 0x116, 0, 30.0f, 0, 7.5f, -1.0f);
    } else {
        self->v30(0x22);
    }
    return 1;
}

extern "C" int fn_800D6974(register ActorController *self, int from)
{
    int ms;
    self->f10 = 0;
    if (self->f18 & 0x08000000) {
        ms = fn_80097CE8(*Controller_GetActor(self), 0x4D, 0, 30.0f, 0, 7.5f, -1.0f);
        ms = 1000;
    } else {
        ms = fn_80097CE8(*Controller_GetActor(self), 0x115, 0, 30.0f, 0, 7.5f, -1.0f);
        if (ms < 0)
            return 0;
        fn_8010CDCC(*Controller_GetActor(self), 0x2F, 0, 0, 0, 0, 0);
    }
    if (!(self->f10 & 1))
        fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
    Controller_StartTimer(self, ms);
    Controller_DenyCancel(self);
    return 1;
}

extern "C" void fn_800D6AFC(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    if (Controller_IsTimerActive(self)) {
        fn_800BDFFC(self);
    } else {
        Physics_ZeroVelocity(*Controller_GetActor(self));
        Controller_AllowCancel(self);
    }
    Prop &obj = *fn_800CE0FCP(self);
    if (!&obj || !gameThing_IsProp(&obj) || gameThing_IsDisabled(&obj) || fn_8009B234(&obj)) {
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x4D) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            fn_800CC3A4(self);
        }
        if (!(self->f10 & 1))
            self->v30(2);
        else
            self->v30(0x17);
        return;
    }
    if (fn_8008615C(Controller_GetActor(self)) && (fn_800CC0BC(self, 2) || fn_800CC0BC(self, 0xA))) {
        fn_800D5514(self);
        Prop *f0c = &obj;
        Vector v10;
        Vector v20;
        float f30;
        Tgt *f34;
        float f38;
        f30 = fn_800B1884(*Controller_GetActor(self), 0x31);
        f38 = fn_800B1884(*Controller_GetActor(self), 0x71);
        fn_800A4678(f0c, 0);
        f34 = fn_800E9630(self, f30, 0, 0, 0);
        fn_80434BA4(&v10, fn_80318E84(fn_800B24ACP(f0c)));
        fn_8009AD04(f0c, gameThing_GetHandle(*Controller_GetActor(self)));
        if (f34) {
            Vector v40;
            Vector v50;
            float f60;
            float f64;
            float f68;
            float f6c;
            f34->s5(&v40, 0);
            Vector_Sub(&v50, &v40, &v10);
            f6c = Vector_NormalizeLen(&v50);
            if (!Math_LaunchAngles(&v10, &v40, f38, 20.0f, &f64, &f68))
                goto fallback;
            f60 = f64;
            if (f60 < -50.0f)
                goto fallback;
            Vector v70;
            *fn_8042FB28F(&v70) = f60;
            fn_8042FB28F(&v70)[2] = Vector_Heading(&v50);
            fn_8042FB28F(&v70)[1] = 0.0f;
            fn_801BEBBC(&v20, lbl_80593DD0, &v70);
            fn_80435530(&v20, f38);
            if (gameThing_IsActor(f34) && fn_80085928(gameThing_AsActor(f34)))
                fn_800B9CE8(fn_80085928(gameThing_AsActor(f34)), 2, f0c, Controller_GetActor(self));
            goto done;
        }
    fallback:
        Vector_Copy(&v20, fn_800B1750(*Controller_GetActor(self)));
        v20.z += 0.2f;
        Vector_Normalize(&v20);
        fn_80435530(&v20, f38);
    done:
        if (fn_800A4370(f0c) && fn_800B1D48(f0c) == 3 && Physics_IsKeyframed(*f0c) && gameThing_IsProp(f0c)) {
            if (gameThing_AsPropP(f0c)->f2D4)
                fn_80393938(f0c, fn_803A20D8(lbl_8064AA80, 0, f0c, 0, gameThing_AsPropP(f0c)->f2D4, 0, 0, 0.0f), 1);
            if (Physics_IsKeyframed(*f0c) && gameThing_AsPropP(f0c)->f2D8)
                fn_80393938(f0c, fn_803A20D8(lbl_8064AA80, 0, f0c, 0, gameThing_AsPropP(f0c)->f2D8, 0, 0, 0.0f), 1);
            Physics_SetKeyframed(*f0c, 0);
            fn_800A2B3C(gameThing_AsPropP(f0c), 1, 0, 0, 0);
        }
        Physics_SetVelocity(*f0c, &v20);
        Controller_SetTimedValue(self, gameThing_GetHandle(*f0c), 0x3E8);
        fn_8010CDCC(*Controller_GetActor(self), 0x22, f0c, 0, 0, 0, 0);
        if (!(self->f10 & 1)) {
            self->v30(2);
        } else {
            Controller_StartTimer(self, 0);
            self->v30(0x17);
            return;
        }
    }
    if (Controller_CanCancel(self) && fn_800CB7A0(self))
        return;
    fn_800C7BEC(self);
    if (Controller_GetHeld(self) || !Controller_IsTimerActive(self)) {
        if (!(self->f10 & 1))
            self->v30(2);
        else
            self->v30(0x17);
    }
}

extern "C" int fn_800D7370(register ActorController *self, int to)
{
    self->f18 &= ~0x08000000;
    return 1;
}

extern "C" int fn_800D73B0(register ActorController *self, void *other, Contact *c, int a, int d)
{
    return 0;
}

extern "C" int fn_800D73F0(register ActorController *self, int unused, int type, int value, int extra)
{
    switch (type) {
    case 0x23: {
        Handle *f28 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0x15, 1);
        Prop &obj = *fn_800CE0FCP(self);
        Vector v30;
        if (&obj && gameThing_IsProp(&obj)) {
            Vector_Copy(&v30, fn_800B1724(obj));
        } else {
            Vector_Copy(&v30, fn_800B1724(*Controller_GetActor(self)));
            Vector_AddScaledTo(&v30, fn_800B1750(*Controller_GetActor(self)), 10.0f);
            v30.z += 3.0f;
        }
        if (f28)
            f28->s28(&v30, 0);
        fn_8010CDCC(*Controller_GetActor(self), 0x30, &obj, 0, 0x320, 0, 0);
        break;
    }
    case 0x24:
        fn_800D5514(self);
        break;
    case 0x14:
    case 5: {
        Prop &obj = *fn_800CE0FCP(self);
        if (&obj && !(self->f18 & 0x8000000)) {
            int f28 = &obj && gameThing_IsProp(&obj) ? fn_800A4468(gameThing_AsProp(&obj)) : 0;
            Vector v30;
            Vector v40;
            float f50;
            Tgt *f54;
            float f58;
            if (fn_800A4160(&obj)) {
                fn_8002FD50(Controller_GetActor(self), &obj, 4, 3, 20.0f, fn_800B1724(obj), 0, 0x100, 1, 0.0f, 0, 0, 0xFF, 0xFF);
                return 1;
            }
            f50 = fn_800B1884(*Controller_GetActor(self), f28 + 0x31);
            f58 = fn_800B1884(*Controller_GetActor(self), f28 + 0x71);
            fn_800A4678(&obj, 0);
            fn_8009AD04(&obj, gameThing_GetHandle(*Controller_GetActor(self)));
            fn_8009AD58(&obj, gameThing_GetHandle(*Controller_GetActor(self)));
            f54 = (Tgt *)Controller_GetActor(self);
            Physics_SetMatrix(&obj, fn_800B1668(&obj));
            fn_80434BA4(&v30, fn_80318E84(fn_800B24ACB(&obj)));
            Vector v60;
            Vector v70;
            float f80;
            float f84;
            float f88;
            float f8c;
            f54->s5(&v60, 0);
            Vector_Sub(&v70, &v60, &v30);
            f8c = Vector_NormalizeLen(&v70);
            if (!Math_LaunchAngles(&v30, &v60, f58, 20.0f, &f84, &f88))
                return 0;
            f80 = f84;
            if (f80 < -50.0f)
                return 0;
            Vector v90;
            *fn_8042FB28F(&v90) = f80;
            fn_8042FB28F(&v90)[2] = Vector_Heading(&v70);
            fn_8042FB28F(&v90)[1] = 0.0f;
            fn_801BEBBC(&v40, lbl_80593DD0, &v90);
            fn_80435530(&v40, f58);
            if (Physics_IsKeyframed(obj) && obj.f2D8)
                fn_80393938(&obj, fn_803A20D8(lbl_8064AA80, 0, &obj, 0, obj.f2D8, 0, 0, 0.0f), 1);
            fn_800A2B3C(&obj, 1, 0, 0, 0);
            fn_8010CDCC(obj, Physics_IsKeyframed(obj) ? 0x82 : 0x83, &obj, 0, 0, 0, 0);
            Physics_SetKeyframed(obj, 0);
            fn_800B0738(&obj);
            Physics_SetVelocity(obj, &v40);
            obj.f2C &= 0x7FFFFFFF;
            obj.f2DC = fn_8043D930(fn_800B24ACB(&obj)->m());
            Physics_SetFriction(obj, 0.0f);
            obj.flags |= 0x20000;
            obj.f2E0 = Clock_GetGameMs(lbl_80593BE8) + 0x1F4;
            fn_8007FD34(&obj, Controller_GetActor(self));
            obj.s28(0);
            Vector va0;
            Vector vb0;
            Vector vc0;
            float t;
            Vector_Copy(&vc0, fn_800B1724(*Controller_GetActor(self)));
            vc0.z = 0.0f;
            Physics_GetVelocity(obj, &va0);
            va0.z = 0.0f;
            Vector_Copy(&vb0, fn_800B1724(obj));
            t = Vector_Distance(&vc0, &vb0) / (float)__ieee754_sqrt(va0.x * va0.x + va0.y * va0.y);
            t = t * 1000.0f;
            t = t + 250.0f;
            Controller_StartTimer(self, (unsigned int)t);
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}

extern "C" int fn_800D7CDC(register ActorController *self, int unused)
{
    int f0c = 0x21;
    Actor &f10 = *Controller_GetHeld(self);
    self->f18 &= ~0x1000000;
    Controller_SetFlying(self, 1);
    Controller_SetMoving(self, 1);
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    self->f10 = 0;
    fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
    self->f514 = fn_800B1884(*Controller_GetActor(self), 0xC9);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Vector v18;
    Physics_GetVelocity(*Controller_GetActor(self), &v18);
    self->fDC = v18.z;
    self->fDC = self->fDC >= -4.0f ? (self->fDC <= 16.0f ? self->fDC : 16.0f) : -4.0f;
    if (fn_800CE204(self))
        Controller_Attach(self, 0, 0);
    Controller_SaveTakeoff(self);
    self->f3A0 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x65), 0xFF, 0xFF);
    if (self->f3A0)
        self->f3A0->s56();
    self->f534 = fn_80114950(gameThing_GetHandle(*Controller_GetActor(self)), 0x34);
    fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x66), 0xFF, 0xFF);
    fn_804470BC((char *)fn_8009AF80(*Controller_GetActor(self)) + 0x104, fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x132, 0, -1.0f),
                fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x133, 0, -1.0f), 0.0f, 0.0f, 0);
    return 1;
}

extern "C" int fn_800D80B4(register ActorController *self)
{
    Vector v8;
    float f18 = 0.5f;
    Vector v20;
    float f30 = 0.0f;
    float f34 = -fn_800B1884(*Controller_GetActor(self), 0x28);
    float f38 = fn_800B1884(*Controller_GetActor(self), 0x27);
    float f3C = fn_800B1884(*Controller_GetActor(self), 0x2A);
    float f40;
    int f44 = fn_80085300(Controller_GetActor(self), fn_800B1724(*Controller_GetActor(self)), 0.7f, 10.0f, &f40);
    if (f44) {
        self->f950 = f40;
    } else {
        if (Controller_IsAI(self)) {
            Vector v48;
            fn_8014BB4C(AI_GetMover(fn_80085980(Controller_GetActor(self))), &v48);
        }
        self->f950 = -1.0f;
    }
    Physics_GetVelocity(*Controller_GetActor(self), &v20);
    float f58 = 0.0f;
    if (fn_800CC148(self, 9) || (Controller_IsAI(self) && fn_80133630())) {
        if (fn_800CC148(self, 0x10)) {
            f30 = f38;
            f58 = 1.0f;
        } else {
            f30 = 0.0f;
            f58 = 0.5f;
        }
    } else {
        f30 = f34;
        f58 = 0.0f;
    }
    self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
    if (self->f3A0) {
        self->f3A0->s17(f58, -1.0f);
        fn_80114D70(self->f534, (int)(f58 * 1000.0f));
    }
    if (Physics_IsKeyframed(*Controller_GetActor(self)))
        f30 = 0.0f;
    self->fDC = fn_800D9308(self->fDC, f30, Clock_GetGameDelta(lbl_80593BE8) * fn_800B1884(*Controller_GetActor(self), 0x40));
    self->fDC = self->fDC >= -4.0f ? (self->fDC <= 16.0f ? self->fDC : 16.0f) : -4.0f;
    v20.z = self->fDC;
    if (!Physics_IsKeyframed(*Controller_GetActor(self)))
        Physics_SetVelocity(*Controller_GetActor(self), &v20);
    return 0;
}

extern "C" int fn_800D84BC(register ActorController *self)
{
    Vector v8;
    float f18 = fn_800CC1D4(self, 0, &v8);
    Vector v20;
    int f30;
    float f34 = fn_800B1884(*Controller_GetActor(self), 0xC9);
    f30 = fn_800D80B4(self);
    if (Controller_IsTimerActive(self))
        return f30;
    Physics_GetVelocity(*Controller_GetActor(self), &v20);
    float f38 = v20.z;
    Vector v40;
    Vector v50;
    if (fn_800CC338(self))
        f18 = 0.0f;
    if (f18 < 0.1f)
        f18 = 0.0f;
    f18 = f18 >= 0.0f ? (f18 <= 1.0f ? f18 : 1.0f) : 0.0f;
    float f60 = Vector_Dot(&v8, fn_800B1750(*Controller_GetActor(self)));
    f60 = f60 > 0.0f ? f60 : 0.0f;
    v40.x = v8.x * f34 * f60 * f18;
    v40.y = v8.y * f34 * f60 * f18;
    v40.z = v20.z;
    if (f60 < 1.0f)
        Controller_TurnTo(self, &v8, fn_800B1884(*Controller_GetActor(self), 0x42), 0);
    if (!Physics_IsKeyframed(*Controller_GetActor(self)))
        Physics_SetVelocity(*Controller_GetActor(self), &v40);
    return f30;
}

extern "C" void fn_800D875C(register ActorController *self)
{
    int f8;
    int fc = -1;
    fn_800BEAC0(self, 0);
    float f10 = fn_800B1884(*Controller_GetActor(self), 0x29) * Clock_GetGameDelta(lbl_80593BE8);
    fn_800C7BEC(self);
    if (Controller_IsTimedMove(self)) {
        Controller_StepTimedMove(self);
        return;
    }
    f8 = fn_800D84BC(self);
    Tgt *f14 = Controller_GetTarget(self);
    if (!f14)
        f14 = fn_80134870(fn_80085980(Controller_GetActor(self)));
    float f18;
    int f1c;
    if (Controller_IsTimerActive(self)) {
        if (f14) {
            f18 = Vector_Distance(fn_800B1724(*f14), fn_800B1724(*Controller_GetActor(self)));
            if (f18 >= fn_800B1884(*Controller_GetActor(self), 0xD2))
                gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*f14));
        }
        fn_800BE638(self);
        return;
    }
    if (fn_800CC0BC(self, 1)) {
        f1c = fn_800E9AF8I(self, fn_800B1884(*Controller_GetActor(self), 0xE), fn_800B1884(*Controller_GetActor(self), 0xD),
                          fn_800B1884(*Controller_GetActor(self), 0x14), 0, 0);
        fc = fn_80097CE8(*Controller_GetActor(self), 0x63, 0, 30.0f, 0, 7.5f, -1.0f);
        self->b40A = 0;
        self->b409 = 0;
        self->b40B = 1;
        self->b40C = 0x15;
        self->f410 = 0xCA;
        if (fc > 0) {
            Controller_StartTimer(self, fc);
            Controller_StartTimer2(self, fc);
            self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
            if (self->f3A0) {
                self->f3A0->s54();
                self->f3A0 = 0;
            }
        } else {
            fn_800F1644(self);
        }
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        Vector v20;
        f1c = 0x27;
        if (f14) {
            f14->s5(&v20, 0);
            gameThing_FacePoint(*Controller_GetActor(self), &v20);
        }
        Physics_ZeroVelocity(*Controller_GetActor(self));
        Controller_StartAttack(self, f1c, 0);
    }
    f18 = 3.4028235e38f;
    if (f14)
        f18 = Vector_Distance(fn_800B1724(*f14), fn_800B1724(*Controller_GetActor(self)));
    if (f18 >= fn_800B1884(*Controller_GetActor(self), 0xD2)) {
        if (f18 <= fn_800B1884(*Controller_GetActor(self), 0xD4)) {
            if (fn_800CC148(self, 0xB)) {
                f1c = 4;
                Vector v20;
                float f30 = fn_800CC1D4(self, 0, &v20);
                float f34 = Vector_Dot(&v20, fn_800B17A8(*Controller_GetActor(self)));
                if (f34 < 0.0f)
                    f1c = 0x16;
                else
                    f1c = 0x17;
                unsigned int f38 = fn_80097CE8(*Controller_GetActor(self), f1c, 0, 30.0f, 0, 7.5f, -1.0f);
                Controller_StartTimer(self, f38);
                self->f10 |= 1;
            }
        }
    }
}

extern "C" int fn_800D8D00(register ActorController *self, int to)
{
    Controller_SetFlying(self, 0);
    self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
    if (self->f3A0) {
        self->f3A0->s54();
        self->f3A0 = 0;
    }
    fn_8044667C((char *)fn_8009AF80(*Controller_GetActor(self)) + 0x104, 0, 0.0f, 0.0f, 0);
    self->f950 = -1.0f;
    return 1;
}

extern "C" int fn_800D8DF8(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
        if (self->f10 & 1) {
            fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
            fn_800CC3A4(self);
            self->f10 &= ~1;
        }
        break;
    case 0x10:
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x63) {
            if (fn_800CC148(self, 1)) {
                fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
                Controller_StartTimer2(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
                Controller_StartTimer(self, (unsigned int)fn_804442BC(ch->clip, 30.0f));
            }
        } else {
            fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
        }
        break;
    case 0x4:
        if (fn_8009B04C(*Controller_GetActor(self)) == 0x63) {
            fn_800F1644(self);
            self->f3A0 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x65), 0xFF, 0xFF);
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
            Controller_StartVolume(self, 0);
        else
            Controller_StartVolume(self, 2);
        break;
    case 0x39:
        if (self->f18 & 0x1000)
            Controller_StartVolume(self, 1);
        else
            Controller_StartVolume(self, 3);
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
    default:
        return 0;
    }
    return 1;
}

extern "C" void fn_800D9250(int init, int priority)
{
    if (priority == 0xFFFF && init) {
        Float4_Init(lbl_80552BC0, 0.0f, 0.0f, 4.0f, 1.0f);
        Float4_Init(lbl_80552BD0, 0.0f, -1.0f, 1.0f, 1.0f);
    } else {
    }
}

extern "C" float fn_800D9308(register float cur, register float target, register float step)
{
    if (cur == target)
        return cur;
    float r;
    if (cur < target) {
        r = cur + step;
        if (r > target)
            r = target;
    } else {
        r = cur - step;
        if (r < target)
            r = target;
    }
    return r;
}

inline void sn_label_decl() { clear:; }

extern "C" void fn_800D9388(void)
{
    fn_800D9250(1, 65535);
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800D9388;
