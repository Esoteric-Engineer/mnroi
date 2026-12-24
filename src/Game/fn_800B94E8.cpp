// The controller, one file: constructors, state registration, per-frame code, the states, the static initializer and
// the accessors after it (docs/controller.md rows 3 and 5 to 8).

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x, y, z, w;
    Vector();
    Vector(float x, float y, float z, float w) __asm__("Float4_Init");
} __attribute__((aligned(8)));

struct Matrix {
    float m[4][4];
};

class Segment
{
public:
    Vector d[4];
    Segment() __asm__("fn_80446A74");
};

class Controller;
class ActorController;

typedef void (ActorController::*StateFn)();
typedef int (ActorController::*ChangeFn)(int state);
typedef int (ActorController::*EventFn)(void *ch, int type, int value, int extra);

struct StateEntry { // 0x54 bytes
    StateFn run; // +0x0
    StateFn update; // +0x8
    ChangeFn enter; // +0x10
    ChangeFn exit; // +0x18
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
    virtual void v10(Controller *owner);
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
    virtual void v78(int from, int to);
};

class AIInput : public Input
{
public:
    char pad5C0[0x10];
    AIInput() __asm__("fn_800FC160");
};

class PadInput : public Input
{
public:
    char pad5C0[0x330];
    PadInput() __asm__("fn_800FC0B8");
};

struct Ent {
    int f0;
};

class ActorBase : public Ent
{
public:
    char pad4[0x74];
    Matrix mat; // +0x78
    char padB8[0xE0];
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
    virtual int vB0();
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
};

class Actor : public ActorBase
{
public:
    virtual int v1D0(float t); // vptr +0x198
    void apply(const void *turn);
};

class Player : public Actor
{
public:
    char pad19C[0x240];
    Controller *controller; // +0x3DC
};

struct Handle {
    char d[0xC8];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); // +0x1B8
    virtual void s55();
    virtual void s56(); // +0x1C8
};

class Controller // 0x3B0 bytes
{
public:
    int kind;
    char pad4;
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    unsigned char state; // +0x8
    unsigned char f9;
    char padA[2];
    unsigned int fC;
    unsigned int f10;
    unsigned int f14;
    unsigned int flags; // +0x18
    char pad1C[4];
    Vector vec20;
    float f30;
    float f34;
    float f38;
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
    float fD8;
    float fDC;
    unsigned int fE0;
    Actor *actor; // +0xE4
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    Matrix mF8;
    int f138;
    float f13C;
    Vector vec140;
    Vector vec150;
    Vector vec160;
    char pad170[0x18];
    int f188;
    int f18C;
    int f190;
    int f194;
    char pad198[4];
    int f19C;
    int f1A0;
    Input *input; // +0x1A4
    char pad1A8[8];
    char f1B0[0x1E0];
    Handle *f390;
    int f394;
    int f398;
    int f39C;
    Handle *f3A0;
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
    virtual void *vB8();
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
    virtual void v130(int kind, void *a, void *b, float f, int c, int d, int e, int g);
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
    char pad3F4[4];
    float f3F8;
    int f3FC;
    char pad400[4];
    float f404;
    char f408;
    char f409;
    char f40A;
    char f40B;
    char f40C;
    char pad40D[3];
    int f410;
    float f414;
    char pad418[8];
    int f420;
    int f424;
    int f428;
    char pad42C[4];
    Vector vec430;
    Vector vec440;
    Vector vec450;
    char pad460[0x10];
    Vector heading; // +0x470
    Ent *f480;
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
    float f510;
    float f514;
    char pad518[8];
    Vector vec520;
    int f530;
    int f534;
    char pad538[8];
    Vector vec540;
    int f550;
    char pad554[4];
    unsigned int f558;
    unsigned int f55C;
    int f560;
    int f564;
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
    int fn_800BFF08(int state) __asm__("fn_800BFF08");
    void fn_800BFFC8() __asm__("fn_800BFFC8");
    int fn_800C00AC(int state) __asm__("fn_800C00AC");
    void fn_800C0F48() __asm__("fn_800C0F48");
    int fn_800C3B44(int state) __asm__("fn_800C3B44");
    int fn_800C3D9C(int state) __asm__("fn_800C3D9C");
    int fn_800C3E74(int state) __asm__("fn_800C3E74");
    int fn_800C40A8(int state) __asm__("fn_800C40A8");
    int fn_800C440C(int state) __asm__("fn_800C440C");
    int fn_800C4CA4(int state) __asm__("fn_800C4CA4");
    void fn_800C509C() __asm__("fn_800C509C");
    int fn_800C57B8(int state) __asm__("fn_800C57B8");
    void fn_800C5A84() __asm__("fn_800C5A84");
    int fn_800C5F18(int state) __asm__("fn_800C5F18");
    void fn_800C60A4() __asm__("fn_800C60A4");
    int fn_800C6FF8(int state) __asm__("fn_800C6FF8");
    void fn_800C72B0() __asm__("fn_800C72B0");
    void fn_800C753C() __asm__("fn_800C753C");
    void fn_800C76B8() __asm__("fn_800C76B8");
    void fn_800C8C8C() __asm__("fn_800C8C8C");
    int fn_800CA8F8(int state) __asm__("fn_800CA8F8");
    int fn_800CA9E8(int state) __asm__("fn_800CA9E8");
    void fn_800CAA6C() __asm__("fn_800CAA6C");
    int fn_800CB25C(int state) __asm__("fn_800CB25C");
    void fn_800CB324() __asm__("fn_800CB324");
    int fn_800CB454(int state) __asm__("fn_800CB454");
    void fn_800CB534() __asm__("fn_800CB534");
    int fn_800CB664(int state) __asm__("fn_800CB664");
    int fn_800CB6C4(int state) __asm__("fn_800CB6C4");
    void fn_800CB6F8() __asm__("fn_800CB6F8");
    int fn_800CED68(int state) __asm__("fn_800CED68");
    int fn_800CEF80(int state) __asm__("fn_800CEF80");
    void fn_800CF058() __asm__("fn_800CF058");
    int fn_800CF27C(int state) __asm__("fn_800CF27C");
    int fn_800CF378(int state) __asm__("fn_800CF378");
    void fn_800CF3CC() __asm__("fn_800CF3CC");
    int fn_800CFBDC(int state) __asm__("fn_800CFBDC");
    int fn_800CFC54(int state) __asm__("fn_800CFC54");
    void fn_800CFD2C() __asm__("fn_800CFD2C");
    int fn_800D0454(int state) __asm__("fn_800D0454");
    int fn_800D0544(int state) __asm__("fn_800D0544");
    void fn_800D05BC() __asm__("fn_800D05BC");
    int fn_800D199C(int state) __asm__("fn_800D199C");
    void fn_800D1BEC() __asm__("fn_800D1BEC");
    int fn_800D23E0(int state) __asm__("fn_800D23E0");
    int fn_800D244C(int state) __asm__("fn_800D244C");
    void fn_800D25CC() __asm__("fn_800D25CC");
    int fn_800D2C98(int state) __asm__("fn_800D2C98");
    int fn_800D2DA8(int state) __asm__("fn_800D2DA8");
    void fn_800D3DC0() __asm__("fn_800D3DC0");
    int fn_800D4870(int state) __asm__("fn_800D4870");
    int fn_800D4DCC(int state) __asm__("fn_800D4DCC");
    void fn_800D4F20() __asm__("fn_800D4F20");
    int fn_800D569C(int state) __asm__("fn_800D569C");
    int fn_800D579C(int state) __asm__("fn_800D579C");
    void fn_800D58B0() __asm__("fn_800D58B0");
    int fn_800D5BC0(int state) __asm__("fn_800D5BC0");
    void fn_800D5C54() __asm__("fn_800D5C54");
    int fn_800D6974(int state) __asm__("fn_800D6974");
    void fn_800D6AFC() __asm__("fn_800D6AFC");
    int fn_800D7370(int state) __asm__("fn_800D7370");
    void fn_800D73B0() __asm__("fn_800D73B0");
    int fn_800D7CDC(int state) __asm__("fn_800D7CDC");
    void fn_800D875C() __asm__("fn_800D875C");
    int fn_800D8D00(int state) __asm__("fn_800D8D00");
    int fn_800DA5F8(int state) __asm__("fn_800DA5F8");
    void fn_800DBF1C() __asm__("fn_800DBF1C");
    int fn_800E1570(int state) __asm__("fn_800E1570");
    void Controller_AttackContact() __asm__("Controller_AttackContact");
    int fn_800E3720(int state) __asm__("fn_800E3720");
    void fn_800E3934() __asm__("fn_800E3934");
    int fn_800E3FC8(int state) __asm__("fn_800E3FC8");
    int fn_800E4268(int state) __asm__("fn_800E4268");
    void fn_800E44DC() __asm__("fn_800E44DC");
    int fn_800E4F3C(int state) __asm__("fn_800E4F3C");
    int fn_800E50AC(int state) __asm__("fn_800E50AC");
    void fn_800E5308() __asm__("fn_800E5308");
    int fn_800E592C(int state) __asm__("fn_800E592C");
    int fn_800EA2F8(int state) __asm__("fn_800EA2F8");
    void fn_800EB3DC() __asm__("fn_800EB3DC");
    int fn_800ECD1C(int state) __asm__("fn_800ECD1C");
    void fn_800ECE1C() __asm__("fn_800ECE1C");
    int fn_800ED448(int state) __asm__("fn_800ED448");
    void fn_800ED808() __asm__("fn_800ED808");
    void fn_800EEE48() __asm__("fn_800EEE48");
    int fn_800F02E8(int state) __asm__("fn_800F02E8");
    int fn_800F0780(int state) __asm__("fn_800F0780");
    void fn_800F095C() __asm__("fn_800F095C");
    int fn_800F0A3C(int state) __asm__("fn_800F0A3C");
    int fn_800F1D8C(int state) __asm__("fn_800F1D8C");
    int fn_800F218C(int state) __asm__("fn_800F218C");
    void fn_800F21C0() __asm__("fn_800F21C0");
    int fn_800F25D8(int state) __asm__("fn_800F25D8");
    void fn_800F2780() __asm__("fn_800F2780");
    int fn_800F30E8(int state) __asm__("fn_800F30E8");
    int fn_800F3254(int state) __asm__("fn_800F3254");
    void fn_800F3384() __asm__("fn_800F3384");
    int fn_800F3AE0(int state) __asm__("fn_800F3AE0");
    int fn_800F4030(int state) __asm__("fn_800F4030");
    void fn_800F4110() __asm__("fn_800F4110");
    int fn_800F4338(int state) __asm__("fn_800F4338");
    int fn_800F66C8(int state) __asm__("fn_800F66C8");
    void fn_800F6960() __asm__("fn_800F6960");
    int fn_800F7E90(int state) __asm__("fn_800F7E90");
    int fn_800F8334(int state) __asm__("fn_800F8334");
    void fn_800F8710() __asm__("fn_800F8710");
    int fn_800F8798(int state) __asm__("fn_800F8798");
    int fn_800F8C34(int state) __asm__("fn_800F8C34");
    void fn_800F90CC() __asm__("fn_800F90CC");
    int fn_800F924C(int state) __asm__("fn_800F924C");
    int fn_800C0114(void *ch, int type, int value, int extra) __asm__("fn_800C0114");
    int fn_800C3658(void *ch, int type, int value, int extra) __asm__("fn_800C3658");
    int fn_800C5618(void *ch, int type, int value, int extra) __asm__("fn_800C5618");
    int fn_800CACCC(void *ch, int type, int value, int extra) __asm__("fn_800CACCC");
    int fn_800CF4FC(void *ch, int type, int value, int extra) __asm__("fn_800CF4FC");
    int fn_800D0020(void *ch, int type, int value, int extra) __asm__("fn_800D0020");
    int fn_800D10D0(void *ch, int type, int value, int extra) __asm__("fn_800D10D0");
    int fn_800D4970(void *ch, int type, int value, int extra) __asm__("fn_800D4970");
    int fn_800D532C(void *ch, int type, int value, int extra) __asm__("fn_800D532C");
    int fn_800D5DC8(void *ch, int type, int value, int extra) __asm__("fn_800D5DC8");
    int fn_800D73F0(void *ch, int type, int value, int extra) __asm__("fn_800D73F0");
    int fn_800D8DF8(void *ch, int type, int value, int extra) __asm__("fn_800D8DF8");
    int Controller_AttackEvent(void *ch, int type, int value, int extra) __asm__("Controller_AttackEvent");
    int Controller_BlockEvent(void *ch, int type, int value, int extra) __asm__("Controller_BlockEvent");
    int fn_800EA408(void *ch, int type, int value, int extra) __asm__("fn_800EA408");
    int fn_800EE060(void *ch, int type, int value, int extra) __asm__("fn_800EE060");
    int fn_800F257C(void *ch, int type, int value, int extra) __asm__("fn_800F257C");
    int fn_800F31BC(void *ch, int type, int value, int extra) __asm__("fn_800F31BC");
    int fn_800F3C2C(void *ch, int type, int value, int extra) __asm__("fn_800F3C2C");
    int fn_800F436C(void *ch, int type, int value, int extra) __asm__("fn_800F436C");
    int fn_800F7F88(void *ch, int type, int value, int extra) __asm__("fn_800F7F88");
    int fn_800F87CC(void *ch, int type, int value, int extra) __asm__("fn_800F87CC");
    int fn_800F97F4(void *ch, int type, int value, int extra) __asm__("fn_800F97F4");
};

struct Sector;

struct Float4 {
    float x, y, z, w;
};

struct Quat {
    float x, y, z, w;
    Quat(void *src) __asm__("fn_80436370");
};

struct Effect {
    char d[0x58];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21();
    virtual void s22(float a, float b);
};

struct EffectEntry {
    char character[0x20];
    char attachment[0x20];
    float on[2];
    float off[2];
};

struct Clip {
    char pad0[0x28];
    float f28;
};

struct Model {
    char pad0[0xB0];
    char *fB0;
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
    int pad184C;
};

struct ControllerVptr {
    char pad0[0x3AC];
    void *vptr;
};

struct GameState {
    char pad[0x760];
    int f760;
    char pad764[4];
    int f768;
};

extern GameState lbl_80552110; // the game-state object G
extern char lbl_80593BE8[]; // the clock
extern StateEntry lbl_8066A160[38];
extern char lbl_804F54B0[], lbl_804F5348[]; // Controller's and ActorController's vtables
extern int lbl_8066B818;
extern int lbl_8066B81C;
extern int lbl_8066B820;
extern int lbl_8066BA68;
extern char lbl_80593DD0[];
extern char lbl_805720C4[];
extern char lbl_80572130[];
extern char lbl_80572538[];
extern EffectEntry lbl_804CC578[8];
extern float lbl_8066BA58, lbl_8066BA5C;
extern float lbl_8066D6E0, lbl_8066D6E4, lbl_8066D6E8, lbl_8066D6EC;

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

__asm__(".section .rodata\n\t.4byte 0x6C696400\n\t.text"); // 8-aligns the claim: the tail of an "invalid" string no code reads

extern "C" {
void *memset(void *dst, int c, unsigned int n);
void __builtin_delete(void *p);
void Vector_Init(Vector *v) __asm__("__6Vector");
void Vector_Copy(void *dst, void *src);
void Vector_Normalize(void *v);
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

void *fn_80085980(void *actor);
float fn_80085A04(void *actor);
int fn_80085EEC(void *actor);
int fn_80085F7C(void *actor);
int fn_800861EC(void *actor);
void gameThing_FaceDir(Ent &actor, Vector *dir);
void Physics_ZeroVelocity(Ent &actor);
float fn_8008FDF0(void *model, int id);
int fn_80097CE8(Ent &actor, int anim, int mode, float speed, int set, float blend, float f);
Model *fn_8009AD80(Ent &actor);
void *fn_8009AE00(Ent &actor);
void fn_8009AEC8(Ent &actor, int v);
char *fn_8009AF80(Ent &actor);
Vector *fn_800B1750(Ent &actor);
int gameThing_IsProp(void *thing);
int fn_800A4130(void *thing);
int fn_800A4438(void *thing);

char *strncpy(char *dst, const char *src, unsigned n);
int fn_80442774(void *slot);
void fn_800629B4(Controller *self);
void Controller_CreateCharacterBody(Controller *self);
void *fn_80085AF0(Actor *actor);
Controller *fn_80085B1C(Actor *actor);
void *gameThing_FromHandleV(int handle) __asm__("gameThing_FromHandle");
int gameThing_GetHandleV(void *e) __asm__("gameThing_GetHandle");
int fn_800CC0BC(Controller *self, int button);
int fn_800CC148(Controller *self, int button);
float fn_800CC1D4(Controller *self, int button, void *out);
void fn_800CC278(Controller *self, int a);
unsigned int fn_800CC2B4(Controller *self);
int Controller_IsTimerActive(Controller *self);
int fn_800CC338(Controller *self);
void fn_800CC3A4(Controller *self);
void fn_800CC3CC(Controller *self);
void fn_800CC3F4(Controller *self, int ms);
int fn_800CC440(Controller *self);
unsigned int fn_800CC498(Controller *self);
unsigned int fn_800CC4E8(Controller *self);
unsigned int Controller_GetFlags(Controller *self);
void fn_800CC540(Controller *self);
void fn_800CC578(Controller *self, int a, int b);
int fn_800CC5B0(Controller *self);
Actor *Controller_GetActor(Controller *self);
int Controller_IsAI(Controller *self);
void fn_800CC684(Controller *self, Actor *actor);
int fn_800CC6AC(Controller *self);
int Controller_GetState(Controller *self);
int Controller_IsMotionEnding(Controller *self);
int Controller_IsMoving(Controller *self);
int Controller_IsTimedMove(Controller *self);
int Controller_HasSkippedToImpact(Controller *self);
int fn_800CC7CC(Controller *self);
int fn_800CC7FC(Controller *self);
int Controller_IsInvulnerable(Controller *self);
int Controller_IsRooted(Controller *self);
int Controller_IsUninterruptible(Controller *self);
int Controller_CanCancel(Controller *self);
int fn_800CC8EC(Controller *self);
int fn_800CC96C(Controller *self);
int Controller_IsBlocking(Controller *self);
int fn_800CCA08(Controller *self);
int Controller_IsFlying(Controller *self);
int Controller_IsPowered(Controller *self);
int Controller_IsPowerStanding(Controller *self);
int fn_800CCAE8(Controller *self);
int fn_800CCB38(Controller *self);
int fn_800CCB88(Controller *self);
int fn_800CCBD8(Controller *self);
int Controller_IsDown(Controller *self);
int fn_800CCCBC(Controller *self);
int fn_800CCD8C(Controller *self);
int fn_800CCE00(Controller *self);
int fn_800CCE78(Controller *self);
int fn_800CCEEC(Controller *self);
int fn_800CCF60(Controller *self);
int fn_800CCF90(Controller *self);
int fn_800CD014(Controller *self);
int fn_800CD064(Controller *self);
int fn_800CD0EC(Controller *self);
int fn_800CD0ECR(Controller &c) __asm__("fn_800CD0EC");
int fn_800CD174(Controller *self);
int fn_800CD21C(Controller *self);
int Controller_IsReplaying(Controller *self);
int fn_800CD2B8(Controller *self);
int fn_800CD2E8(Controller *self);
void Controller_SetMotionEnding(Controller *self, int on);
void Controller_SetAttacking(Controller *self, int on);
void Controller_SetMoving(Controller *self, int on);
void fn_800CD43C(Controller *self, int on);
void Controller_SetBlocking(Controller *self, int on);
void Controller_SetDown(Controller *self, int on);
void Controller_SetFlying(Controller *self, int on);
void Controller_SetPowered(Controller *self, int on);
void Controller_SetUninterruptible(Controller *self, int on);
void Controller_SetInvulnerable(Controller *self, int on);
void Controller_SetReplaying(Controller *self, int on);
void fn_800CD67C(Controller *self, int on);
void Controller_SetRooted(Controller *self, int on);
void Controller_SetSkippedToImpact(Controller *self, int on);
void fn_800CD754(Controller *self, int a);
void Controller_AllowCancel(Controller *self);
void Controller_DenyCancel(Controller *self);
int Controller_IsSuspended(Controller *self);
int fn_800CD804(Controller *self);
Controller *fn_800CD834(Controller *self);
int fn_800CD85C(Controller *self);
void fn_800CD894(Controller *self, int handle, int b);
void Controller_SetHeld(Controller *self, int handle, int b, int notify);
void *fn_800CD930(Controller *self);
int fn_800CD974(Controller *self);
Actor *Controller_GetHeld(Controller *self);
int fn_800CD9F4(Controller *self);
int Controller_IsHolding(Controller *self);
Input *fn_800CDA94(Controller *self);
void fn_800CDAC0(Controller *self, int a, int b, int c, int d);
void fn_800CDAF0(Controller *self);
void fn_800CDB10(Controller *self);
void fn_800CDB30(Controller *self);
void fn_800CDB50(Controller *self);
void fn_800CDB70(Controller *self);
void fn_800CDB90(Controller *self, int a, int b, int c);
void fn_800CDBBC(Controller *self, int a, int b);
int fn_800CDBE4(Controller *self);
void fn_800CDC10(Controller *self);
int fn_800CDC30(Controller *self);
float fn_800CDC70(Controller *self);
int fn_800CDC9C(Controller *self);
void fn_800CDCC4(Controller *self, int a);
void fn_800CDCE8(Controller *self);
int fn_800CDD08(Controller *self);
void *fn_800CDD30(Controller *self);
int fn_800CDD58(Controller *self);
void Controller_SetTimedValue(Controller *self, int a, int ms);
void Controller_RegisterState(int id, ChangeFn enter, StateFn update, StateFn run, const char *name, ChangeFn exit, EventFn events, StateFn contact);
void fn_800CDF4C(int id, int a);
void Controller_HandleEvent(ActorController *self, void *ch, int type, int value, int extra);
void *fn_800CE0FC(ActorController *self);
void fn_800CE158(ActorController *self, void *e);
int fn_800CE1B0(ActorController *self);
void fn_800CE1DC(ActorController *self, int a);
Ent *fn_800CE204(ActorController *self);
void *fn_800CE230(ActorController *self);
int fn_800CE25C(ActorController *self, int i);
int fn_800CE298(ActorController *self);
int fn_800CE2E0(ActorController *self);
void fn_800CE30C(ActorController *self);
int fn_800CE334(ActorController *self);
int fn_800CE360(ActorController *self);
void fn_800CE38C(ActorController *self);
int fn_800CE3C4(ActorController *self);
void fn_800CE3F0(ActorController *self);
void fn_800CE428(ActorController *self);
int fn_800CE45C(ActorController *self);
int fn_800CE4D0(ActorController *self);
int fn_800CE554(ActorController *self);
float fn_800CE584(ActorController *self);
void *fn_800CE5B0(ActorController *self);
Controller *fn_800CE5F4(ActorController *self);
void Controller_SetTarget(ActorController *self, Ent *target, int b);
void fn_800CA754(ActorController *self);
void fn_800D93CC(void);
void fn_800E8474(void *self);
Ent *fn_800C94C8(ActorController *self);
int fn_800F64F0(void *self, void *thing, int a);

void Vector_Set(Vector *v, float x, float y, float z);
void Vector_Sub(void *out, void *a, void *b);
float Vector_Dot(void *a, void *b);
void Matrix_FromForward(Matrix *m, Vector *v);
void Matrix_Copy(Matrix *dst, Matrix *src);
void fn_804342EC(Matrix *m, Vector *rot);
void fn_8043570C(Matrix *out, Matrix *a, Matrix *b);
void fn_80434420(Matrix *dst, void *src);
void fn_80446420(Matrix *m, Matrix *a);
int fn_804439A4(void *clock);
float fn_8043489C(int pad, int axis);
float fn_80446ACC(float x);
void *fn_80446BD8(void *p);
int fn_804323B4(void *p);
int fn_8043233C(void *p);
void fn_80446460(void *p, int a);
int fn_8044667C(void *axis, void *owner, float v, float w, int mode);
void fn_8044674C(void *p, int on);

int fn_8005287C(void);
int gameThing_IsDisabled(void *thing);
int gameThing_IsActorK(void *thing);
void *gameThing_AsActorK(void *thing);
void *gameThing_AsActor(Ent &thing);
void *gameThing_AsProp(void *thing);
float gameThing_GetHeight(Ent &actor);
int fn_800A4468(void *thing);
Sector *fn_8004DCA0(Sector *sector, void *pos);
void fn_8004E9C8(Query *q);
int fn_8004E4B4(Query *q, Vector *pos, float r, Sector *sector);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int bit);
void fn_80434D18(Query *q, void *ignore);
Ent *fn_80050568(void *actor, Query *q, float r);
void gameThing_FacePoint(Ent &actor, Vector *p);
void Physics_CreateBody(Ent &actor, int flag);
void Physics_EnableCollision(Ent &actor, void *thing);
void fn_8006D710(void *p);
void fn_800758B0(void *thing);
int fn_80085EBC(void *actor);
Clip *fn_8008FCEC(void *set, int a, int b, float f);
void fn_80096F40(void *p, float a, float b);
Actor *fn_8009B270(void *thing);
int fn_800AECF4(void *thing, Sector *sector, int flag);
void fn_800B15E0(void *thing, Matrix *m);
Matrix *fn_800B1668(Ent &actor);
void fn_800B16D8(Ent &actor, Vector *out);
Vector *fn_800B1724(Ent &actor);
Sector *fn_800B1CC8(Ent &actor);
void *fn_800B24AC(Ent &actor);
void fn_800B2590(Ent &actor, int on);
unsigned int fn_801A4B84(void *model, int kind);
void *fn_801A4E5C(void *model, int id);
int fn_801A4F78(void *model, int kind, int index, Matrix *out, Matrix *world);
int fn_801A5104(void *model, int kind, unsigned short index, Vector *out, Matrix *world);
void fn_801A57F4(void *model, int kind, int a, int b, Matrix *world, int c, int *list, int n);

int fn_800BED04(ActorController *self, int a, int b);
void fn_800C05BC(ActorController *self);
void fn_800C0784(ActorController *self);
int fn_8007F9D4(void *actor, int state);
void Ragdoll_Start(void *actor, int a, float b, int c, int d, int e);
void Ragdoll_End(void *actor);
ActorController *Actor_GetController(void *actor);
void Physics_SetGravity(Ent &actor, int a, int b);
void Controller_DropHeld(void *self, void *thing, int a, int b);
int fn_80446530(void *axis);
void fn_804464A8(void *axis);
int fn_804464DC(void *axis);
void fn_800C92C4(ActorController *self);
Actor *Controller_GetTarget(ActorController *self);
int gameThing_IsActor(void *thing);
Ent *gameThing_FromHandle(int handle);
int fn_8010D050(void *actor, int event, int bank, int a, int b, void *target, int c);
void *fn_80318EC0(void *body);
float fn_8043BA58(void *q);
void *fn_80436370(void *dst, void *src);
void fn_80436610(void *q);
float fn_804365A0(void *q);
void *fn_8044695C(void *dst, void *axis, float angle);
void *fn_804362D4(void *dst, void *v);
void fn_804469BC(void *dst, void *a, void *b);
void fn_804467B0(void *dst, void *a, void *b);
void fn_80434BA4(Vector *out, void *v);
void Float4_Init(void *v, float x, float y, float z, float w);
void fn_80436100(void *v, Matrix *m);
void fn_801BE948(Vector *v, Vector *out);
float Math_AngleDiff(float a, float b);
int fn_801A4EBC(void *model, int kind, Matrix *out, Matrix *world);
int stricmp(const char *a, const char *b);
Effect *fn_801A4190(void *model, const char *name, unsigned short start, unsigned short *index);
void fn_800869AC(void *actor, float v);
float fn_800869D4(void *actor);
float fn_800B1884(Ent &actor, int id);
int fn_8043B31C(void *p);
int fn_80085D3C(void *actor);
void HandleList_Invoke2(void *p, int a, int b);
int fn_80095B74(GameState *g);
void fn_80095B9C(GameState *g, int a, int b);
void fn_80065E10(Ent &actor, Vector *pos);
void Physics_SetVelocity(Ent &actor, Vector *vel);
int fn_8019E2CC(void *anim);
void fn_8019C3AC(void *anim, Vector *out, int noTargets);
void fn_8019C48C(void *anim, Vector *out);
void fn_8019C4D0(void *anim, Vector *out);
void fn_80434368(float *out, void *v, void *m);
void Vector_AddTo(void *dst, void *src);
void fn_80435530(Vector *v, float s);
void fn_80433FFC(Vector *v);
void fn_80435754(void *v, Matrix *m);
int Physics_GetVelocity(Ent &actor, Vector *vel);
void Vector_Cross(float *dst, void *a, void *b);
void Vector_AddScaledTo(Vector *v, float *axis, float t);
int fn_8009AFC8(Ent &actor);
int fn_8009B04C(Ent &actor);
int fn_800ACD20(Ent &actor, int id);
Handle *fn_80393D0C(Ent &actor, int id, int a, int b);
int gameThing_GetHandle(Ent &actor);
void *fn_80114950(int a, int id);
int fn_80446E8C(void *p);
int fn_80086B1C(void *actor);
void fn_8009DF60(void *actor, int v);
int fn_8008582C(void *actor);
void HandleList_Invoke(void *p, int v);
void fn_8001C258(void *actor, int enable);
Handle *fn_80393B28(Ent &actor, Handle *h);
void fn_80393798(Ent &actor, int id);
int fn_8044272C(void *slot);
int fn_80091874(void *g);
void fn_800FA7B4(void *owner);
int fn_8003FD60(int a, int b);
unsigned int Clock_GetGameDeltaMs(void *x);
void fn_800C7F98(ActorController *self, unsigned int t);
int fn_800CA3AC(ActorController *self, int state);
void fn_800CA034(ActorController *self, int v);
void fn_800C949C(ActorController *self);
void fn_8006337C(void *self);
int fn_80041AE0();
void fn_8003CEBC(void *x);
int fn_80446C04(GameState *g);
int fn_80095B24(GameState *g);
void fn_800C7AD4(ActorController *self);
int fn_8043B2C8(void *slot);
float fn_80086640(void *actor);
float fn_80086614(void *actor);
int fn_80442624(void *slot);
void Pad_Rumble(int id, float a, float b, int c, int d);
int fn_8009ABEC(void *actor);
void fn_80446F10(void *list, int type, float s);
int fn_80085F1C(void *actor);
void fn_80030930(void *a, int b, int c, int d, float f1, int e, int f, int g, int h, float f2);
void fn_800C7BEC(ActorController *self);
void Controller_StepTimedMove(ActorController *self);
void Physics_SetFriction(Ent &actor, float v);
void fn_800CA8A0(ActorController *self);
int fn_800419E8(int a);
int fn_8008618C(void *actor);
float fn_80086730(void *actor);
int fn_800CBF20(ActorController *self);
int fn_800C388C(ActorController *self, Vector *dir, Vector *out, float f, Vector *outPos);
void Controller_ThrowHeld(void *self);
int Controller_TryJump(ActorController *self, int a);
int Controller_StartAttack(void *self, int a, int b);
int fn_800DF03C(void *self, int a, int b);
int fn_800860CC(void *actor);
int fn_80084B68(void *actor, float f);
int fn_800D01A4(void *self);
int fn_800D572C(void *self);
int fn_800860FC(void *actor);
int fn_800D5FEC(void *self, int a);
int fn_800E4048(void *self);
int fn_800F0328(void *self);
int fn_800D2CF8(void *self);
Ent *fn_8008529C(void *actor);
int fn_8005ABF0(void *actor);
void Vector_SubFrom(Vector *dst, Vector *src);
float fn_80434040(Vector *v);
double __ieee754_sqrt(double x);
float fn_80085A30(void *actor);
void fn_80435578(void *p, float v);
float fn_80086DE4(void *actor);
void fn_80097EC4(Ent &actor, int anim, float f);
int fn_800A43A0(void *c);
int fn_80085FDC(void *actor);
int fn_80084A60(void *actor, float f);
void fn_80098008(Ent &actor, float f);
Vector *fn_800B17A8(Ent &actor);
void Vector_Negate(Vector *dst, Vector *src);
float fn_80086D9C(void *actor);
int fn_8008612C(void *actor);
int Controller_FindRunWall(void *self);
float fn_80086D54(void *actor);
int fn_800A4408(void *c);
void Vector_Scale(Vector *out, Vector *v, float f);
float fn_800B2670(Ent &actor);
void Vector_AddScaled(Vector *out, void *a, Vector *b, float s);
int fn_80171F8C(void);
int fn_80048EBC(void *a, Vector *v, int b, int c, int d, float f, int e);
int fn_8008543C(Actor *actor, Segment *seg, Vector *pos, int flags, float f, void *outPos, float *out);
void fn_80438928(Segment *s, Vector *a, Vector *b, float f);
int fn_80097C4C(Ent &actor, unsigned short n);
void Controller_Attach(ActorController *self, Ent *thing, int owner);
void *fn_80085928(void *actor);
float Vector_NormalizeLen(Vector *v);
void Controller_SaveTakeoff(ActorController *self);
int fn_80085300(void *actor, Vector *pos, float a, float b, float *out);
int Physics_IsLocked(void);
void Physics_SetPosition(Ent &actor, Vector *pos);
void fn_800B1694(Ent &actor, Vector *pos);
void Controller_Land(ActorController *self, float z);
extern int lbl_8066BA6C;
void fn_800C7C8C(ActorController *self, float f, int a);
void fn_80061CFC(void *actor);
int fn_800CF584(void *self, Vector *v);
void Controller_StartWallflip(void *self, Vector *v, int mode);
int Controller_TryAirThrow(void *self, int v);
int fn_8008606C(void *actor);
int Controller_TryJumpAttack(void *self, int v);
int fn_8006348C(void *p, int a);
extern Vector lbl_80593DF0;
extern char lbl_8064AA80[];
void fn_800A2F94(void *a, void *b, int c, int d, float e, Vector *f, Vector *g, float h, int i);
float fn_8002FD50(void *self, void *src, int kind, int type, float dmg, int p20, int p24, unsigned int flags, int p2C,
                  float f30, int *blocked, int pBC, int pC0, int pC4);
void fn_80444F20(void *self, int a, int b, Vector *c, float f, Sector *d, int e, int g, int h, unsigned char flag);
void fn_803A0B74(void *table, int a, int b, void *c, Vector *d, void *e);
unsigned int fn_80086EDC(void *e);
int fn_8010CDCC(Ent &actor, int event, void *target, int a3, int a4, int a5, int a6);
extern void *lbl_8066C6C8;
float fn_80433D20(void *record, int id, int slot);
float Clock_GetRealDelta(char *globals);
void fn_80446C30(void *p, float v);
void fn_80446D88(void *p, float v);
void fn_80446D28(void *p, float v);
void fn_80446DE8(void *p, float v);
void fn_800396A8(void *p, int flags, float f);
void fn_8003C69C(void *p);
Vector *fn_80430F74(void *body);
void fn_80446C58(void *p, float v);
void fn_80446CD4(void *p, float v);
void fn_80446C80(void *p, float v);
void fn_8003B268(void *p);
void fn_800347D4(void *p, int a, int b);
int fn_80446EB8(void *p);
Vector *fn_80446EE4(void *p);
void fn_800C9108(ActorController *self);
float fn_804340B8(Vector *out, Vector *v);
int fn_800B13A8(Ent &actor);
int Physics_IsKeyframed(Ent &actor);
int fn_800B1D78(Ent *thing);
void fn_800A3CC8(Ent *thing, void *actor, int owner);
int fn_80426AB0(void *g);
void *fn_8043289C(void *g);
int fn_80433D70(void *record, int id, int slot);
void fn_8003DBF0(void *p, int a, float f, int b);
void fn_8003D9C4(void *p, float f, float g, int a, int b, int c);
int fn_80434C2CT(Slot *s) __asm__("fn_80434C2C");
int fn_800F5CC8(void *self, void *c, int a);
int fn_8008572C(void *a, void *b);
void *fn_80318E84(void *p);
void gameThing_FaceAway(Ent &actor, Vector *v);
int fn_800980C4(Ent &actor, int motion, Vector *out, int b);
void Vector_Add(Vector *out, Vector *a, Vector *b);
extern Vector lbl_80593DE0;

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

Controller *Controller_Init(register Controller *self)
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

ActorController *ActorController_Init(register ActorController *self, Actor *actor)
{
    Controller_Init(self);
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
    Controller_SetTarget(self, 0, 1);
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
    if (Controller_IsAI(self)) {
        fn_801336A0(a, fn_80085980(Controller_GetActor(self)), b, c);
    }
}

int Controller_TurnTo(register ActorController *self, Vector *dir, float rate, int unused)
{
    float from;
    float to;
    float angle;
    float turn;
    Vector out;
    Vector want;

    Vector_Copy(&want, dir);
    want.z = 0.0f;
    Vector_Normalize(&want);
    if (self->flags & 0x1000000) {
        from = Vector_Heading(&self->heading);
    } else {
        from = Vector_Heading(fn_800B1750(*Controller_GetActor(self)));
    }
    to = Vector_Heading(&want);
    angle = to - from;
    angle = Math_WrapAngle180(angle);
    turn = __builtin_fabsf(angle) * 0.011111111f;
    turn = turn >= 0.4f ? (turn <= 1.0f ? turn : 1.0f) : 0.4f;
    turn *= fn_80085A04(Controller_GetActor(self)) * rate * Clock_GetGameDelta(lbl_80593BE8);
    angle = angle >= -turn ? (angle <= turn ? angle : turn) : -turn;
    if (angle != 0.0f) {
        Vector_RotateZ(&out, fn_800B1750(*Controller_GetActor(self)), angle);
        gameThing_FaceDir(*Controller_GetActor(self), &out);
        if (self->flags & 0x1000000) {
            Vector_RotateZ(&self->heading, &self->heading, angle);
        }
    }
    if (Controller_GetState(self) == 0x17) {
        float lean = fn_8043B3B0(lbl_80593BE8) * angle / rate;

        if (__builtin_fabsf(lean) < 0.1f) {
            lean = 0.0f;
        } else if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self))) {
            lean = 0.0f;
        }
        fn_8044655C(fn_8009AF80(*Controller_GetActor(self)) + 0x104, lean, fn_8008FDF0(fn_8009AE00(*Controller_GetActor(self)), 0x132));
    }
    return __builtin_fabsf(angle) > 0.01f;
}

__asm__(".section .rodata\n\t.float 0.0\n\t.long 0x3C360B61\n\t.float 0.25\n\t.float 1.0\n\t.float 0.0\n\t.long 0x3C360B61\n\t.float 0.25\n\t.float 1.0\n\t.text"); // 0x8048C33C-0x8048C35C, no code loads them

int Controller_Suspend(register ActorController *self)
{
    if (Controller_IsSuspended(self)) {
        return 0;
    }
    if (fn_8009AD80(*Controller_GetActor(self))) {
        fn_80446784(fn_8009AD80(*Controller_GetActor(self)));
    }
    self->flags |= 0x10000;
    if (Controller_GetActor(self)->v1D0(0.15f)) {
        Physics_ZeroVelocity(*Controller_GetActor(self));
        if (!fn_80085EEC(Controller_GetActor(self))) {
            if (fn_800861EC(Controller_GetActor(self))) {
                self->v30(0x25);
            } else {
                self->v30(2);
            }
        }
        fn_8009AEC8(*Controller_GetActor(self), 0);
    }
    return 1;
}

void Controller_Resume(register ActorController *self)
{
    self->flags &= ~0x10000;
    if (Controller_GetState(self) == 0x17 || (fn_80085F7C(Controller_GetActor(self)) && fn_800CC148(self, 9) && !Controller_GetActor(self)->v1D0(0.15f))) {
        Ent *target = (Ent *)Controller_GetHeld(self);

        if (target && gameThing_IsProp(target)) {
            if (fn_800A4130(target)) {
                fn_80097CE8(*Controller_GetActor(self), 0xF6, 1, 30.0f, 0, 7.5f, -1.0f);
            } else if (fn_800A4438(target)) {
                fn_80097CE8(*Controller_GetActor(self), 0xDE, 1, 30.0f, 0, 7.5f, -1.0f);
            } else {
                fn_80097CE8(*Controller_GetActor(self), 0xDB, 1, 30.0f, 0, 7.5f, -1.0f);
            }
        } else {
            fn_80097CE8(*Controller_GetActor(self), 0x1E, 1, 30.0f, 0, 7.5f, -1.0f);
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
    if (fn_80085EEC(Controller_GetActor(self)) != 0) {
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

int fn_800BA628(register ActorController *self)
{
    if (lbl_8066B81C > 0) {
        if (fn_800BA4D8(self)) {
            return 1;
        } else {
            return 1;
        }
    }
    if (self->flags & 0x10000) {
        self->v128();
    }
    return 0;
}

int fn_800BA6D0(register ActorController *self)
{
    if (lbl_8066B818 > 0 || !fn_8005287C()) {
        return 1;
    }
    return 0;
}

void fn_800BA730(register ActorController *self)
{
    if (!fn_800CD9F4(self)) {
        return;
    }
    Actor *target = Controller_GetHeld(self);
    if (!target || gameThing_IsDisabled(target)) {
        if (target) {
            Physics_EnableCollision(*Controller_GetActor(self), target);
        }
        self->fF0 = 0;
        return;
    }
    if (self->fF4) {
        if (!fn_80085EBC(gameThing_AsActor(*(Ent *)target))) {
            self->fF0 = 0;
            return;
        }
        return;
    }
    if (fn_800CD804(self)) {
        return;
    }
    if (!gameThing_IsActorK(target)) {
        return;
    }
    void *held = gameThing_AsActorK(target);
    if (fn_8009B270(held) != Controller_GetActor(self)) {
        return;
    }
    if (!Controller_IsAI(self) && gameThing_IsProp(held) && fn_800A4468(gameThing_AsProp(held))) {
        fn_8044674C(fn_8009AD80(*(Ent *)held), 1);
    }
    Matrix hand;
    fn_8042D7B0(&hand);
    fn_801A4F78(fn_8009AD80(*Controller_GetActor(self)), 8, 2, &hand, fn_800B1668(*Controller_GetActor(self)));
    Model *model = fn_8009AD80(*(Ent *)held);
    void *grip = fn_801A4E5C(model, self->f138);
    Matrix out;
    fn_8042D7B0(&out);
    if (!grip) {
        Vector fwd;
        Vector_RotateZ(&fwd, (Vector *)hand.m[1], self->f13C);
        Matrix_FromForward(&out, &fwd);
        Vector_Copy(out.m[3], hand.m[3]);
    } else {
        if (gameThing_IsProp(held) && fn_800A4130(gameThing_AsProp(held))) {
            Matrix_Copy(&out, &hand);
        } else {
            Vector rot;
            Vector_Set(&rot, 0.0f, 0.0f, self->f13C);
            Matrix turn;
            fn_8042D7B0(&turn);
            fn_804342EC(&turn, &rot);
            fn_8043570C(&out, &hand, &turn);
        }
        Matrix inv;
        fn_8042D7B0(&inv);
        fn_80434420(&inv, grip);
        fn_80446420(&out, &inv);
    }
    fn_800B15E0(held, &out);
    Sector *sector = fn_8004DCA0(fn_800B1CC8(*Controller_GetActor(self)), out.m[3]);
    if (sector) {
        fn_800AECF4(held, sector, 0);
    }
    fn_800758B0(held);
}

void fn_800BAB18(register ActorController *self)
{
    fn_800BA730(self);
}

void fn_800BAB50(register Controller *self)
{
}

void fn_800BAB70(register Controller *self)
{
    if (!self->input) {
        if (Controller_IsAI(self)) {
            self->input = new AIInput;
        } else {
            self->input = new PadInput;
        }
        self->input->v10(self);
    }
    self->input->v28();
}

void fn_800BAC68(register Controller *self)
{
    self->v30(0);
    if (self->input) {
        self->input->v30();
        self->input->v18();
    }
    fn_8006D710(self->f1B0);
}

void fn_800BAD48(register Controller *self, int a, int b, int c, float d, int e, int f, int g, float h)
{
}

void fn_800BAD88(register Controller *self, int a, int b, int c, float d, int e, int f, int g, int h)
{
}

void fn_800BADC8(register Controller *self)
{
}

void fn_800BADE8(register Controller *self, Vector *out, unsigned int index)
{
    if (index >= fn_801A4B84(fn_8009AD80(*Controller_GetActor(self)), 0xE) || !fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0xE, index, out, fn_800B1668(*Controller_GetActor(self)))) {
        Vector_Copy(out, fn_800B1724(*Controller_GetActor(self)));
        if (!Controller_IsDown(self)) {
            out->z += gameThing_GetHeight(*Controller_GetActor(self)) * 0.5f;
        }
    }
}

void fn_800BAF24(register Controller *self, int a, int b)
{
    fn_801A57F4(fn_8009AD80(*Controller_GetActor(self)), 0xE, a, b, fn_800B1668(*Controller_GetActor(self)), 0, 0, 0);
}

void fn_800BAFB0(register Controller *self, int a, int *out)
{
    *out = a;
}

void fn_800BAFE4(register Controller *self)
{
    Physics_CreateBody(*Controller_GetActor(self), 0);
}

void fn_800BB02C(register Controller *self, int on)
{
    fn_800B2590(*Controller_GetActor(self), on);
}

float fn_800BB078(register ActorController *self)
{
    float v = 0.0f;

    if (!fn_804439A4(lbl_80593BE8)) {
        v = -fn_8043489C(1, 0);
    }
    if (fn_80446BD8(fn_800CE5B0(self)) && fn_804323B4(fn_80446BD8(fn_800CE5B0(self)))) {
        v = -v;
    }
    v = fn_80446ACC(v);
    return v;
}

float fn_800BB158(register ActorController *self)
{
    float v = 0.0f;

    if (!fn_804439A4(lbl_80593BE8)) {
        v = -fn_8043489C(1, 1);
    }
    if (fn_80446BD8(fn_800CE5B0(self)) && fn_8043233C(fn_80446BD8(fn_800CE5B0(self)))) {
        v = -v;
    }
    v = fn_80446ACC(v);
    return v;
}

void *fn_800BB238(register Controller *self)
{
    return fn_800B24AC(*Controller_GetActor(self));
}

void fn_800BB288(register Controller *self, float a)
{
}

void fn_800BB2AC(register Controller *self, float a)
{
}

void Controller_RegisterStates(void)
{
    Controller_RegisterState(0x0, 0, 0, 0, "Invalid", 0, 0, 0);
    Controller_RegisterState(0x1, &ActorController::fn_800BFF08, &ActorController::fn_800BFFC8, &ActorController::fn_800C72B0, "Dead", &ActorController::fn_800C00AC, &ActorController::fn_800C0114, 0);
    Controller_RegisterState(0x2, &ActorController::fn_800C40A8, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Stand", &ActorController::fn_800C440C, &ActorController::fn_800C3658, 0);
    Controller_RegisterState(0x3, &ActorController::fn_800C3E74, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Walk", 0, 0, &ActorController::fn_800C8C8C);
    Controller_RegisterState(0x4, &ActorController::fn_800C3B44, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Run", &ActorController::fn_800C3D9C, 0, &ActorController::fn_800C8C8C);
    Controller_RegisterState(0x7, &ActorController::fn_800C4CA4, &ActorController::fn_800C509C, &ActorController::fn_800C72B0, "Jump", &ActorController::fn_800C57B8, &ActorController::fn_800C5618, 0);
    Controller_RegisterState(0x5, &ActorController::fn_800C6FF8, &ActorController::fn_800C5A84, &ActorController::fn_800C72B0, "Fall", 0, 0, 0);
    Controller_RegisterState(0x6, &ActorController::fn_800C5F18, &ActorController::fn_800C60A4, &ActorController::fn_800C72B0, "Flail", 0, 0, 0);
    Controller_RegisterState(0x8, &ActorController::fn_800D0454, &ActorController::fn_800D05BC, &ActorController::fn_800C753C, "WallClimb", &ActorController::fn_800D0544, &ActorController::fn_800D10D0, 0);
    Controller_RegisterState(0x9, &ActorController::fn_800CED68, &ActorController::fn_800CF058, &ActorController::fn_800C76B8, "LedgeHang", &ActorController::fn_800CEF80, &ActorController::fn_800CF4FC, 0);
    Controller_RegisterState(0xA, &ActorController::fn_800CF27C, &ActorController::fn_800CF3CC, &ActorController::fn_800C72B0, "PullUp", &ActorController::fn_800CF378, 0, 0);
    Controller_RegisterState(0x17, &ActorController::fn_800D2DA8, &ActorController::fn_800D3DC0, &ActorController::fn_800C72B0, "Flying", &ActorController::fn_800D4870, &ActorController::fn_800D4970, 0);
    Controller_RegisterState(0x19, &ActorController::fn_800D199C, &ActorController::fn_800D1BEC, &ActorController::fn_800C753C, "WallRunHoriz", &ActorController::fn_800D23E0, 0, 0);
    Controller_RegisterState(0x1A, &ActorController::fn_800D244C, &ActorController::fn_800D25CC, &ActorController::fn_800C753C, "WallRunVert", &ActorController::fn_800D2C98, 0, 0);
    Controller_RegisterState(0x1B, &ActorController::fn_800CFBDC, &ActorController::fn_800CFD2C, &ActorController::fn_800C753C, "Wallflip", &ActorController::fn_800CFC54, &ActorController::fn_800D0020, 0);
    Controller_RegisterState(0xB, &ActorController::fn_800DA5F8, &ActorController::fn_800DBF1C, &ActorController::fn_800C72B0, "Melee", &ActorController::fn_800E1570, &ActorController::Controller_AttackEvent, &ActorController::Controller_AttackContact);
    Controller_RegisterState(0x11, &ActorController::fn_800E3720, &ActorController::fn_800E3934, &ActorController::fn_800C72B0, "DiveAttack", &ActorController::fn_800E3FC8, &ActorController::Controller_AttackEvent, &ActorController::Controller_AttackContact);
    Controller_RegisterState(0x15, &ActorController::fn_800E4268, &ActorController::fn_800E44DC, &ActorController::fn_800C72B0, "Block", &ActorController::fn_800E4F3C, &ActorController::Controller_BlockEvent, 0);
    Controller_RegisterState(0x16, &ActorController::fn_800E50AC, &ActorController::fn_800E5308, &ActorController::fn_800C72B0, "SuperBlock", &ActorController::fn_800E592C, &ActorController::Controller_BlockEvent, 0);
    Controller_RegisterState(0x18, &ActorController::fn_800F0780, &ActorController::fn_800F095C, &ActorController::fn_800C72B0, "Ranged", &ActorController::fn_800F0A3C, &ActorController::Controller_AttackEvent, 0);
    Controller_RegisterState(0xC, &ActorController::fn_800EA2F8, &ActorController::fn_800EB3DC, &ActorController::fn_800C72B0, "HitReaction", &ActorController::fn_800ECD1C, &ActorController::fn_800EA408, &ActorController::fn_800ECE1C);
    Controller_RegisterState(0xD, &ActorController::fn_800ED448, &ActorController::fn_800ED808, &ActorController::fn_800C72B0, "HugeReaction", &ActorController::fn_800F02E8, &ActorController::fn_800EE060, &ActorController::fn_800EEE48);
    Controller_RegisterState(0xE, &ActorController::fn_800F1D8C, &ActorController::fn_800F21C0, &ActorController::fn_800C72B0, "Strafe", &ActorController::fn_800F218C, &ActorController::fn_800F257C, 0);
    Controller_RegisterState(0xF, &ActorController::fn_800F25D8, &ActorController::fn_800F2780, &ActorController::fn_800C72B0, "Prone", &ActorController::fn_800F30E8, &ActorController::fn_800F31BC, 0);
    Controller_RegisterState(0x1C, &ActorController::fn_800F3254, &ActorController::fn_800F3384, &ActorController::fn_800C72B0, "Dodge", &ActorController::fn_800F3AE0, &ActorController::fn_800F3C2C, 0);
    Controller_RegisterState(0x1D, &ActorController::fn_800F4030, &ActorController::fn_800F4110, &ActorController::fn_800C72B0, "Prone", &ActorController::fn_800F4338, &ActorController::fn_800F436C, 0);
    Controller_RegisterState(0x13, &ActorController::fn_800F66C8, &ActorController::fn_800F6960, &ActorController::fn_800C72B0, "PickUpObject", &ActorController::fn_800F7E90, &ActorController::fn_800F7F88, 0);
    Controller_RegisterState(0x14, &ActorController::fn_800F8334, &ActorController::fn_800F8710, &ActorController::fn_800C72B0, "MoveToPickUp", &ActorController::fn_800F8798, &ActorController::fn_800F87CC, 0);
    Controller_RegisterState(0x12, &ActorController::fn_800F8C34, &ActorController::fn_800F90CC, &ActorController::fn_800C72B0, "ThrowObject", &ActorController::fn_800F924C, &ActorController::fn_800F97F4, 0);
    Controller_RegisterState(0x1E, &ActorController::fn_800D4DCC, &ActorController::fn_800D4F20, &ActorController::fn_800C72B0, "Swing", &ActorController::fn_800D569C, &ActorController::fn_800D532C, &ActorController::fn_800D5C54);
    Controller_RegisterState(0x21, &ActorController::fn_800D579C, &ActorController::fn_800D58B0, &ActorController::fn_800C72B0, "Zipline", &ActorController::fn_800D5BC0, &ActorController::fn_800D5DC8, &ActorController::fn_800D5C54);
    Controller_RegisterState(0x22, &ActorController::fn_800D6974, &ActorController::fn_800D6AFC, &ActorController::fn_800C72B0, "WirePickup", &ActorController::fn_800D7370, &ActorController::fn_800D73F0, &ActorController::fn_800D73B0);
    Controller_RegisterState(0x23, &ActorController::fn_800CA8F8, &ActorController::fn_800CAA6C, &ActorController::fn_800C72B0, "Replay", &ActorController::fn_800CA9E8, &ActorController::fn_800CACCC, 0);
    Controller_RegisterState(0x1F, &ActorController::fn_800CB25C, &ActorController::fn_800CB324, &ActorController::fn_800C72B0, "Animtest", 0, 0, &ActorController::fn_800C8C8C);
    Controller_RegisterState(0x20, &ActorController::fn_800CB454, &ActorController::fn_800CB534, &ActorController::fn_800C72B0, "Animscrub", 0, 0, &ActorController::fn_800C8C8C);
    Controller_RegisterState(0x24, &ActorController::fn_800CB664, &ActorController::fn_800CB6F8, &ActorController::fn_800C72B0, "PlayAnim", &ActorController::fn_800CB6C4, 0, 0);
    Controller_RegisterState(0x25, &ActorController::fn_800D7CDC, &ActorController::fn_800D875C, &ActorController::fn_800C72B0, "Hover", &ActorController::fn_800D8D00, &ActorController::fn_800D8DF8, 0);
    fn_800CDF4C(0x1, 2);
    fn_800CDF4C(0x2, 2);
    fn_800CDF4C(0x3, 2);
    fn_800CDF4C(0x4, 2);
    fn_800CDF4C(0xB, 2);
    fn_800CDF4C(0x15, 2);
    fn_800CDF4C(0x16, 2);
    fn_800CDF4C(0x18, 2);
    fn_800CDF4C(0xC, 2);
    fn_800CDF4C(0xD, 2);
    fn_800CDF4C(0xF, 2);
    fn_800CDF4C(0x1C, 2);
    fn_800CDF4C(0x1D, 2);
    fn_800CDF4C(0x13, 2);
    fn_800CDF4C(0x14, 2);
    fn_800CDF4C(0x12, 2);
    fn_800CDF4C(0x22, 2);
    fn_800CDF4C(0x12, 2);
    fn_800CDF4C(0x23, 2);
    fn_800CDF4C(0xE, 2);
}

void fn_800BCF64(register ActorController *self)
{
    fn_800BAB70(self);
    self->fB8 = 0;
    self->fBC = 0;
    self->fD8 = -999999.0f;
    self->fDC = 0.0f;
    self->fD4 = 0;
    self->fC0 = 0;
    self->fC8 = 0;
    self->fC4 = 0;
    self->f3FC = 0;
    self->f404 = 1.0f;
    self->f3F8 = 1.0f;
    self->f408 = 0;
    self->f409 = 0;
    self->f40A = 0;
    self->f40B = 1;
    self->f40C = 0x15;
    self->f410 = 0xD3;
    self->f414 = 0.0f;
    Controller_SetPowered(self, 0);
    Controller_SetTarget(self, 0, 1);
    self->f480 = 0;
    self->state = 3;
    if (fn_800CE5B0(self)) {
        fn_80096F40(fn_800CE5B0(self), 1.0f, 0.0f);
    }
    fn_800CC278(self, 0);
    if (fn_800CE5B0(self) && fn_800CE5F4(self)) {
        fn_80446460(fn_800CE5F4(self)->f3A0, 1);
    }
    fn_8009AEC8(*Controller_GetActor(self), 0);
    fn_80097CE8(*Controller_GetActor(self), 1, 1, 30.0f, 0, 7.5f, -1.0f);
    Controller_SetMoving(self, 0);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    fn_800B9C28(self);
    char *anim = fn_8009AF80(*Controller_GetActor(self));
    void *set = fn_8009AE00(*Controller_GetActor(self));
    Clip *clip = fn_8008FCEC(set, 0x137, 0, -1.0f);
    if (clip) {
        self->flags &= ~0x1000;
        fn_8044667C(anim + 0xCC, clip, 1.0f, 30.0f / clip->f28, 1);
    }
    self->f390 = 0;
    self->f398 = 0;
    self->f39C = 0;
    self->f3A0 = 0;
    self->f3A4 = 0;
    self->f3A8 = 0;
}

void fn_800BD278(register Controller *self)
{
}

void fn_800BD298(register ActorController *self)
{
    fn_800BAC68(self);
}

inline void sn_label_decl() { clear:; }

void Controller_StartTimer(register ActorController *self, unsigned int ms)
{
    self->fB8 = Clock_GetGameMs(lbl_80593BE8) + (unsigned int)((float)ms / fn_80085A04(Controller_GetActor(self)));
}

void Controller_StartTimer2(register ActorController *self, unsigned int ms)
{
    self->fBC = Clock_GetGameMs(lbl_80593BE8) + (unsigned int)((float)ms / fn_80085A04(Controller_GetActor(self)));
}

int fn_800BD480(register ActorController *self)
{
    Ent *target;
    Vector v;

    target = fn_800C94C8(self);
    if (!target) {
        return 0;
    }
    if (!gameThing_IsActorK(target)) {
        return 0;
    }
    return fn_800F64F0(self, gameThing_AsActorK(target), 0);
}

int fn_800BD52C(register ActorController *self)
{
    Query q;
    fn_8004E9C8(&q);
    Ent *found = 0;
    Vector pos;
    if (!Controller_GetActor(self) || !fn_800B1CC8(*Controller_GetActor(self))) {
        return 0;
    }
    if (Controller_IsHolding(self)) {
        return 0;
    }
    fn_800B16D8(*Controller_GetActor(self), &pos);
    pos.z += gameThing_GetHeight(*Controller_GetActor(self)) / 2.0f;
    fn_80434C88(&q);
    fn_80434CDC(&q, 2);
    fn_80434CDC(&q, 8);
    fn_80434D18(&q, Controller_GetActor(self));
    if (!fn_8004E4B4(&q, &pos, 8.5f, fn_800B1CC8(*Controller_GetActor(self)))) {
        return 0;
    }
    found = fn_80050568(gameThing_AsActor(*Controller_GetActor(self)), &q, 8.0f);
    if (found) {
        if (!gameThing_IsProp(found)) {
            return 0;
        }
        Vector dir;
        Vector from;
        Vector to;
        Vector_Copy(&from, fn_800B1724(*Controller_GetActor(self)));
        Vector_Copy(&to, fn_800B1724(*found));
        from.z = 0.0f;
        to.z = 0.0f;
        Vector_Sub(&dir, &from, &to);
        Vector_Normalize(&dir);
        if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &dir) > 0.0f) {
            return 0;
        }
        fn_800CE158(self, found);
        gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*found));
        self->flags |= 0x8000000;
        self->v30(0x22);
        return 1;
    }
    return 0;
}

int Controller_DefaultEvent(register ActorController *self, void *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x12:
        self->flags |= 0x4000;
        break;
    case 0x51:
        if (value) {
            self->flags |= 0x80000;
        } else {
            self->flags &= ~0x80000;
        }
        break;
    default:
        return 0;
    }
    return 1;
}

int Controller_ChangeState(register ActorController *self, int state)
{
    if (lbl_8066A160[self->state].exit) {
        if (!(self->*lbl_8066A160[self->state].exit)(state)) {
            return 0;
        }
    }
    if (self->input) {
        self->input->v78(self->state, state);
    }
    fn_800C92C4(self);
    if (fn_80446530(fn_8009AF80(*Controller_GetActor(self)) + 0xCC)) {
        fn_804464A8(fn_8009AF80(*Controller_GetActor(self)) + 0xCC);
    }
    if (fn_800CA3AC(self, self->state) && !fn_800CA3AC(self, state)) {
        Controller_SetTarget(self, 0, 1);
    }
    if (lbl_8066A160[state].enter) {
        if (!(self->*lbl_8066A160[state].enter)(state)) {
            if (lbl_8066A160[self->state].enter) {
                (self->*lbl_8066A160[self->state].enter)(self->state);
            }
            return 0;
        }
    }
    fn_8007F9D4(Controller_GetActor(self), state);
    self->state = state;
    self->f14 = lbl_8066A160[state].f50;
    self->fC = Clock_GetGameMs(lbl_80593BE8);
    self->f4EC = 0;
    return 1;
}

void fn_800BDDC8(register ActorController *self, int state)
{
    self->state = state;
    self->fC = Clock_GetGameMs(lbl_80593BE8);
    self->f14 = lbl_8066A160[state].f50;
    fn_800C92C4(self);
}

void fn_800BDE44(register ActorController *self)
{
    Vector step;
    Vector pos;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    fn_80434368(&pos.x, &step, &Controller_GetActor(self)->mat);
    Vector_AddTo(&pos, fn_800B1724(*Controller_GetActor(self)));
    fn_80065E10(*Controller_GetActor(self), &pos);
}

void fn_800BDF20(register ActorController *self)
{
    Vector step;
    Vector vel;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    fn_80434368(&vel.x, &step, fn_800B1668(*Controller_GetActor(self)));
    fn_80435530(&vel, fn_8043B3B0(lbl_80593BE8));
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void fn_800BDFFC(register ActorController *self)
{
    Vector step;
    Vector turn;
    Vector vel;
    Vector rot;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    fn_8019C48C(fn_8009AF80(*Controller_GetActor(self)), &turn);
    fn_8019C4D0(fn_8009AF80(*Controller_GetActor(self)), &rot);
    if (fn_8019E2CC(fn_8009AF80(*Controller_GetActor(self))))
        return;
    if (turn.z != 0.0f)
        ((Actor *)fn_800B1668(*Controller_GetActor(self)))->apply(&turn);
    if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f) {
        Matrix m;
        fn_8042D7B0(&m);
        fn_80433FFC(&rot);
        fn_804342EC(&m, &rot);
        fn_80435754(&step, &m);
    }
    fn_80434368(&vel.x, &step, fn_800B1668(*Controller_GetActor(self)));
    fn_80435530(&vel, fn_8043B3B0(lbl_80593BE8));
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void fn_800BE228(register ActorController *self)
{
    Vector turn;
    Vector rot;
    fn_8019C48C(fn_8009AF80(*Controller_GetActor(self)), &turn);
    fn_8019C4D0(fn_8009AF80(*Controller_GetActor(self)), &rot);
    if (turn.z != 0.0f)
        ((Actor *)fn_800B1668(*Controller_GetActor(self)))->apply(&turn);
}

__asm__(".section .rodata\n\t.float 0.0\n\t.text"); // no code loads it

void fn_800BE2F8(register ActorController *self, Vector *up)
{
    Vector step;
    Vector turn;
    Vector vel;
    Vector rot;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    fn_8019C48C(fn_8009AF80(*Controller_GetActor(self)), &turn);
    fn_8019C4D0(fn_8009AF80(*Controller_GetActor(self)), &rot);
    if (turn.z != 0.0f)
        ((Actor *)fn_800B1668(*Controller_GetActor(self)))->apply(&turn);
    if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f) {
        Matrix m;
        fn_8042D7B0(&m);
        fn_80433FFC(&rot);
        fn_804342EC(&m, &rot);
        fn_80435754(&step, &m);
    }
    Vector cur;
    Physics_GetVelocity(*Controller_GetActor(self), &cur);
    fn_80434368(&vel.x, &step.x, fn_800B1668(*Controller_GetActor(self)));
    fn_80435530(&vel, fn_8043B3B0(lbl_80593BE8));
    vel.z = 0.0f;
    Matrix basis;
    fn_8042D7B0(&basis);
    Matrix_Identity(&basis);
    Vector_Copy(basis.m[2], up);
    Vector_Cross(basis.m[0], lbl_80593DD0, up);
    Vector_Normalize(basis.m[0]);
    Vector_Cross(basis.m[1], basis.m[2], basis.m[0]);
    Vector_Normalize(basis.m[1]);
    fn_80435754(&vel, &basis);
    float t = Vector_Dot(&cur, basis.m[2]);
    t = t < 1.0f ? t : 1.0f;
    Vector_AddScaledTo(&vel, basis.m[2], t);
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void fn_800BE638(register ActorController *self)
{
    Vector cur;
    Vector step;
    Vector vel;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    Physics_GetVelocity(*Controller_GetActor(self), &cur);
    fn_80434368(&vel.x, &step.x, &Controller_GetActor(self)->mat);
    fn_80435530(&vel, fn_8043B3B0(lbl_80593BE8));
    vel.z = cur.z;
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void fn_800BE740(register ActorController *self)
{
    Vector vel;
    Vector step;
    fn_8019C3AC(fn_8009AF80(*Controller_GetActor(self)), &step, 0);
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    vel.z = step.z * fn_8043B3B0(lbl_80593BE8);
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void fn_800BE804(register ActorController *self, int a, int on)
{
    if (on)
        fn_80095B9C(&lbl_80552110, 2, a);
    else
        fn_80095B9C(&lbl_80552110, 1, a);
}

int fn_800BE87C(register ActorController *self)
{
    return fn_80095B74(&lbl_80552110);
}

void fn_800BE8CC(void *model, const char *name, float a, float b)
{
    unsigned short index;
    Effect *e = fn_801A4190(model, name, 0, &index);
    while (e) {
        e->s22(a, b);
        e = fn_801A4190(model, name, index + 1, &index);
    }
}

void fn_800BE9AC(void *actor, int on)
{
    EffectEntry *e;
    for (unsigned int i = 0; i < 8; i++) {
        e = &lbl_804CC578[i];
        if (stricmp(e->character, (char *)actor + 0xDC))
            continue;
        if (on)
            fn_800BE8CC(fn_8009AD80(*(Ent *)actor), e->attachment, e->on[0], e->on[1]);
        else
            fn_800BE8CC(fn_8009AD80(*(Ent *)actor), e->attachment, e->off[0], e->off[1]);
        break;
    }
}

int fn_800BEAC0(register ActorController *self, int b)
{
    return fn_800BED04(self, fn_800CC148(self, 7), b);
}

void fn_800BEB28(register ActorController *self)
{
    self->flags |= 0x40000000;
    fn_800869AC(Controller_GetActor(self), fn_800869D4(Controller_GetActor(self)));
    if (fn_800CE5B0(self))
        HandleList_Invoke2(lbl_805720C4, fn_8043B31C(fn_800CE5B0(self)), 1);
    else if (fn_80085D3C(Controller_GetActor(self)))
        HandleList_Invoke2(lbl_805720C4, 1, 1);
}

void fn_800BEC14(register ActorController *self)
{
    fn_800869AC(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x2D));
    if (fn_800CE5B0(self))
        HandleList_Invoke2(lbl_805720C4, fn_8043B31C(fn_800CE5B0(self)), 0);
    else if (fn_80085D3C(Controller_GetActor(self)))
        HandleList_Invoke2(lbl_805720C4, 1, 0);
    self->flags &= ~0x40000000;
}

int fn_800BED04(register ActorController *self, int a, int b)
{
    int ret = 0;
    if (Controller_IsHolding(self)) {
        if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self))))
            a = 0;
    }
    if (a && fn_8009AFC8(*Controller_GetActor(self)) == 0x1D && !fn_8009B04C(*Controller_GetActor(self))) {
        if (!(self->flags & 0x40000000))
            fn_800BEB28(self);
    } else if (self->flags & 0x40000000) {
        fn_800BEC14(self);
    }
    if (a && !Controller_IsPowered(self)) {
        self->f390 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x62), 0xFF, 0xFF);
        fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x63), 0xFF, 0xFF);
        if (self->f390)
            self->f390->s56();
        Controller_SetPowered(self, 1);
        fn_80114950(gameThing_GetHandle(*Controller_GetActor(self)), 0x37);
        int start = b;
        if (Controller_IsAI(self) && !fn_80446E8C(fn_80085980(Controller_GetActor(self))))
            start = 1;
        int h;
        if (!start && a && !Controller_GetHeld(self) && fn_80086B1C(Controller_GetActor(self))
            && (Controller_GetState(self) == 2 || Controller_GetState(self) == 3 || Controller_GetState(self) == 4)) {
            if (Controller_GetActor(self)->v1D0(0.15f)) {
                self->v30(2);
                fn_8009DF60(Controller_GetActor(self), 0);
                Physics_ZeroVelocity(*Controller_GetActor(self));
                h = fn_80097CE8(*Controller_GetActor(self), 0x1B, 0, 30.0f, 0, 7.5f, -1.0f);
                if (h > 0) {
                    Controller_DenyCancel(self);
                    Controller_StartTimer(self, h);
                    Controller_StartTimer2(self, h);
                }
                fn_80097CE8(*Controller_GetActor(self), 0x1D, 1, 30.0f, 0, 7.5f, -1.0f);
                ret = 1;
                goto done;
            }
        }
        if (Controller_GetState(self) == 2 && !Controller_GetHeld(self)) {
            h = fn_80097CE8(*Controller_GetActor(self), 0x1B, 0, 30.0f, 0, 7.5f, -1.0f);
            if (h > 0)
                Controller_StartTimer(self, h);
            fn_80097CE8(*Controller_GetActor(self), 0x1D, 1, 30.0f, 0, 7.5f, -1.0f);
        } else if (fn_80086B1C(Controller_GetActor(self)) && fn_800CE5B0(self) && !fn_8008582C(Controller_GetActor(self))) {
            HandleList_Invoke(lbl_80572130, fn_8043B31C(fn_800CE5B0(self)));
        }
    done:
        fn_800BE9AC(Controller_GetActor(self), 1);
        fn_8001C258(Controller_GetActor(self), 1);
    } else if (!a && Controller_IsPowered(self)) {
        self->f390 = fn_80393B28(*Controller_GetActor(self), self->f390);
        if (self->f390)
            self->f390->s54();
        fn_80393798(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x63));
        Controller_SetPowered(self, 0);
        int h;
        if (Controller_GetState(self) == 2 && !Controller_GetHeld(self)) {
            h = fn_80097CE8(*Controller_GetActor(self), 0x1C, 0, 30.0f, 0, 7.5f, -1.0f);
            if (h > 0)
                Controller_StartTimer(self, h);
            fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        }
        fn_800BE9AC(Controller_GetActor(self), 0);
        fn_8001C258(Controller_GetActor(self), 0);
    }
    fn_800C05BC(self);
    return ret;
}

void Controller_Update(register ActorController *self)
{
    unsigned short v;

    if (fn_804439A4(lbl_80593BE8) != 0)
        return;
    if (Clock_GetGameMs(lbl_80593BE8) > self->fB4)
        self->fB0 = 0;
    if (!(fn_800CE5B0(self) != 0 && fn_8044272C(fn_800CE5B0(self)) != 0)) {
        if (self->input != 0)
            self->input->v38();
    }
    if (fn_80091874(&lbl_80552110) != 0)
        fn_800FA7B4(self->input);
    if (Controller_IsAI(self) == 0) {
        v = fn_800BA628(self);
        if (v != 0)
            return;
    } else if (Controller_IsSuspended(self) != 0) {
        if (fn_80432844(&lbl_80552110) != 0 || fn_80432870(&lbl_80552110) != 0) {
            if (fn_80085EEC(Controller_GetActor(self)) != 0)
                fn_80092550(&lbl_80552110, 0);
        }
        Physics_ZeroVelocity(*Controller_GetActor(self));
        return;
    }
    if (fn_8003FD60(gameThing_GetHandle(*Controller_GetActor(self)), 0) != 0) {
        fn_800C7F98(self, Clock_GetGameDeltaMs(lbl_80593BE8));
    } else if (lbl_8066A160[self->state].update != 0) {
        (self->*(lbl_8066A160[self->state].update))();
    }
    if (fn_800CA3AC(self, self->state) != 0)
        fn_800CA034(self, 1);
    fn_800C949C(self);
    fn_800C0784(self);
    fn_8006337C(self);
    fn_800BAB18(self);
}

void fn_800BF7FC(register ActorController *self)
{
    if (fn_800BA6D0(self) != 0) {
        if (fn_80041AE0() != 0) {
            fn_8003CEBC(fn_800CE5F4(self));
        }
        return;
    }
    if (fn_80041AE0() != 0) {
        return;
    }
    if (fn_80446C04(&lbl_80552110) != 0 || fn_80432844(&lbl_80552110) != 0 || fn_80432870(&lbl_80552110) != 0) {
        if (fn_80095B24(&lbl_80552110) == 0) {
            fn_800C7AD4(self);
            return;
        }
    }
    if (self->f4EC != 0) {
        (self->*(self->f4EC))();
    } else if (lbl_8066A160[self->state].run != 0) {
        (self->*(lbl_8066A160[self->state].run))();
    }
}

void fn_800BFA78(register ActorController *self, int a, int b, int c, float d, int e, int f, int g, float h)
{
    if (!(g & 0x4000)) {
        Ragdoll_Start(Controller_GetActor(self), a, h * 10.0f, e, f, 0);
    }
    if (Controller_IsHolding(self)) {
        Actor *held = Controller_GetHeld(self);
        if (held && gameThing_IsActorK(held)) {
            Controller_DropHeld(self, gameThing_AsActorK(held), 0, 0);
        }
    }
    if (fn_800CD064(self)) {
        Ent *target = (Ent *)Controller_GetTarget(self);
        if (target && gameThing_IsActor(target) && Actor_GetController(target) && fn_800CD0ECR(*Actor_GetController(target))) {
            Actor_GetController(target)->v30(5);
        }
    }
    self->v30(1);
}

void fn_800BFC60(register ActorController *self, int a, int b, int c, float f, int d, int e, int g, int h)
{
    if (fn_800CE5B0(self) != 0) {
        if (Clock_GetGameMs(lbl_80593BE8) > self->f558) {
            if (fn_8008582C(Controller_GetActor(self)) == 0) {
                if (fn_8043B2C8(fn_800CE5B0(self)) != 0) {
                    float t = f / fn_80086640(Controller_GetActor(self)) + 1.0f;
                    Pad_Rumble(fn_80442624(fn_800CE5B0(self)), t * 0.3f, t * 0.6f, 0x32, 2);
                    self->f558 = Clock_GetGameMs(lbl_80593BE8);
                }
            }
        }
    }
    register Actor *actor = Controller_GetActor(self);
    register int type = fn_8009ABEC(actor);
    register float h2 = fn_80086614(Controller_GetActor(self));
    fn_80446F10(lbl_80572538, type, h2 / fn_80086640(Controller_GetActor(self)));
}

void fn_800BFE1C(register ActorController *self)
{
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    if (fn_800861EC(Controller_GetActor(self))) {
        self->v30(0x25);
    } else {
        self->v30(2);
    }
}

int fn_800BFF08(register ActorController *self, int state)
{
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    return 1;
}

void fn_800BFFC8(register ActorController *self)
{
    if (fn_80432844(&lbl_80552110) || fn_80432870(&lbl_80552110)) {
        if (Controller_IsSuspended(self) != 0 || fn_800CC498(self) > 2000) {
            fn_80092550(&lbl_80552110, 0);
        } else if (lbl_80552110.f760 != 0xD) {
            lbl_80552110.f768 = lbl_80552110.f768 + Clock_GetGameDeltaMs(lbl_80593BE8);
        }
    }
}

int fn_800C00AC(register ActorController *self, int state)
{
    Ragdoll_End(Controller_GetActor(self));
    Controller_SetDown(self, 0);
    Controller_SetInvulnerable(self, 0);
    return 1;
}

int fn_800C0114(register ActorController *self, void *ch, int type, int value, int extra)
{
    if (fn_80085EBC(Controller_GetActor(self))) {
        return 0;
    }
    if (type == 0x26) {
        Ragdoll_Start(Controller_GetActor(self), 0, 0.0f, 0, 0, 0);
        return 1;
    }
    return 0;
}

void fn_800C01C4(register ActorController *self)
{
    if (fn_800861EC(Controller_GetActor(self))) {
        self->v30(0x25);
    } else if (Controller_GetActor(self)->v1D0(0.15f)) {
        self->v30(2);
    } else {
        self->v30(5);
    }
}

void fn_800C02FC(register ActorController *self, Ent *prop)
{
    if (prop && gameThing_IsProp(prop) && fn_800B24AC(*prop) && fn_8043BA58(fn_80318EC0(fn_800B24AC(*prop))) > 0.0f) {
        Quat spin = Quat(fn_80318EC0(fn_800B24AC(*prop)));
        Float4 axis;
        fn_80436370(&axis, &spin);
        fn_80436610(&axis);
        Float4 turn;
        fn_8044695C(&turn, &axis, fn_804365A0(&spin) * Clock_GetGameDelta(lbl_80593BE8));
        Float4 from;
        fn_804362D4(&from, fn_800B1724(*Controller_GetActor(self)));
        Float4 center;
        fn_804362D4(&center, fn_800B1724(*prop));
        fn_804469BC(&from, &center, &turn);
        Vector to;
        fn_80434BA4(&to, &from);
        Vector_Sub(&self->vec540, &to, fn_800B1724(*Controller_GetActor(self)));
        fn_80435530(&self->vec540, fn_8043B3B0(lbl_80593BE8));
        Float4 facing;
        fn_804362D4(&facing, fn_800B1750(*Controller_GetActor(self)));
        fn_804467B0(&facing, &turn, &facing);
        Vector dir;
        fn_80434BA4(&dir, &facing);
        Vector_Normalize(&dir);
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
    } else {
        memset(&self->vec540, 0, sizeof(self->vec540));
    }
}

void fn_800C059C(register ActorController *self)
{
}

void fn_800C05BC(register ActorController *self)
{
    char *anim = fn_8009AF80(*Controller_GetActor(self));
    void *set = fn_8009AE00(*Controller_GetActor(self));
    Clip *clip = fn_8008FCEC(set, 0x137, 0, -1.0f);
    if (clip) {
        int on = 0;
        if (Controller_IsPowered(self)) {
            on = 1;
        }
        if (on) {
            if (!(self->flags & 0x1000)) {
                fn_8010D050(Controller_GetActor(self), 0x1F, 0xC9, 0x1F4, 0, 0, 0);
            }
            self->flags |= 0x1000;
            fn_8044667C(anim + 0xCC, clip, 0.0f, 30.0f / clip->f28, 1);
        } else {
            if (self->flags & 0x1000) {
                fn_8010D050(Controller_GetActor(self), 0x20, 0xC9, 0x1F4, 0, 0, 0);
            }
            self->flags &= ~0x1000;
            fn_8044667C(anim + 0xCC, clip, 1.0f, 30.0f / clip->f28, 1);
        }
    }
}

void fn_800C0784(register ActorController *self)
{
    char *anim = fn_8009AF80(*Controller_GetActor(self));
    void *set = fn_8009AE00(*Controller_GetActor(self));
    Model *model = fn_8009AD80(*Controller_GetActor(self));
    if (self->f428 && lbl_8066BA68) {
        Matrix head;
        fn_8042D7B0(&head);
        if (!fn_801A4EBC(model, 0x18, &head, fn_800B1668(*Controller_GetActor(self)))) {
            return;
        }
        Float4 eye;
        Float4_Init(&eye, 0.0f, 0.0f, 0.0f, 1.0f);
        Vector pos;
        fn_80436100(&eye, &head);
        Ent *target = gameThing_FromHandle(self->f428);
        fn_800B16D8(*target, &pos);
        Float4 middle;
        Float4_Init(&middle, 0.0f, 0.0f, gameThing_GetHeight(*target) / 2.0f, 1.0f);
        fn_80435754(&middle, fn_800B1668(*target));
        Vector_AddTo(&pos, &middle);
        Vector fwd;
        Vector_Copy(&fwd, head.m[1]);
        Vector dir;
        Vector_Sub(&dir, &pos, &eye);
        Vector_Normalize(&dir);
        Vector fwdAngles;
        Vector dirAngles;
        fn_801BE948(&dir, &dirAngles);
        fn_801BE948(&fwd, &fwdAngles);
        Matrix hand;
        fn_8042D7B0(&hand);
        fn_801A4F78(model, 0x10, 2, &hand, fn_800B1668(*Controller_GetActor(self)));
        Float4 origin;
        Float4_Init(&origin, 0.0f, 0.0f, 0.0f, 1.0f);
        Float4 forward;
        Float4_Init(&forward, 0.0f, 1.0f, 0.0f, 1.0f);
        fn_80436100(&origin, &hand);
        fn_80435754(&forward, &hand);
        float yaw = Math_AngleDiff(dirAngles.z, fwdAngles.z);
        float pitch = Math_AngleDiff(fwdAngles.x, dirAngles.x);
        float yawBlend = ABS(yaw * 0.022222223f);
        float pitchBlend = ABS(pitch * 0.022222223f);
        Clip *clip12C = fn_8008FCEC(set, 0x12C, 0, -1.0f);
        Clip *clip12D = fn_8008FCEC(set, 0x12D, 0, -1.0f);
        Clip *clip12A = fn_8008FCEC(set, 0x12A, 0, -1.0f);
        Clip *clip12B = fn_8008FCEC(set, 0x12B, 0, -1.0f);
        if (pitch > 0.0f) {
            if (fn_80446530(anim + 0x120) == (int)clip12D) {
                fn_8044667C(anim + 0x120, clip12D, 0.0f, 5.0f, 1);
                if (!fn_804464DC(anim + 0x120)) {
                    fn_8044667C(anim + 0x120, clip12C, pitchBlend, 5.0f, 1);
                }
            } else {
                fn_8044667C(anim + 0x120, clip12C, pitchBlend, 5.0f, 1);
            }
        } else {
            if (fn_80446530(anim + 0x120) == (int)clip12C) {
                fn_8044667C(anim + 0x120, clip12C, 0.0f, 5.0f, 1);
                if (!fn_804464DC(anim + 0x120)) {
                    fn_8044667C(anim + 0x120, clip12D, pitchBlend, 5.0f, 1);
                }
            } else {
                fn_8044667C(anim + 0x120, clip12D, pitchBlend, 5.0f, 1);
            }
        }
        if (yaw < 0.0f) {
            if (fn_80446530(anim + 0xE8) == (int)clip12B) {
                fn_8044667C(anim + 0xE8, clip12B, 0.0f, 5.0f, 0);
                if (!fn_804464DC(anim + 0xE8)) {
                    fn_8044667C(anim + 0xE8, clip12A, 0.0f, 5.0f, 0);
                }
            } else {
                fn_8044667C(anim + 0xE8, clip12A, yawBlend, 5.0f, 0);
            }
        } else {
            if (fn_80446530(anim + 0xE8) == (int)clip12A) {
                fn_8044667C(anim + 0xE8, clip12A, 0.0f, 5.0f, 0);
                if (!fn_804464DC(anim + 0xE8)) {
                    fn_8044667C(anim + 0xE8, clip12B, yawBlend, 5.0f, 0);
                }
            } else {
                fn_8044667C(anim + 0xE8, clip12B, yawBlend, 5.0f, 0);
            }
        }
    } else {
        if (fn_80446530(anim + 0x120) && !fn_804464DC(anim + 0x120)) {
        }
        if (fn_80446530(anim + 0xE8) && !fn_804464DC(anim + 0xE8)) {
            fn_8044667C(anim + 0xE8, 0, 0.0f, 0.0f, 0);
        }
    }
}

void fn_800C0F48(register ActorController *self)
{
    float f8 = 1.0f;
    Vector v10;
    float f20;
    float f24 = 1.0f;
    Vector v28;
    int f38 = 0;
    int f3C = 0;
    int f40 = 0;
    int f44 = 1;
    int f48 = 0;
    if (fn_800861EC(Controller_GetActor(self))) {
        self->v30(0x25);
        return;
    }
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->v30(1);
        return;
    }
    if (fn_80086614(Controller_GetActor(self)) < 1.0f && !fn_80085F1C(Controller_GetActor(self))) {
        fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        return;
    }
    if (fn_804439A4(lbl_80593BE8))
        return;
    fn_800C7BEC(self);
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    Vector v50;
    float f60 = fn_800CC1D4(self, 0, &v50);
    if (f60 != 0.0f)
        Vector_Copy(&self->vec440, &v50);
    if (Controller_IsTimerActive(self)) {
        Physics_SetFriction(*Controller_GetActor(self), 0.0f);
        fn_800BDFFC(self);
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x23:
        case 0x24:
        case 0x25:
            f44 = 1;
            f48 = 1;
            break;
        case 0x13:
            f44 = 0;
            f48 = 1;
            break;
        case 0xE:
        case 0x11:
        case 0xCA:
        case 0xD5:
        case 0xFA:
        case 0x10A:
            f44 = 1;
            f48 = 0;
            if (f60 > 0.1f) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                fn_800CC3A4(self);
            }
            break;
        case 0xF:
        case 0x12:
        case 0xCD:
        case 0xD8:
        case 0xF5:
        case 0x105:
            f44 = 1;
            f48 = 1;
            break;
        case 0x10:
            f44 = 1;
            f48 = 1;
            if (f60 > 0.7f) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                fn_800CC3A4(self);
            }
            break;
        case 0x1B:
        case 0x1C:
            f44 = 0;
            if (f60 > 0.1f && !fn_800CC338(self) && !Controller_IsReplaying(self)) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                fn_800CC3A4(self);
            }
            break;
        case 0x22:
            f48 = 1;
            break;
        }
        if (f48 && f60 == 0.0f) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            fn_800CA8A0(self);
            fn_800CC3A4(self);
        }
    } else {
        self->flags &= ~0x1000000;
    }
    if (fn_800CC338(self) || Controller_IsReplaying(self) || fn_800419E8(1) == 3)
        return;
    if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE)
        && Controller_GetActor(self)->v1D0(0.15f)) {
        fn_800BED04(self, 0, 0);
        int f64 = fn_80097CE8(*Controller_GetActor(self), 0x26, 0, 30.0f, 0, 7.5f, -1.0f);
        if (f64 > 0) {
            Controller_StartTimer2(self, f64);
            Controller_StartTimer(self, f64);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            return;
        }
    }
    self->flags &= ~0x80;
    if (fn_800BEAC0(self, 0))
        return;
    if (f44) {
        if (self->state == 4)
            f38 = Controller_TurnTo(self, &self->vec440, fn_800B1884(*Controller_GetActor(self), 0x3F), 0);
        else
            f38 = Controller_TurnTo(self, &self->vec440, fn_800B1884(*Controller_GetActor(self), 0x3F), 0);
    }
    int f64 = fn_800CBF20(self) && fn_800CC148(self, 9);
    Vector v68;
    if (fn_800861EC(Controller_GetActor(self))) {
        self->v30(0x25);
    } else if (!fn_800C388C(self, fn_800B1750(*Controller_GetActor(self)), &v68, 0.7f, &v28) && !f64) {
        Vector v78;
        Physics_GetVelocity(*Controller_GetActor(self), &v78);
        v78.z = 0.0f;
        Physics_SetVelocity(*Controller_GetActor(self), &v78);
        self->v30(5);
        return;
    }
    if (Controller_IsHolding(self)) {
        if (!fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            if (fn_800CC0BC(self, 0xA) || fn_800CC0BC(self, 6)) {
                Controller_ThrowHeld(self);
                return;
            }
            if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
                return;
        } else {
            if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
                return;
            if (fn_800CC0BC(self, 6)) {
                Controller_ThrowHeld(self);
                return;
            }
        }
        if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
            return;
    } else {
        if (fn_800CC0BC(self, 0x12)) {
            if (fn_800BD52C(self))
                return;
            if (fn_800DF03C(self, 0, 0))
                return;
        }
        if (fn_800860CC(Controller_GetActor(self)) && fn_800CC0BC(self, 9)
            && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xC4))) {
            if (fn_800D01A4(self)) {
                self->v30(8);
                return;
            }
            if (fn_800D572C(self))
                return;
        }
        if (fn_800CC148(self, 0x18) && fn_800D01A4(self)) {
            self->v30(8);
            return;
        }
        if (fn_800CC0BC(self, 4)) {
            if (fn_800BD480(self))
                return;
            if (fn_800860FC(Controller_GetActor(self)) && Controller_IsPowered(self) && fn_800D5FEC(self, 0))
                return;
        }
        if (self->flags & 0x20000) {
            if (fn_800CC0BC(self, 0)) {
                self->flags &= ~0x20000;
                self->v30(0x15);
                return;
            }
        } else if (fn_800CC148(self, 0)) {
            self->v30(0x15);
            return;
        }
        if (fn_800CC148(self, 0xC) && fn_800E4048(self))
            return;
        if (fn_800CC0BC(self, 5)) {
            Controller_TryJump(self, 0);
            return;
        }
        if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
            return;
        if (fn_800CC0BC(self, 1) && fn_800F0328(self))
            return;
    }
    if (fn_800CC148(self, 0xB) && !Controller_IsHolding(self)) {
        self->v30(0xE);
        return;
    }
    if (fn_800CC0BC(self, 0x13)) {
        self->v30(0x1D);
        return;
    }
    if (f64 && fn_800CC148(self, 9) && fn_800CBF20(self) && fn_800D2CF8(self)) {
        if (fn_800861EC(Controller_GetActor(self)))
            self->v30(0x25);
        else
            self->v30(0x17);
        return;
    }
    if (Controller_IsTimerActive(self))
        return;
    Physics_GetVelocity(*Controller_GetActor(self), &v10);
    Ent &f88 = *fn_8008529C(Controller_GetActor(self));
    Vector v78;
    if (&f88 && gameThing_IsProp(&f88) && fn_8005ABF0(&f88)) {
        fn_800C02FC(self, &f88);
        Physics_GetVelocity(f88, &v78);
        Vector_SubFrom(&v10, &v78);
        Vector_SubFrom(&v10, &self->vec540);
        f3C = 1;
    }
    if (v10.z > 0.0f)
        f20 = fn_80434040(&v10);
    else
        f20 = __ieee754_sqrt(v10.x * v10.x + v10.y * v10.y);
    f24 = Vector_Dot(&v50, fn_800B1750(*Controller_GetActor(self)));
    switch ((unsigned int)fn_800CC6AC(self)) {
    case 3:
        if (f20 < 0.08f) {
            if (f38) {
                fn_80435578(fn_8009AF80(*Controller_GetActor(self)), fn_80085A30(Controller_GetActor(self)) * 20.441538f);
            } else {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(2);
            }
        } else if (f20 >= fn_80086DE4(Controller_GetActor(self))) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(4);
        } else if (Controller_IsHolding(self)) {
            int f8C = 0xC6;
            Actor &f90 = *Controller_GetHeld(self);
            if (gameThing_IsProp(&f90)) {
                void *f94 = gameThing_AsProp(&f90);
                if (fn_800A4130(f94))
                    f8C = 0xF2;
                else if (!fn_800A43A0(f94))
                    f8C = 0xD1;
            }
            fn_80097EC4(*Controller_GetActor(self), f8C, f20);
        } else {
            fn_80097EC4(*Controller_GetActor(self), 1, f20);
        }
        break;
    case 4:
        if (f20 < 0.08f) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            if (f38)
                self->v30(3);
            else
                self->v30(2);
        } else if ((f20 < fn_80086DE4(Controller_GetActor(self)) && f60 < 0.7f) || f20 < 1.0f) {
            self->v30(3);
        } else {
            int f94 = fn_800CC148(self, 0xD);
            if (Controller_IsHolding(self)) {
                int f90 = 0xC7;
                Actor &f8C = *Controller_GetHeld(self);
                if (gameThing_IsProp(&f8C)) {
                    void *f98 = gameThing_AsProp(&f8C);
                    if (fn_800A4130(f98))
                        f90 = 0xF3;
                    else if (!fn_800A43A0(f98))
                        f90 = 0xD2;
                }
                fn_80097EC4(*Controller_GetActor(self), f90, f20);
            } else {
                if (f94 && fn_80085FDC(Controller_GetActor(self))
                    && (fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E))
                        || fn_8009AFC8(*Controller_GetActor(self)) == 3)) {
                    f40 = 1;
                    if (!fn_80084A60(Controller_GetActor(self), Clock_GetGameDelta(lbl_80593BE8) * fn_800B1884(*Controller_GetActor(self), 0x1E))) {
                        f40 = 0;
                        goto walk;
                    }
                    if (fn_8009AFC8(*Controller_GetActor(self)) != 3) {
                        fn_80097CE8(*Controller_GetActor(self), 3, 1, 30.0f, 0, 7.5f, -1.0f);
                        if (!self->f3A0) {
                            self->f3A0 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x64), 0xFF, 0xFF);
                            if (self->f3A0)
                                self->f3A0->s56();
                        }
                    }
                    fn_80098008(*Controller_GetActor(self), f20);
                } else {
                walk:
                    if (f24 < -0.6f) {
                        int f98 = fn_80097CE8(*Controller_GetActor(self), 0x13, 0, 30.0f, 0, 7.5f, -1.0f);
                        if (f98 > 0) {
                            Controller_StartTimer(self, f98);
                            return;
                        }
                    }
                    if (fn_8009AFC8(*Controller_GetActor(self)) == 3 && self->f3A0) {
                        self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
                        if (self->f3A0) {
                            self->f3A0->s54();
                            self->f3A0 = 0;
                        }
                    }
                    if (fn_8009AFC8(*Controller_GetActor(self)) != 2)
                        fn_80097CE8(*Controller_GetActor(self), 2, 1, 30.0f, 0, 7.5f, -1.0f);
                    fn_80098008(*Controller_GetActor(self), f20);
                }
            }
        }
        break;
    case 2:
        if (f60 >= 0.7f && !Controller_IsHolding(self)) {
            int f98 = 0x22;
            float f9C = Vector_Dot(&v50, fn_800B17A8(*Controller_GetActor(self)));
            if ((f9C < 0.0f ? -f9C : f9C) > (f24 < 0.0f ? -f24 : f24)) {
                if (f9C > 0.0f) {
                    Vector_Copy(&self->heading, fn_800B17A8(*Controller_GetActor(self)));
                    f98 = 0x24;
                    self->flags |= 0x1000000;
                } else {
                    Vector_Negate(&self->heading, fn_800B17A8(*Controller_GetActor(self)));
                    f98 = 0x23;
                    self->flags |= 0x1000000;
                }
            } else if (f24 < 0.0f) {
                Vector_Negate(&self->heading, fn_800B1750(*Controller_GetActor(self)));
                f98 = 0x25;
                self->flags |= 0x1000000;
            }
            int f94 = fn_80097CE8(*Controller_GetActor(self), f98, 0, 30.0f, 0, 7.5f, -1.0f);
            if (f94 > 0) {
                self->v30(4);
                Controller_StartTimer(self, f94);
                return;
            }
        } else if (f60 != 0.0f && !Controller_IsHolding(self)) {
            self->f55C += Clock_GetGameDeltaMs(lbl_80593BE8);
            if (self->f55C <= 0xF9)
                f60 = 0.0f;
        }
        if (f20 >= fn_80086DE4(Controller_GetActor(self))) {
            if (f60 != 0.0f) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(4);
            } else {
                Physics_ZeroVelocity(*Controller_GetActor(self));
                f20 = 0.0f;
            }
        } else if (f20 > 0.08f || f38) {
            if (f60 != 0.0f) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(3);
            } else {
                Physics_ZeroVelocity(*Controller_GetActor(self));
                f20 = 0.0f;
            }
        } else if (Controller_IsHolding(self)) {
            int f98 = 0xC5;
            Actor &f94 = *Controller_GetHeld(self);
            if (gameThing_IsProp(&f94)) {
                void *f90 = gameThing_AsProp(&f94);
                if (fn_800A4130(f90))
                    f98 = 0xEB;
                else if (!fn_800A43A0(f90))
                    f98 = 0xD0;
            }
            fn_80097CE8(*Controller_GetActor(self), f98, 1, 30.0f, 0, 7.5f, -1.0f);
        } else if (Controller_IsPowered(self)) {
            fn_80097CE8(*Controller_GetActor(self), 0x1D, 1, 30.0f, 0, 7.5f, -1.0f);
        } else {
            fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        }
        break;
    }
    Vector vA0;
    float f9C;
    if (f60 == 0.0f || f24 < 0.0f) {
        f9C = 0.0f;
    } else if (f60 < 0.7f) {
        float fB0 = fn_80086D9C(Controller_GetActor(self));
        f9C = fB0 * 0.5f + (fB0 - fB0 * 0.5f) * f60;
    } else {
        if (fn_800CC148(self, 8) && fn_8008612C(Controller_GetActor(self))) {
            switch (Controller_FindRunWall(self)) {
            case 1:
                self->v30(0x19);
                return;
                break;
            case 2:
                self->v30(0x1A);
                return;
                break;
            case 0:
                break;
            default:
                break;
            }
        }
        if (f40)
            f9C = fn_800B1884(*Controller_GetActor(self), 0x9D);
        else
            f9C = fn_80086D54(Controller_GetActor(self));
    }
    if (Controller_IsHolding(self)) {
        void *f98 = gameThing_AsProp(Controller_GetHeld(self));
        float fB0;
        if (fn_800A4130(f98))
            fB0 = fn_800B1884(*Controller_GetActor(self), 0x6D);
        else if (fn_800A43A0(f98))
            fB0 = fn_800B1884(*Controller_GetActor(self), 0x69);
        else if (fn_800A4408(f98))
            fB0 = fn_800B1884(*Controller_GetActor(self), 0x6A);
        else
            fB0 = fn_800B1884(*Controller_GetActor(self), 0x6B);
        f9C = f9C < fB0 ? f9C : fB0;
    }
    if (f9C > f20) {
        float fB0 = fn_800B1884(*Controller_GetActor(self), 0x3D);
        float fB4 = f20 + f8 * f8 * Clock_GetGameDelta(lbl_80593BE8) * 0.2f * fB0;
        f9C = f9C < fB4 ? f9C : fB4;
    } else if (f9C < f20) {
    }
    if (f9C != 0.0f && f60 != 0.0f)
        Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    else
        Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    Vector_Scale(&vA0, &v68, f9C);
    vA0.z += v10.z;
    vA0.z = vA0.z < 1.8f ? vA0.z : 1.8f;
    if (f3C) {
        Vector_AddTo(&vA0, &v78);
        Vector_AddTo(&vA0, &self->vec540);
    }
    Physics_SetVelocity(*Controller_GetActor(self), &vA0);
    if (fn_800CC6AC(self) == 2 && f20 < 0.1f && f60 == 0.0f && !f38 && !Controller_IsHolding(self) && !(self->flags & 0x40000000)
        && self->fE0 < Clock_GetGameMs(lbl_80593BE8)) {
        Vector vB8;
        Vector_AddScaled(&vB8, fn_800B1724(*Controller_GetActor(self)), fn_800B1750(*Controller_GetActor(self)),
                    2.0f * fn_800B2670(*Controller_GetActor(self)));
        if ((float)fn_80171F8C() * 4.656612873077393e-10f < 0.2f
            && !fn_80048EBC(self->vB8(), &vB8, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0)) {
            int f98 = fn_80097CE8(*Controller_GetActor(self), 5, 0, 30.0f, 0, 7.5f, -1.0f);
            self->fE0 = Clock_GetGameMs(lbl_80593BE8) + 24000;
        } else {
            self->fE0 = Clock_GetGameMs(lbl_80593BE8) + 12000;
        }
    }
}

int fn_800C3658(register ActorController *self, void *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x40: {
        Clip *clip = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (clip) {
            self->flags |= 0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, clip, 0.0f, 30.0f / clip->f28, 1);
            fn_8010D050(Controller_GetActor(self), 0x1F, 0xC9, 500, 0, 0, 0);
        }
        break;
    }
    case 0x41: {
        Clip *clip = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (clip) {
            self->flags &= ~0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, clip, 1.0f, 30.0f / clip->f28, 1);
            fn_8010D050(Controller_GetActor(self), 0x20, 0xC9, 500, 0, 0, 0);
        }
        break;
    }
    case 0x12:
        Controller_AllowCancel(self);
        Controller_StartTimer2(self, 0);
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_800C388C(register ActorController *self, Vector *dir, Vector *out, float f, Vector *outPos)
{
    Vector from;
    Vector scale(0.001f, 0.001f, -1.0f, 1.0f);
    Segment seg;
    int ahead = 0;
    float aheadOut;
    Vector unused;
    if (dir) {
        Vector to;
        Vector_AddScaled(&to, fn_800B1724(*Controller_GetActor(self)), dir, fn_800B2670(*Controller_GetActor(self)) * 0.95f);
        Vector_AddScaled(&from, &to, &lbl_80593DE0, 0.5f);
        fn_80438928(&seg, &from, &scale, 1.0f);
        ahead = fn_8008543C(Controller_GetActor(self), &seg, &to, 2, f, outPos, &aheadOut);
    }
    Vector_AddScaled(&from, fn_800B1724(*Controller_GetActor(self)), &lbl_80593DE0, 0.5f);
    fn_80438928(&seg, &from, &scale, 1.0f);
    float hereOut;
    int here = fn_8008543C(Controller_GetActor(self), &seg, fn_800B1724(*Controller_GetActor(self)), 2, f, outPos, &hereOut);
    if (!here && !ahead) {
        return 0;
    }
    if (dir && out) {
        if (ahead && here) {
            Vector_Copy(out, dir);
        } else {
            Vector_Copy(out, dir);
        }
    }
    return 1;
}

int fn_800C3B44(register ActorController *self, int prev)
{
    if (!Controller_IsHolding(self)) {
        *(unsigned int *)(fn_8009AF80(*Controller_GetActor(self)) + 0x220) &= ~4;
    }
    Controller_DenyCancel(self);
    Controller_SetDown(self, 0);
    fn_80097C4C(*Controller_GetActor(self), 0);
    fn_800C059C(self);
    if (Controller_IsHolding(self)) {
        int anim = 0xC6;
        Actor &held = *Controller_GetHeld(self);
        if (gameThing_IsProp(&held)) {
            void *prop = gameThing_AsProp(&held);
            if (fn_800A4130(prop)) {
                anim = 0xF3;
            } else if (!fn_800A43A0(prop)) {
                anim = 0xD2;
            }
        }
        fn_80097CE8(*Controller_GetActor(self), anim, 1, 30.0f, 0, 7.5f, -1.0f);
    } else if (fn_800CC148(self, 0xD)) {
        if (fn_80097CE8(*Controller_GetActor(self), 3, 1, 30.0f, 0, 7.5f, -1.0f) < 0) {
            fn_80097CE8(*Controller_GetActor(self), 2, 1, 30.0f, 0, 7.5f, -1.0f);
        }
    } else {
        fn_80097CE8(*Controller_GetActor(self), 2, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    Controller_SetMoving(self, 1);
    return 1;
}

int fn_800C3D9C(register ActorController *self, int next)
{
    if (fn_8009AFC8(*Controller_GetActor(self)) == 3 && self->f3A0) {
        self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
        if (self->f3A0) {
            self->f3A0->s54();
            self->f3A0 = 0;
        }
    }
    return 1;
}

int fn_800C3E74(register ActorController *self, int prev)
{
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->v30(1);
        return 0;
    }
    if (!Controller_IsHolding(self)) {
        *(unsigned int *)(fn_8009AF80(*Controller_GetActor(self)) + 0x220) &= ~4;
    }
    self->flags &= ~0x4000;
    Controller_SetDown(self, 0);
    fn_80097C4C(*Controller_GetActor(self), 0);
    self->f55C = 0;
    fn_800C059C(self);
    if (Controller_IsHolding(self)) {
        int anim = 0xC6;
        Actor &held = *Controller_GetHeld(self);
        if (gameThing_IsProp(&held)) {
            void *prop = gameThing_AsProp(&held);
            if (fn_800A4130(prop)) {
                anim = 0xF2;
            } else if (!fn_800A43A0(prop)) {
                anim = 0xD1;
            }
        }
        fn_80097CE8(*Controller_GetActor(self), anim, 1, 30.0f, 0, 7.5f, -1.0f);
    } else {
        fn_80097CE8(*Controller_GetActor(self), 1, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    Controller_Attach(self, 0, 0);
    Controller_SetMoving(self, 1);
    return 1;
}

int fn_800C40A8(register ActorController *self, int prev)
{
    if (fn_8009AFC8(*Controller_GetActor(self)) == 3 && self->f3A0) {
        self->f3A0 = fn_80393B28(*Controller_GetActor(self), self->f3A0);
        if (self->f3A0) {
            self->f3A0->s54();
            self->f3A0 = 0;
        }
    }
    if (!Controller_IsHolding(self)) {
        *(unsigned int *)(fn_8009AF80(*Controller_GetActor(self)) + 0x220) &= ~4;
    }
    fn_800CA8A0(self);
    Controller_SetDown(self, 0);
    self->flags &= ~0x4000;
    fn_80097C4C(*Controller_GetActor(self), 0);
    if (Controller_IsHolding(self)) {
        int anim = 0xC5;
        Actor &held = *Controller_GetHeld(self);
        if (gameThing_IsProp(&held)) {
            void *prop = gameThing_AsProp(&held);
            if (fn_800A4130(prop)) {
                anim = 0xEB;
            } else if (!fn_800A43A0(prop)) {
                anim = 0xD0;
            }
        }
        fn_80097CE8(*Controller_GetActor(self), anim, 1, 30.0f, 0, 7.5f, -1.0f);
    } else if (Controller_IsPowered(self)) {
        fn_80097CE8(*Controller_GetActor(self), 0x1D, 1, 30.0f, 0, 7.5f, -1.0f);
    } else {
        fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    Controller_Attach(self, 0, 0);
    Controller_SetMoving(self, 0);
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    self->fE0 = Clock_GetGameMs(lbl_80593BE8) + 12000;
    fn_800C059C(self);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    self->f55C = 0;
    return 1;
}

int fn_800C440C(register ActorController *self, int next)
{
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    if (fn_8009B04C(*Controller_GetActor(self)) == 5 || fn_8009B04C(*Controller_GetActor(self)) == 0x1C
        || fn_8009B04C(*Controller_GetActor(self)) == 0x1B) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
    }
    if (self->flags & 0x40000000) {
        if (fn_800CE5B0(self)) {
            HandleList_Invoke2(lbl_805720C4, fn_8043B31C(fn_800CE5B0(self)), 0);
        } else if (fn_80085D3C(Controller_GetActor(self))) {
            HandleList_Invoke2(lbl_805720C4, 1, 0);
        }
        self->flags &= ~0x40000000;
        fn_800869AC(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x2D));
    }
    return 1;
}

int Controller_TryJump(register ActorController *self, int a)
{
    int handle;
    int moving = 0;
    int anim;
    int g = 200;
    Actor *node = Controller_GetTarget(self);
    if (node && gameThing_IsActor(node) && fn_80085928(gameThing_AsActor(*node))) {
        fn_800B9CE8((ActorController *)fn_80085928(gameThing_AsActor(*node)), 10, 0, (int)Controller_GetActor(self));
    }
    self->f514 = fn_80086D54(Controller_GetActor(self));
    if (fn_800CC0BC(self, 0x14)) {
        anim = 8;
        if (Controller_IsAI(self)) {
            moving = 1;
            Vector v;
            Physics_GetVelocity(*Controller_GetActor(self), &v);
            float len = Vector_NormalizeLen(&v);
            if (len < fn_80086D54(Controller_GetActor(self))) {
                len = fn_80086D54(Controller_GetActor(self));
                Vector_Copy(&v, fn_800B1750(*Controller_GetActor(self)));
            }
            fn_80435530(&v, len);
            Physics_SetVelocity(*Controller_GetActor(self), &v);
        }
    } else if (a) {
        anim = a;
    } else {
        if (Controller_IsPowered(self) && !Controller_GetHeld(self)) {
            if (fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x22)))
                moving = 1;
        }
        switch ((unsigned int)fn_800CC6AC(self)) {
        case 8:
            anim = 0x10F;
            g = 0;
            break;
        case 0x1E:
            anim = 0x119;
            g = 0;
            break;
        case 4:
            if (fn_8009AFC8(*Controller_GetActor(self)) == 3)
                self->f514 = fn_800B1884(*Controller_GetActor(self), 0x9D);
        case 3:
            g = 0x15E;
            if (Controller_GetHeld(self)) {
                if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
                    anim = 0xEF;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x6D);
                } else if (fn_800A4468(gameThing_AsProp(Controller_GetHeld(self))) == 0) {
                    anim = 0xCC;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x69);
                } else {
                    anim = 0xD7;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x6B);
                }
            } else if (moving) {
                anim = 9;
            } else {
                anim = 7;
            }
            break;
        default:
            g = 300;
            if (Controller_GetHeld(self)) {
                if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
                    anim = 0xEF;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x6D);
                } else if (fn_800A4468(gameThing_AsProp(Controller_GetHeld(self))) == 0) {
                    anim = 0xCB;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x69);
                } else {
                    anim = 0xD6;
                    self->f514 = fn_800B1884(*Controller_GetActor(self), 0x6B);
                }
            } else if (moving) {
                anim = 8;
            } else {
                anim = 6;
            }
            break;
        }
    }
    Vector v;
    Physics_GetVelocity(*Controller_GetActor(self), &v);
    float len = Vector_Dot(&v, fn_800B1750(*Controller_GetActor(self)));
    len = len > 0.0f ? len : 0.0f;
    Vector_Scale(&v, fn_800B1750(*Controller_GetActor(self)), len);
    Physics_SetVelocity(*Controller_GetActor(self), &v);
    handle = fn_80097CE8(*Controller_GetActor(self), anim, 1, 30.0f, 0, 7.5f, -1.0f);
    if (handle > 0) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(7);
        Controller_StartTimer(self, g);
        return 1;
    }
    return 0;
}

int fn_800C4CA4(register ActorController *self, int prev)
{
    self->flags &= ~0x1000000;
    Controller_DenyCancel(self);
    self->f10 = 0;
    self->f5 = self->state;
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->fD8 = fn_800B1724(*Controller_GetActor(self))->z;
    Controller_SaveTakeoff(self);
    return 1;
}

int fn_800C4D70(register ActorController *self, int a, float f, int b)
{
    if (lbl_8066BA6C) {
        return 0;
    }
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    float fall = -vel.z * Clock_GetGameDelta(lbl_80593BE8);
    float vz;
    float dist;
    if (fall > 0.0f || b) {
        if (f == 0.0f) {
            fall = fall > 0.1f ? fall : 0.1f;
        } else {
            fall = f < 0.0f ? -f : f;
        }
        if (fn_80085300(Controller_GetActor(self), fn_800B1724(*Controller_GetActor(self)), 0.7f, fall, &dist)) {
            Vector to;
            Vector_AddScaled(&to, fn_800B1724(*Controller_GetActor(self)), &vel, Clock_GetGameDelta(lbl_80593BE8) * (dist / fall));
            if (!Physics_IsLocked() && !fn_80048EBC(self->vB8(), &to, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0)) {
                lbl_8066BA6C = 1;
                Physics_SetPosition(*Controller_GetActor(self), &to);
                lbl_8066BA6C = 0;
                fn_800B1694(*Controller_GetActor(self), &to);
            }
            vz = vel.z;
            vel.z = 0.0f;
            Physics_SetVelocity(*Controller_GetActor(self), &vel);
            if (!a) {
                Controller_Land(self, vz);
            }
            return 1;
        }
    }
    return 0;
}

void fn_800C509C(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    switch (fn_8009AFC8(*Controller_GetActor(self))) {
    case 0x97:
        fn_800BDFFC(self);
        break;
    default:
        fn_800BE740(self);
        fn_800C7C8C(self, 1.0f, 0);
        break;
    }
    fn_800C7BEC(self);
    fn_800BEAC0(self, 0);
    fn_80061CFC(Controller_GetActor(self));
    if (!Controller_IsTimerActive(self) && fn_800C4D70(self, 0, 0.0f, 0))
        return;
    if (fn_800CC0BC(self, 5)) {
        Vector v8;
        if (fn_800CF584(self, &v8)) {
            Controller_StartWallflip(self, &v8, 3);
            return;
        }
    }
    if (Controller_IsHolding(self) && Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self))) {
        if (fn_800CC0BC(self, 2) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            Controller_StartAttack(self, 0xF0, 0);
            return;
        }
        if (fn_800CC0BC(self, 1) || fn_800CC0BC(self, 6)) {
            Controller_ThrowHeld(self);
            return;
        }
    } else {
        if (fn_800CC0BC(self, 0x12) && Controller_TryAirThrow(self, 0))
            return;
        if (fn_800CC0BC(self, 9))
            self->f10 |= 0x100;
        if (Controller_CanCancel(self) && fn_8008606C(Controller_GetActor(self)) && (self->f10 & 0x100)
            && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E))) {
            self->v30(0x1E);
            return;
        }
        if (fn_800CC0BC(self, 2) || (self->f10 & 0x80)) {
            if (!Controller_TryJumpAttack(self, 0))
                self->f10 |= 0x80;
            return;
        }
    }
    if (fn_800CBF20(self) && fn_800CC148(self, 9) && fn_800D2CF8(self)) {
        self->v30(0x17);
        return;
    }
    if (!Controller_IsTimerActive(self) && fn_800D01A4(self)) {
        fn_800BEAC0(self, 1);
        fn_800C05BC(self);
        self->v30(8);
        return;
    }
    if (fn_800CC148(self, 8) && fn_8008612C(Controller_GetActor(self))) {
        switch (Controller_FindRunWall(self)) {
        case 1:
            self->v30(0x19);
            return;
            break;
        case 2:
            self->v30(0x1A);
            return;
            break;
        case 0:
        default:
            break;
        }
    }
}

int fn_800C5618(register ActorController *self, int ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
        self->v30(5);
        break;
    case 0xD:
        break;
    case 0xE:
        self->f10 |= 0x1;
        break;
    case 0xF:
        self->f10 &= ~0x1;
        break;
    case 0x12:
        Controller_AllowCancel(self);
        break;
    case 0x2C:
        self->f10 |= 0x10;
        break;
    case 0x2D:
        self->f10 &= ~0x10;
        break;
    case 0x2F:
        self->f10 |= 0x20;
        break;
    case 0x30:
        self->f10 &= ~0x20;
        break;
    case 0x32:
        self->f10 |= 0x40;
        break;
    case 0x33:
        self->f10 &= ~0x40;
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_800C57B8(register ActorController *self, int next)
{
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    return 1;
}

int fn_800C5818(register ActorController *self)
{
    self->fDC -= Clock_GetGameDelta(lbl_80593BE8) * 20.0f * fn_80085A04(Controller_GetActor(self)) * fn_80085A04(Controller_GetActor(self));
    self->fDC = self->fDC > -64.0f ? self->fDC : -64.0f;
    float drop = -(fn_800B1724(*Controller_GetActor(self))->z - self->fD8);
    if (drop > 50.0f && fn_8009AFC8(*Controller_GetActor(self)) != 0xC3) {
        fn_80097CE8(*Controller_GetActor(self), 0xC3, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    vel.z = self->fDC;
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
    fn_800C7C8C(self, 1.0f, 0);
    fn_80061CFC(Controller_GetActor(self));
    if (fn_800C4D70(self, 0, 0.0f, 0)) {
        return 0;
    }
    if (fn_800CC0BC(self, 5)) {
        Vector v;
        if (fn_800CF584(self, &v)) {
            Controller_StartWallflip(self, &v, 3);
            return 0;
        }
    }
    return 1;
}

void fn_800C5A84(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    fn_800C7BEC(self);
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    if (!fn_800C5818(self))
        return;
    if (fn_800CBF20(self) && fn_800CC148(self, 9) && fn_800D2CF8(self)) {
        if (fn_800861EC(Controller_GetActor(self)))
            self->v30(0x25);
        else
            self->v30(0x17);
        return;
    }
    if (Controller_IsHolding(self) && Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self))) {
        if (fn_800CC0BC(self, 2) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            Controller_StartAttack(self, 0xF0, 0);
            return;
        }
        if (fn_800CC0BC(self, 1) || fn_800CC0BC(self, 6)) {
            Controller_ThrowHeld(self);
            return;
        }
        return;
    }
    if (fn_8008606C(Controller_GetActor(self)) && fn_800CC0BC(self, 9) && fn_8009AFC8(*Controller_GetActor(self)) != 0x119
        && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E))) {
        self->v30(0x1E);
        return;
    }
    if (fn_800CC0BC(self, 2)) {
        self->f10 |= 0x40;
        Controller_TryJumpAttack(self, 0);
        Physics_SetGravity(*Controller_GetActor(self), 1, 1);
        return;
    }
    if (fn_800D01A4(self)) {
        fn_800BEAC0(self, 1);
        fn_800C05BC(self);
        self->v30(8);
        return;
    }
    if (fn_800CC148(self, 8) && fn_8008612C(Controller_GetActor(self))) {
        switch (Controller_FindRunWall(self)) {
        case 1:
            self->v30(0x19);
            return;
            break;
        case 2:
            self->v30(0x1A);
            return;
            break;
        case 0:
        default:
            break;
        }
    }
}

int fn_800C5F18(register ActorController *self, int prev)
{
    Controller_SetFlying(self, 0);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    fn_80097CE8(*Controller_GetActor(self), 0xC, 1, 30.0f, 0, 7.5f, -1.0f);
    self->f514 = fn_80086D54(Controller_GetActor(self));
    fn_8006348C(self, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    self->fDC = vel.z;
    if (fn_800CE204(self)) {
        Controller_Attach(self, 0, 0);
    }
    Controller_SaveTakeoff(self);
    return 1;
}

void fn_800C60A4(register ActorController *self)
{
    if (fn_80085EEC(Controller_GetActor(self)) && fn_80085EBC(Controller_GetActor(self))) {
        self->v30(1);
        return;
    }
    if (fn_804439A4(lbl_80593BE8)) {
        return;
    }
    if (Controller_GetActor(self)->v1D0(0.15f)) {
        self->v30(0xF);
        fn_80097CE8(*Controller_GetActor(self), 0xD, 0, 30.0f, 0, 7.5f, -1.0f);
    }
    fn_800C7BEC(self);
    self->fDC -= Clock_GetGameDelta(lbl_80593BE8) * 20.0f * fn_80085A04(Controller_GetActor(self)) * fn_80085A04(Controller_GetActor(self));
    self->fDC = self->fDC > -64.0f ? self->fDC : -64.0f;
    float drop = -(fn_800B1724(*Controller_GetActor(self))->z - self->fD8);
    if (drop > 50.0f && fn_8009AFC8(*Controller_GetActor(self)) != 0xC3) {
        fn_80097CE8(*Controller_GetActor(self), 0xC3, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    vel.z = self->fDC;
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
    if ((fn_800861EC(Controller_GetActor(self)) || fn_80085F7C(Controller_GetActor(self))) && fn_800CC148(self, 9) && fn_800D2CF8(self)) {
        if (fn_800861EC(Controller_GetActor(self))) {
            self->v30(0x25);
        } else {
            self->v30(0x17);
        }
        return;
    }
}

void Controller_Land(register ActorController *self, float vz)
{
    Vector stickDir;
    float stick;
    int sound;
    int landed = 0;
    int clip;
    if (fn_800CC6AC(self) == 7 && Controller_IsTimerActive(self)) {
        return;
    }
    fn_800CA8A0(self);
    fn_800BEAC0(self, 1);
    stick = fn_800CC1D4(self, 0, &stickDir);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    Ent &ground = *fn_8008529C(Controller_GetActor(self));
    float dot = Vector_Dot(&vel, fn_800B1750(*Controller_GetActor(self)));
    float drop = -(fn_800B1724(*Controller_GetActor(self))->z - self->fD8);
    float t = (-vz - 2.0f) / 20.0f;
    if (t < 0.0f) {
        t = 0.0f;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    if (&ground && gameThing_IsProp(&ground)) {
        float scale = drop * 0.1f + 1.0f;
        Vector dir;
        scale = scale >= 1.0f ? (scale <= 2.0f ? scale : 2.0f) : 1.0f;
        float dmg;
        if (Controller_IsPowered(self)) {
            dmg = fn_800B1884(*Controller_GetActor(self), 0xA6) * scale;
        } else {
            dmg = fn_800B1884(*Controller_GetActor(self), 0xA5) * scale;
        }
        Vector_Copy(&dir, &lbl_80593DF0);
        fn_800A2F94(&ground, Controller_GetActor(self), 7, 0, dmg, fn_800B1724(*Controller_GetActor(self)), &dir, 2.0f, 0);
    }
    if (drop > 50.0f) {
        float dmg = 500.0f;
        fn_8002FD50(Controller_GetActor(self), 0, 1, 0, dmg, 0, 0, 0, 1, 0.0f, 0, 0, 0xFF, 0xFF);
        return;
    }
    if (drop > 10.0f) {
        float k = (drop - 10.0f) * 0.025f;
        k = k < 1.0f ? k : 1.0f;
        float dmg = k * 30.0f;
        fn_8002FD50(Controller_GetActor(self), 0, 1, 0, dmg, 0, 0, 0, 1, 0.0f, 0, 0, 0xFF, 0xFF);
        if (fn_80085EEC(Controller_GetActor(self))) {
            return;
        }
        landed = 1;
        fn_80444F20(lbl_8064AA80, 0, 5, fn_800B1724(*Controller_GetActor(self)), 2.0f, fn_800B1CC8(*Controller_GetActor(self)), 0, 0, 0, 2);
    }
    Vector up(0.0f, 0.0f, 1.0f, 1.0f);
    Vector pos;
    Vector_Copy(&pos, fn_800B1724(*Controller_GetActor(self)));
    fn_803A0B74(lbl_8064AA80, 4, 0, 0, &pos, &up);
    if ((sound = fn_80086EDC(Controller_GetActor(self))) != 0xE) {
        fn_8010CDCC(*Controller_GetActor(self), 0x28, 0, sound, (unsigned int)(t * 1000.0f), 0, 0);
    }
    if (dot < 2.0f || stick < 0.7f) {
        Physics_ZeroVelocity(*Controller_GetActor(self));
        self->v30(2);
        if (Controller_GetHeld(self)) {
            if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xFA, 0, 30.0f, 0, 7.5f, -1.0f);
            } else if (fn_800A43A0(gameThing_AsProp(Controller_GetHeld(self)))) {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xCA, 0, 30.0f, 0, 7.5f, -1.0f);
            } else {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xD5, 0, 30.0f, 0, 7.5f, -1.0f);
            }
        } else if (Controller_IsPowered(self)) {
            clip = fn_80097CE8(*Controller_GetActor(self), 0x11, 0, 30.0f, 0, 7.5f, -1.0f);
        } else {
            clip = fn_80097CE8(*Controller_GetActor(self), 0xE, 0, 30.0f, 0, 7.5f, -1.0f);
        }
    } else {
        if (Controller_GetHeld(self)) {
            if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xF5, 0, 30.0f, 0, 7.5f, -1.0f);
            } else if (fn_800A43A0(gameThing_AsProp(Controller_GetHeld(self)))) {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xCD, 0, 30.0f, 0, 7.5f, -1.0f);
            } else {
                clip = fn_80097CE8(*Controller_GetActor(self), 0xD8, 0, 30.0f, 0, 7.5f, -1.0f);
            }
        } else if (Controller_IsPowered(self)) {
            clip = fn_80097CE8(*Controller_GetActor(self), 0x12, 0, 30.0f, 0, 7.5f, -1.0f);
        } else {
            clip = fn_80097CE8(*Controller_GetActor(self), 0xF, 0, fn_80086D54(Controller_GetActor(self)) * 3.1771247f, 0, 7.5f, -1.0f);
        }
        if (clip < 0) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
        }
        self->v30(4);
    }
    if (clip > 0) {
        Controller_StartTimer(self, clip);
    } else {
        fn_800CC3A4(self);
    }
    Ent *g = fn_8008529C(Controller_GetActor(self));
    if (g) {
        Controller_SetTimedValue(self, gameThing_GetHandle(*g), 0);
    }
    fn_800CC3F4(self, 0);
}

int fn_800C6FF8(register ActorController *self, int prev)
{
    self->flags &= ~0x1000000;
    Controller_SetFlying(self, 0);
    if (Controller_GetHeld(self)) {
        if (fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            fn_80097CE8(*Controller_GetActor(self), 0xF9, 1, 30.0f, 0, 7.5f, -1.0f);
        } else if (fn_800A43A0(gameThing_AsProp(Controller_GetHeld(self)))) {
            fn_80097CE8(*Controller_GetActor(self), 0xC9, 1, 30.0f, 0, 7.5f, -1.0f);
        } else {
            fn_80097CE8(*Controller_GetActor(self), 0xD4, 1, 30.0f, 0, 7.5f, -1.0f);
        }
    } else {
        fn_80097CE8(*Controller_GetActor(self), 0xB, 1, 30.0f, 0, 7.5f, -1.0f);
    }
    fn_8009AEC8(*Controller_GetActor(self), 0);
    self->f514 = fn_80086D54(Controller_GetActor(self));
    fn_8006348C(self, 0);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    self->fDC = vel.z;
    if (fn_800CE204(self)) {
        Controller_Attach(self, 0, 0);
    }
    Controller_SaveTakeoff(self);
    return 1;
}

void fn_800C72B0(register ActorController *self)
{
    float a;
    float b;
    int flags;

    fn_80446C30(fn_800CE5F4(self), 0.0f);
    a = fn_800BB078(self);
    b = fn_800BB158(self);
    fn_80446D88(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x16, 0) * a * Clock_GetRealDelta(lbl_80593BE8));
    fn_80446D28(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x17, 0) * b * Clock_GetRealDelta(lbl_80593BE8));
    flags = 0;
    if ((fn_800CC4E8(self) & 1) || (Controller_GetFlags(self) & 0x40))
        flags |= 0x9004;
    if (self->state == 7 || self->state == 5)
        flags |= 0x3020;
    if (self->state == 1)
        flags |= 0x400000;
    if (self->state == 7)
        flags |= 0x40;
    if (Controller_IsMoving(self) && !fn_800CC7CC(self))
        flags |= 0x40000;
    if (Controller_IsHolding(self)) {
        fn_80446DE8(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x13, 0) * fn_80433D20(lbl_8066C6C8, 0x43, 0));
        flags |= 0x2000200;
    }
    fn_800396A8(fn_800CE5F4(self), flags, 15.0f);
    fn_8003C69C(fn_800CE5F4(self));
}

void fn_800C753C(register ActorController *self)
{
    float a;
    float b;
    int flags;

    fn_80446C30(fn_800CE5F4(self), 0.0f);
    a = fn_800BB078(self);
    b = fn_800BB158(self);
    fn_80446D88(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x16, 0) * a * Clock_GetRealDelta(lbl_80593BE8));
    fn_80446D28(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x16, 0) * b * Clock_GetRealDelta(lbl_80593BE8));
    flags = 0x18;
    if (Controller_IsMoving(self) && !fn_800CC7CC(self))
        flags |= 0x40000;
    fn_800396A8(fn_800CE5F4(self), flags, 15.0f);
    fn_8003C69C(fn_800CE5F4(self));
}

__asm__(".section .rodata\n\t.float 0.0, 90.0, 50.0, -50.0, 15.0, 160.0, 15.0, 180.0, 15.0\n\t.text");

void fn_800C76B8(register ActorController *self)
{
    float a;
    float b;

    a = fn_800BB078(self);
    b = fn_800BB158(self);
    if (fn_800CC7FC(self) && (a != 0.0f || b != 0.0f))
        fn_800CD43C(self, 0);
    Vector away;
    Vector_Sub(&away, fn_800B1724(*Controller_GetActor(self)), fn_80430F74(fn_800CE5F4(self)));
    away.z = 0.0f;
    Vector_Normalize(&away);
    Vector facing;
    Vector_Copy(&facing, fn_800B1750(*Controller_GetActor(self)));
    float dot = Vector_Dot(&away, &facing);
    if (dot < -0.7f) {
        fn_80446C58(fn_800CE5F4(self), -60.0f);
        fn_80446C30(fn_800CE5F4(self), 180.0f);
    } else {
        fn_80446C58(fn_800CE5F4(self), -10.0f);
        fn_80446C30(fn_800CE5F4(self), 0.0f);
    }
    fn_80446D88(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x16, 0) * a * Clock_GetRealDelta(lbl_80593BE8));
    fn_80446D28(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x17, 0) * b * Clock_GetRealDelta(lbl_80593BE8));
    int flags = 0x18;
    if (!fn_800CC7CC(self)) {
        if (Controller_IsMoving(self))
            flags |= 0x40000;
        else if (fn_800CC7FC(self))
            flags |= 0x40040;
    }
    fn_800396A8(fn_800CE5F4(self), flags, 15.0f);
    fn_8003C69C(fn_800CE5F4(self));
}

void fn_800C79CC(register ActorController *self)
{
    float a;
    float b;

    a = fn_800BB078(self);
    b = fn_800BB158(self);
    fn_80446CD4(fn_800CE5F4(self), a * 70.0f);
    fn_80446C80(fn_800CE5F4(self), b * 90.0f >= -90.0f ? (b * 90.0f <= 90.0f ? b * 90.0f : 90.0f) : -90.0f);
}

void fn_800C7AD4(register ActorController *self)
{
    float a;
    float b;

    a = fn_800BB078(self);
    b = fn_800BB158(self);
    fn_80446D88(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x16, 0) * a * Clock_GetRealDelta(lbl_80593BE8));
    fn_80446D28(fn_800CE5F4(self), fn_80433D20(lbl_8066C6C8, 0x17, 0) * b * Clock_GetRealDelta(lbl_80593BE8));
    fn_8003B268(fn_800CE5F4(self));
    fn_8003C69C(fn_800CE5F4(self));
}

void fn_800C7BEC(register ActorController *self)
{
    if (!fn_800CE5B0(self))
        return;
    if (fn_80432708((void *)fn_800CE298(self)) && fn_800CE5F4(self))
        fn_800347D4(fn_800CE5F4(self), 0, 0);
}

void fn_800C7C8C(register ActorController *self, float f, int keepTurn)
{
    float speed = fn_80085A04(Controller_GetActor(self));
    Vector dir;
    float stick = fn_800CC1D4(self, 0, &dir);
    if (Controller_IsAI(self) && fn_80446EB8(fn_80085980(Controller_GetActor(self))))
        Vector_Copy(&dir, fn_80446EE4(fn_80085980(Controller_GetActor(self))));
    if (!keepTurn)
        fn_800C9108(self);
    Vector vel;
    Vector want;
    float len;
    float max = self->f514 * fn_80085A04(Controller_GetActor(self));
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    Vector_AddScaled(&want, &vel, &dir, stick * 20.0f * Clock_GetGameDelta(lbl_80593BE8));
    if (Vector_Dot(&want, fn_800B1750(*Controller_GetActor(self))) < -0.3f)
        memset(&want, 0, 0x10);
    Vector flat;
    float z = vel.z;
    want.z = 0.0f;
    len = fn_804340B8(&flat, &want);
    if (len > max)
        Vector_Scale(&want, &flat, max);
    want.z = z;
    Physics_SetVelocity(*Controller_GetActor(self), &want);
    if (len > 0.5f && Vector_Dot(&flat, fn_800B1750(*Controller_GetActor(self))) > -0.3f)
        Controller_TurnTo(self, &flat, fn_800B1884(*Controller_GetActor(self), 0x42), 0);
    Controller_SaveTakeoff(self);
}

void fn_800C7F98(register ActorController *self, unsigned int ms)
{
    self->fB8 += ms;
    self->fBC += ms;
    self->fC0 += ms;
}

void Controller_StartTimedMove(register ActorController *self, Vector *to, float time)
{
    Vector_Sub(&self->vec20, to, fn_800B1724(*Controller_GetActor(self)));
    self->f30 = 0.0f;
    self->f34 = 1.0f / time;
    self->f38 = 0.0f;
    self->flags |= 8;
}

void Controller_StepTimedMove(register ActorController *self)
{
    Vector pos;
    float step = Clock_GetGameDelta(lbl_80593BE8) * self->f34;
    self->f30 += step;
    if (self->f30 >= 1.0f) {
        self->flags &= ~8;
        step -= self->f30 - 1.0f;
        self->f30 = 1.0f;
    }
    fn_800B16D8(*Controller_GetActor(self), &pos);
    Vector_AddScaledTo(&pos, (float *)&self->vec20, step);
    if (!fn_800B13A8(*Controller_GetActor(self)) && !Physics_IsKeyframed(*Controller_GetActor(self))
        && fn_80048EBC(self->vB8(), &pos, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0)) {
        self->flags &= ~8;
        self->f30 = 1.0f;
    }
    fn_800B1694(*Controller_GetActor(self), &pos);
    fn_80065E10(*Controller_GetActor(self), &pos);
}

void fn_800C82A8(register ActorController *self, Vector *to, float time, float turn)
{
    Vector_Sub(&self->vec20, to, fn_800B1724(*Controller_GetActor(self)));
    self->f30 = 0.0f;
    self->f34 = 1.0f / time;
    self->f38 = 0.0f;
    self->flags |= 8;
    self->f38 = turn;
}

void fn_800C8358(register ActorController *self)
{
    Vector pos;
    float step = Clock_GetGameDelta(lbl_80593BE8) * self->f34;
    self->f30 += step;
    if (self->f30 >= 1.0f) {
        self->flags &= ~8;
        step -= self->f30 - 1.0f;
        self->f30 = 1.0f;
    }
    fn_800B16D8(*Controller_GetActor(self), &pos);
    Vector_AddScaledTo(&pos, (float *)&self->vec20, step);
    if (fn_800B13A8(*Controller_GetActor(self)) || Physics_IsKeyframed(*Controller_GetActor(self))
        || !fn_80048EBC(self->vB8(), &pos, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0)) {
        fn_800B1694(*Controller_GetActor(self), &pos);
        fn_80065E10(*Controller_GetActor(self), &pos);
    }
    if (self->f38 != 0.0f) {
        Vector dir;
        Vector_RotateZ(&dir, fn_800B1750(*Controller_GetActor(self)), self->f38 * step);
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
    }
}

void Controller_Attach(register ActorController *self, Ent *thing, int owner)
{
    if (self->f480 && self->f480 != thing && !fn_800B1D78(self->f480))
        fn_800A3CC8(self->f480, 0, 0);
    self->f480 = thing;
    if (thing && !fn_800B1D78(thing)) {
        fn_800A3CC8(thing, Controller_GetActor(self), owner ? owner : (int)fn_800B24AC(*thing));
        fn_800B16D8(*thing, &self->vec520);
    }
}

void fn_800C86B8(register ActorController *self, int kind)
{
    void *p;

    if (!fn_800CE5B0(self))
        return;
    p = fn_80426AB0(&lbl_80552110) ? (void *)fn_800CE5F4(self) : fn_8043289C(&lbl_80552110);
    if (!p)
        return;
    switch (kind) {
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x75:
    case 0x7D:
        fn_8003DBF0(p, fn_80433D70(lbl_8066C6C8, 0x2C, 0), fn_80433D20(lbl_8066C6C8, 0x2D, 0), 1);
        break;
    case 0x66:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x73:
    case 0x76:
    case 0x7E:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
        fn_8003DBF0(p, fn_80433D70(lbl_8066C6C8, 0x2E, 0), fn_80433D20(lbl_8066C6C8, 0x2F, 0), 1);
        break;
    case 0x72:
    case 0x7F:
        fn_8003DBF0(p, fn_80433D70(lbl_8066C6C8, 0x2E, 0), fn_80433D20(lbl_8066C6C8, 0x2F, 0), 1);
        fn_8003D9C4(p, 200.0f, 0.0f, 300, -1, 0);
        break;
    default:
        fn_8003DBF0(p, 100, 0.2f, 1);
        break;
    }
}

int fn_800C88E0(register ActorController *self, void *a, int b, void *c, int d)
{
    if (Controller_GetState(self) == 1)
        return 0;
    if (!fn_8006348C(self, 0))
        return 0;
    self->v130(0x6C, a, c, 1.0f, 0, 0, 0, 0);
    return 1;
}

int fn_800C89BC(register ActorController *self, void *a, void *b, int c)
{
    if (Controller_GetState(self) == 1)
        return 0;
    if (!fn_8006348C(self, 0))
        return 0;
    self->v130(0x6F, a, b, 1.0f, 0, 0, 0, 0);
    return 1;
}

int fn_800C8A94(register ActorController *self, Vector *face)
{
    if (Controller_GetState(self) == 1)
        return 0;
    if (!fn_8006348C(self, 0))
        return 0;
    if (face)
        gameThing_FacePoint(*Controller_GetActor(self), face);
    self->f404 = 1.0f;
    self->v130(0x7F, 0, 0, 1.0f, 0, 0, 0, 0);
    return 1;
}

int fn_800C8B94(register ActorController *self, int a, float f, Vector *dir, float g, int c)
{
    if (Controller_GetState(self) == 1)
        return 0;
    if (!fn_8006348C(self, 0))
        return 0;
    gameThing_FaceAway(*Controller_GetActor(self), dir);
    self->v130(0x7F, 0, 0, 1.0f, 0, 0, 0, 0);
    return 1;
}

int fn_800C8C8C(register ActorController *self, int a, int b, int c, int d)
{
    return 0;
}

int fn_800C8CCC(register ActorController *self, int motion, float h, int a, Vector *at)
{
    Vector p;
    Vector off;
    if (!fn_800980C4(*Controller_GetActor(self), motion, &off, -1))
        return 0;
    void *world = self->vB8();
    if (!world)
        return 0;
    Vector base;
    if (at)
        Vector_Copy(&base, at);
    else
        fn_800B16D8(*Controller_GetActor(self), &base);
    Vector_Copy(&p, &base);
    p.z += (off.z + h) * 0.5f;
    if (fn_80048EBC(world, &p, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    Vector_Copy(&p, &base);
    p.z += off.z + h;
    if (fn_80048EBC(world, &p, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    p.x += off.x * 0.5f;
    p.y += off.y * 0.5f;
    if (fn_80048EBC(world, &p, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    Vector_Add(&p, &base, &off);
    p.z += h;
    if (fn_80048EBC(world, &p, 0, 0, Controller_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    if (!fn_80085300(Controller_GetActor(self), &p, 0.9f, 0.5f, 0))
        return 0;
    return 1;
}

void fn_800C9108(register ActorController *self)
{
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    float z = vel.z;
    vel.z = 0.0f;
    float along = Vector_Dot(&vel, &self->vec500);
    along = along >= 0.0f ? (along <= self->f510 ? along : self->f510) : 0.0f;
    Vector_Scale(&vel, &self->vec500, along);
    vel.z = z;
    Physics_SetVelocity(*Controller_GetActor(self), &vel);
}

void Controller_SaveTakeoff(register ActorController *self)
{
    Physics_GetVelocity(*Controller_GetActor(self), &self->vec500);
    self->vec500.z = 0.0f;
    self->f510 = Vector_NormalizeLen(&self->vec500);
    if (self->f510 < 0.1f) {
        self->f510 = 0.0f;
        Vector_Copy(&self->vec500, fn_800B1750(*Controller_GetActor(self)));
    }
}

void fn_800C92C4(register ActorController *self)
{
    if (self->f534)
        self->f534 = 0;
}

int fn_800C9300(register ActorController *self)
{
    int r = Controller_Suspend(self);
    switch (self->state) {
    case 7:
        Physics_ZeroVelocity(*Controller_GetActor(self));
        self->v30(5);
        break;
    case 2:
    case 3:
    case 4:
        Physics_ZeroVelocity(*Controller_GetActor(self));
        fn_8009AEC8(*Controller_GetActor(self), 0);
        fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        break;
    case 5: {
        Vector vel;
        Physics_GetVelocity(*Controller_GetActor(self), &vel);
        vel.x = vel.y = 0.0f;
        Physics_SetVelocity(*Controller_GetActor(self), &vel);
        break;
    }
    default:
        Physics_ZeroVelocity(*Controller_GetActor(self));
        break;
    }
    return r;
}

void fn_800C949C(register ActorController *self)
{
    self->f428 = 0;
    return;
}

Ent *fn_800C94C8(register ActorController *self)
{
    Query q;
    Ent *cand;
    Ent *best;
    fn_8004E9C8(&q);
    if (!Controller_GetActor(self) || !fn_800B1CC8(*Controller_GetActor(self)) || Controller_IsHolding(self))
        return 0;
    fn_800CE158(self, 0);
    fn_80434C88(&q);
    fn_80434CDC(&q, 2);
    fn_80434CDC(&q, 8);
    fn_80434D18(&q, Controller_GetActor(self));
    fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), 3.0f, fn_800B1CC8(*Controller_GetActor(self)));
    best = 0;
    Vector v0;
    float bestScore;
    float score;
    float f;
    unsigned int i;
    bestScore = 99999.9f;
    for (i = 0; i < q.count; i++) {
        cand = (Ent *)(Actor *)fn_80434C2CT(&q.slot[i]);
        if (!cand || !gameThing_IsActorK(cand) || !fn_800F5CC8(self, gameThing_AsActorK(cand), 0))
            continue;
        score = q.slot[i].dist;
        if (gameThing_IsProp(cand) && !fn_8008572C(Controller_GetActor(self), gameThing_AsProp(cand))) {
            if (q.slot[i].dist > 1.0f || fn_8008582C(Controller_GetActor(self)))
                continue;
            score = score + 200.0f;
        }
        Vector v2;
        if (fn_800B24AC(*cand))
            fn_80434BA4(&v2, fn_80318E84(fn_800B24AC(*cand)));
        else
            Vector_Copy(&v2, fn_800B1724(*cand));
        Vector v3;
        Vector_Sub(&v3, &v2, fn_800B1724(*Controller_GetActor(self)));
        v3.z = 0.0f;
        Vector_Normalize(&v3);
        f = Vector_Dot(&v3, fn_800B1750(*Controller_GetActor(self)));
        if (f < fn_800B1884(*Controller_GetActor(self), 0xF4))
            continue;
        score = score - f * 100.0f;
        if (score < bestScore) {
            bestScore = score;
            best = cand;
        }
    }
    return best;
}

struct Reach {
    float x, y, z; // distance, facing, height
};

void fn_80034CE4(Controller *c, int handle);
int fn_80086374(void *actor);
int fn_80095608(void *thing);
int fn_80434900(GameState *g);
void fn_80094BD0(GameState *g);
Actor *fn_8043492C(GameState *g);
void fn_80094C64(GameState *g);
void fn_80434CB0(Query *q);
void fn_80434D40(Query *q, int on);
void fn_80446A2C(Query *q, int on);
Slot *fn_8004E334(Query *q);
Ent *fn_80434C2C(Slot *s);
Actor *gameThing_FromHandleA(int handle) __asm__("gameThing_FromHandle");
void *memcpy(void *dst, const void *src, unsigned int n);
void *HitRegions_Find(Ent &actor);
void fn_80068578(void *p, int a, int b);
void fn_803934E4(Ent &actor, int on);
void fn_8003FC9C(int handle);
int fn_8003F61C(int handle);
int Controller_SkipToImpact(void *self);
void Physics_SetKeyframed(Ent &actor, int a);
void Physics_DisableCollision(Ent &actor, void *thing);
int fn_80085FAC(void *actor);
Ent *gameThing_AsActorE(void *thing) __asm__("gameThing_AsActor");
void fn_800E673C(void *self, int a, int b, void *target, Vector *at, Vector *dir, int c, int d);
void fn_800F0C70(void *self, int a, int b, int c, int d);
int fn_800417D4(void *actor);

__asm__(".section .rodata\n\t.float 40.0\n\t.float 8.0\n\t.text");

void Controller_SetTarget(register ActorController *self, Ent *target, int b)
{
    if (target)
        self->f420 = gameThing_GetHandle(*target);
    else
        self->f420 = 0;
    if (b && fn_800CE5B0(self) && fn_800CE5F4(self))
        fn_80034CE4(fn_800CE5F4(self), self->f420);
}

void fn_800C9968(register ActorController *self, Reach *p, Reach *q)
{
    p->z = 6.0f;
    switch (self->state) {
    case 3:
        p->x = 8.0f;
        p->y = 0.7f;
        break;
    case 2:
        p->x = 8.0f;
        p->y = 0.6f;
        break;
    case 4:
        p->x = 10.0f;
        p->y = 0.75f;
        break;
    case 5:
    case 0x17:
        p->x = 12.0f;
        p->y = 0.7f;
        p->z = 8.0f;
        break;
    default:
        p->x = 8.0f;
        p->y = 0.6f;
    }
    if (Controller_IsHolding(self) || fn_80086374(Controller_GetActor(self))) {
        p->x = p->x + 6.0f;
        p->z = p->z + 0.5f;
    }
    q->x = p->x * 1.35f;
    q->y = -1.0f;
    q->z = p->z * 1.75f;
}

void fn_800C9B70(register ActorController *self, Ent *thing, Reach *out)
{
    Vector d;
    Vector_Sub(&d, fn_800B1724(*thing), fn_800B1724(*Controller_GetActor(self)));
    out->z = ABS(d.z);
    out->x = Vector_NormalizeLen(&d);
    d.z = 0.0f;
    Vector_Normalize(&d);
    out->y = Vector_Dot(&d, fn_800B1750(*Controller_GetActor(self)));
}

int fn_800C9C7C(Reach *a, Reach *b, int far)
{
    float k = 1.0f;
    k = far ? 1.5f : 1.0f;
    if (a->x > b->x * k)
        return 0;
    k = far ? 1.5f : 1.0f;
    if (a->z > b->z * k)
        return 0;
    if (b->y > -1.0f) {
        k = far ? 0.85f : 1.0f;
        if (a->y < b->y * k)
            return 0;
    }
    return 1;
}

int fn_800C9DBC(register ActorController *self, Ent *thing, Reach *p, Reach *q)
{
    if (!thing)
        return 0;
    if (gameThing_IsActor(thing) && fn_80085EEC(gameThing_AsActor(*thing)))
        return 0;
    fn_800C9B70(self, thing, q);
    int far = fn_80095608(thing) || gameThing_IsActor(thing) && fn_80085D3C(gameThing_AsActor(*thing));
    if (!fn_800C9C7C(q, p, far))
        return 0;
    q->x = q->x * 0.8f;
    q->z = q->z * 0.8f > 0.1f ? q->z * 0.8f : 0.1f;
    q->y = q->y * 1.1f >= -1.0f ? (q->y * 1.1f <= 1.0f ? q->y * 1.1f : 1.0f) : -1.0f;
    return 1;
}

Actor *Controller_GetTarget(register ActorController *self)
{
    if (self->f420)
        return gameThing_FromHandleA(self->f420);
    else
        return 0;
}

void fn_800CA034(register ActorController *self, int v)
{
    if (fn_80434900(&lbl_80552110) == 2) {
        fn_80094BD0(&lbl_80552110);
        if (fn_8043492C(&lbl_80552110) == Controller_GetActor(self))
            fn_80094C64(&lbl_80552110);
        Controller_SetTarget(self, fn_8043492C(&lbl_80552110), v);
        return;
    }
    Reach a;
    Reach b;
    fn_800C9968(self, &a, &b);
    Ent *target = 0;
    Reach c;
    Actor *cur = Controller_GetTarget(self);
    if (fn_800C9DBC(self, cur, &b, &c))
        target = cur;
    else
        memcpy(&c, &a, sizeof(Reach));
    Ent *fallback = 0;
    Reach d;
    memcpy(&d, &b, sizeof(Reach));
    Query q;
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CB0(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    if (!Controller_IsAI(self)) {
        fn_80434D40(&q, 1);
        fn_80446A2C(&q, 0);
    } else {
        fn_80434D40(&q, 0);
        fn_80446A2C(&q, 1);
    }
    fn_80434D18(&q, Controller_GetActor(self));
    fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), d.x * 1.5f, fn_800B1CC8(*Controller_GetActor(self)));
    Slot *node;
    while ((node = fn_8004E334(&q)) != 0) {
        Ent *thing = fn_80434C2C(node);
        Reach e;
        fn_800C9B70(self, thing, &e);
        int far = fn_80095608(thing) || gameThing_IsActor(thing) && fn_80085D3C(gameThing_AsActor(*thing));
        if (!fn_800C9C7C(&e, &c, far))
            continue;
        target = thing;
        memcpy(&c, &e, sizeof(Reach));
    }
    if (!target)
        target = fallback;
    Controller_SetTarget(self, target, v);
}

int fn_800CA3AC(register ActorController *self, int state)
{
    return 0;
}

int fn_800CA3E0(register ActorController *self)
{
    return self->f190;
}

inline int sn_return_decl2(int a) { return a; }

float fn_800CA414(register ActorController *self)
{
    return 1.0f;
}

int fn_800CA440(register ActorController *self)
{
    if (Controller_IsTimerActive(self))
        return 0;
    if (self->state == 7 || self->state == 5)
        return 0;
    return 1;
}

void fn_800CA4C0(register ActorController *self, unsigned int ms)
{
    Controller_StartTimer(self, ms);
    if (self->state != 2)
        self->v30(2);
}

void fn_800CA540(register ActorController *self)
{
    fn_800CC3A4(self);
}

void fn_800CA578(register ActorController *self, int a, int b)
{
    int list[2];
    memset(list, -1, sizeof(list));
    unsigned short n = 0;
    if (fn_800CE334(self))
        list[n++] = 1;
    if (fn_800CE360(self))
        list[n++] = 2;
    fn_801A57F4(fn_8009AD80(*Controller_GetActor(self)), 0xE, a, b, fn_800B1668(*Controller_GetActor(self)), 1, list, n);
}

void fn_800CA6B4(register ActorController *self, int a, int *out)
{
    if (a == 0)
        *out = 0;
    else if (a == 2)
        *out = 2;
    else if (!fn_800CE334(self))
        *out = 1;
    else
        *out = 2;
}

void fn_800CA754(register ActorController *self)
{
    self->f564 = 1;
    void *p = HitRegions_Find(*Controller_GetActor(self));
    if (p)
        fn_80068578(p, 9, 0);
}

void fn_800CA7C4(register ActorController *self)
{
    self->f564 = 0;
    void *p = HitRegions_Find(*Controller_GetActor(self));
    if (p)
        fn_80068578(p, 9, 1);
}

int Controller_IsAirborne(register ActorController *self)
{
    return (self->flags & 0x80000000) || !(fn_800CC4E8(self) & 2);
}

void fn_800CA8A0(register ActorController *self)
{
    Vector_Copy(&self->vec440, fn_800B1750(*self->actor));
    self->flags &= ~0x1000000;
}

int fn_800CA8F8(register ActorController *self, int state)
{
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    fn_803934E4(*Controller_GetActor(self), 1);
    self->flags &= ~0x80000000;
    Controller_SetReplaying(self, 1);
    self->f55C = 0;
    Ragdoll_End(Controller_GetActor(self));
    return 1;
}

int fn_800CA9E8(register ActorController *self, int state)
{
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    fn_8003FC9C(gameThing_GetHandle(*Controller_GetActor(self)));
    Controller_SetReplaying(self, 0);
    return 1;
}

void fn_800CAA6C(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    if (Controller_IsTimerActive(self)) {
        if (self->f10 & 2) {
            fn_800BE228(self);
            Physics_ZeroVelocity(*Controller_GetActor(self));
        } else {
            fn_800BDFFC(self);
        }
        if (Controller_IsTimerActive(self)) {
            switch (fn_8009B04C(*Controller_GetActor(self))) {
            case 0x37:
            case 0x38:
            case 0x48:
            case 0x4A:
            case 0xAC:
            case 0xAD:
            case 0xAE:
            case 0xB3:
            case 0xB4:
            case 0xB5:
                if (fn_800C4D70(self, 1, 0.0f, 0) && !Controller_SkipToImpact(self)) {
                    fn_800CC540(self);
                    Vector vel;
                    Physics_GetVelocity(*Controller_GetActor(self), &vel);
                    Controller_Land(self, vel.z);
                }
                break;
            }
        }
    }
    if (!fn_8003F61C(gameThing_GetHandle(*Controller_GetActor(self)))) {
    } else {
        int f18 = 0;
        if (self->f10 & 0x400) {
            Ent *thing = gameThing_AsActorE(Controller_GetTarget(self));
            Vector vel;
            if (thing && gameThing_IsActor(thing)) {
                Physics_SetPosition(*thing, fn_800B1724(*Controller_GetActor(self)));
                Physics_GetVelocity(*Controller_GetActor(self), &vel);
                Physics_SetVelocity(*thing, &vel);
            }
        }
    }
}

int fn_800CACCC(register ActorController *self, void *ch, int type, int value, int extra)
{
    Vector at;
    switch (type) {
    case 5:
        if (fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x15, 1, &at, 0))
            fn_800E673C(self, 1, 0, Controller_GetTarget(self), &at, fn_800B1750(*Controller_GetActor(self)), 0, 0);
        break;
    case 0x1F:
        if (fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x15, 2, &at, 0))
            fn_800E673C(self, 1, 0, Controller_GetTarget(self), &at, fn_800B1750(*Controller_GetActor(self)), 0, 0);
        break;
    case 0x20:
        if (fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x13, 2, &at, 0))
            fn_800E673C(self, 1, 0, Controller_GetTarget(self), &at, fn_800B1750(*Controller_GetActor(self)), 0, 0);
        break;
    case 0x21:
        if (fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), 0x13, 1, &at, 0))
            fn_800E673C(self, 1, 0, Controller_GetTarget(self), &at, fn_800B1750(*Controller_GetActor(self)), 0, 0);
        break;
    case 4:
        fn_800F0C70(self, 1, 0, 0, 0);
        break;
    case 0x59: {
        Actor &t = *Controller_GetTarget(self);
        if (&t && gameThing_IsActor(&t) && Actor_GetController(&t) && fn_800417D4(&t)) {
            if (value) {
                self->f10 |= 0x400;
                Actor_GetController(&t)->f10 |= 2;
            } else {
                self->f10 &= ~0x400;
                Actor_GetController(&t)->f10 &= ~2;
            }
        }
        break;
    }
    case 0x40: {
        Clip *clip = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (clip) {
            self->flags |= 0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, clip, 0.0f, 30.0f / clip->f28, 1);
            fn_8010D050(Controller_GetActor(self), 0x1F, 0xC9, 0x1F4, 0, 0, 0);
        }
        break;
    }
    case 0x41: {
        Clip *clip = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (clip) {
            self->flags &= ~0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, clip, 1.0f, 30.0f / clip->f28, 1);
            fn_8010D050(Controller_GetActor(self), 0x20, 0xC9, 0x1F4, 0, 0, 0);
        }
        break;
    }
    default:
        return 0;
    }
    return 1;
}

int fn_800CB25C(register ActorController *self, int state)
{
    Controller_SetMoving(self, 0);
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    fn_800C059C(self);
    self->f55C = 0;
    return 1;
}

__asm__(".section .rodata\n\t.float 0.0\n\t.text");

void fn_800CB324(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    fn_800C7BEC(self);
    fn_800BDFFC(self);
    Vector v;
    float d = fn_800CC1D4(self, 0, &v);
    if (d > 0.1f)
        self->v30(2);
    if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
        return;
    if (fn_800CC0BC(self, 1) && fn_800F0328(self))
        return;
}

int fn_800CB454(register ActorController *self, int state)
{
    Physics_SetKeyframed(*Controller_GetActor(self), 1);
    Controller_SetMoving(self, 0);
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Controller_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    fn_800C059C(self);
    self->f55C = 0;
    return 1;
}

__asm__(".section .rodata\n\t.float 0.0\n\t.text");

void fn_800CB534(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    fn_800C7BEC(self);
    fn_800BDE44(self);
    Vector v;
    float d = fn_800CC1D4(self, 0, &v);
    if (d > 0.1f)
        self->v30(2);
    if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
        return;
    if (fn_800CC0BC(self, 1) && fn_800F0328(self))
        return;
}

int fn_800CB664(register ActorController *self, int state)
{
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    return 1;
}

int fn_800CB6C4(register ActorController *self, int state)
{
    return 1;
}

void fn_800CB6F8(register ActorController *self)
{
    if (fn_804439A4(lbl_80593BE8))
        return;
    fn_800C7BEC(self);
    fn_800BDFFC(self);
    if (!Controller_IsTimerActive(self))
        self->v30(2);
}

int fn_800CB7A0(register ActorController *self)
{
    if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
        return 0;
    if (Controller_IsHolding(self)) {
        if (Controller_GetActor(self)->v1D0(0.15f)) {
            if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
                return 1;
            if (fn_800CC0BC(self, 1) || fn_800CC0BC(self, 6)) {
                Controller_ThrowHeld(self);
                return 1;
            }
            if (!fn_800CC148(self, 0)) {
                Vector v;
                float d = fn_800CC1D4(self, 0, &v);
                if (d > 0.1f) {
                    Controller_StartTimer(self, 0);
                    fn_8009AEC8(*Controller_GetActor(self), 0);
                    self->v30(4);
                    return 1;
                }
            }
        }
        return 0;
    }
    if (Controller_GetActor(self)->v1D0(0.15f) || fn_8009B04C(*Controller_GetActor(self)) == 0x95) {
        if (fn_800CC0BC(self, 0x12) && fn_800DF03C(self, 0, 0))
            return 1;
        if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
            return 1;
        if (fn_800CC0BC(self, 1) && fn_800F0328(self))
            return 1;
        if (fn_800CC148(self, 0xC) && fn_800E4048(self))
            return 1;
        if (fn_800CC148(self, 0xB) && Controller_GetState(self) != 0x22 && !Controller_IsHolding(self)) {
            self->v30(0xE);
            return 1;
        }
        if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
            return 1;
        if (!fn_800CC148(self, 0)) {
            Vector v;
            float d = fn_800CC1D4(self, 0, &v);
            if (d > 0.1f) {
                Controller_StartTimer(self, 0);
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(4);
                return 1;
            }
        } else {
            Controller_StartTimer(self, 0);
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(0x15);
            return 1;
        }
    } else {
        if (fn_800CC148(self, 9) && fn_800CBF20(self)) {
            if (fn_800861EC(Controller_GetActor(self)))
                self->v30(0x25);
            else
                self->v30(0x17);
            fn_800CC3A4(self);
            return 1;
        }
        if (fn_800CC0BC(self, 0x12) && Controller_TryAirThrow(self, 0))
            return 1;
        if (fn_800CC0BC(self, 2)) {
            self->f10 |= 0x40;
            Controller_TryJumpAttack(self, 0);
            return 1;
        }
    }
    return 0;
}

void fn_800CBE1C(register ActorController *self, Ent *thing)
{
    Physics_DisableCollision(*Controller_GetActor(self), thing);
    self->f3F0 = gameThing_GetHandle(*thing);
    self->flags |= 0x800000;
}

void fn_800CBE8C(register ActorController *self)
{
    if (!self->f3F0)
        return;
    self->flags &= ~0x800000;
    Ent *thing = gameThing_FromHandle(self->f3F0);
    if (!thing)
        return;
    Physics_EnableCollision(*Controller_GetActor(self), thing);
    self->f3F0 = 0;
}

int fn_800CBF20(register ActorController *self)
{
    if (fn_80085FAC(Controller_GetActor(self)))
        return 1;
    if (!Controller_IsHolding(self) && (fn_80085F7C(Controller_GetActor(self)) || fn_800861EC(Controller_GetActor(self))))
        return 1;
    return 0;
}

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

inline int sn_return_decl3(int a) { return a; }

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

int Controller_IsTimerActive(register Controller *self)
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

unsigned int Controller_GetFlags(register Controller *self)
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

Actor *Controller_GetActor(register Controller *self)
{
    return self->actor;
}

int Controller_IsAI(register Controller *self)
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

int Controller_GetState(register Controller *self)
{
    return self->state;
}

int Controller_IsMotionEnding(register Controller *self)
{
    return self->flags & 0x1;
}

int Controller_IsMoving(register Controller *self)
{
    return self->flags & 0x10;
}

int Controller_IsTimedMove(register Controller *self)
{
    return self->flags & 0x8;
}

int Controller_HasSkippedToImpact(register Controller *self)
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

int Controller_IsInvulnerable(register Controller *self)
{
    return self->flags & 0x80000;
}

int Controller_IsRooted(register Controller *self)
{
    return self->flags & 0x100000;
}

int Controller_IsUninterruptible(register Controller *self)
{
    return self->flags & 0x200000;
}

int Controller_CanCancel(register Controller *self)
{
    return self->flags & 0x4000;
}

int fn_800CC8EC(register Controller *self)
{
    return Controller_GetState(self) == 0x8 || Controller_GetState(self) == 0x9 || Controller_GetState(self) == 0xA;
}

int fn_800CC96C(register Controller *self)
{
    return Controller_GetState(self) == 0x19 || Controller_GetState(self) == 0x1A;
}

int Controller_IsBlocking(register Controller *self)
{
    return self->flags & 0x100;
}

int fn_800CCA08(register Controller *self)
{
    return Controller_GetState(self) == 0x16;
}

int Controller_IsFlying(register Controller *self)
{
    return self->flags & 0x200;
}

int Controller_IsPowered(register Controller *self)
{
    return self->flags & 0x400;
}

int Controller_IsPowerStanding(register Controller *self)
{
    return self->flags & 0x40000000;
}

int fn_800CCAE8(register Controller *self)
{
    return Controller_GetState(self) == 0x1E;
}

int fn_800CCB38(register Controller *self)
{
    return Controller_GetState(self) == 0x8;
}

int fn_800CCB88(register Controller *self)
{
    return Controller_GetState(self) == 0x21;
}

int fn_800CCBD8(register Controller *self)
{
    return Controller_GetState(self) == 0x7;
}

int Controller_IsDown(register Controller *self)
{
    return self->flags & 0x8000 || fn_8009B04C(*Controller_GetActor(self)) == 0x7E || fn_8009B04C(*Controller_GetActor(self)) == 0x7D;
}

int fn_800CCCBC(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    int last = fn_8009AFC8(*Controller_GetActor(self));
    return last == 0x58 || last == 0x59 || last == 0x5A || last == 0x56 || last == 0x2E || last == 0x36 || clip == 0x5C;
}

int fn_800CCD8C(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return clip > 0x64 && clip <= 0x98;
}

int fn_800CCE00(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return clip == 0xC8 || clip == 0xD3;
}

int fn_800CCE78(register Controller *self)
{
    return Controller_GetState(self) == 0xD && self->flags & 0x2000000 && self->flags & 0x4000000;
}

int fn_800CCEEC(register Controller *self)
{
    return Controller_GetState(self) == 0xD && self->flags & 0x2000000 && !(self->flags & 0x4000000);
}

int fn_800CCF60(register Controller *self)
{
    return self->flags & 0x8000000;
}

int fn_800CCF90(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return clip == 0x72 || (clip > 0x7E && clip <= 0x9E);
}

int fn_800CD014(register Controller *self)
{
    return Controller_GetState(self) == 0x18;
}

int fn_800CD064(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return Controller_GetState(self) == 0xB && clip > 0x9E && clip <= 0xBC;
}

int fn_800CD0EC(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return Controller_GetState(self) == 0xC && clip > 0xA5 && clip <= 0xBF;
}

int fn_800CD174(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return (Controller_GetState(self) == 0xC && clip > 0xA8 && clip <= 0xAB) || (clip > 0xB5 && clip <= 0xB9);
}

int fn_800CD21C(register Controller *self)
{
    return Controller_GetState(self) == 0xC || Controller_GetState(self) == 0xD;
}

int Controller_IsReplaying(register Controller *self)
{
    return self->flags & 0x20000000;
}

int fn_800CD2B8(register Controller *self)
{
    return self->flags & 0x10000000;
}

int fn_800CD2E8(register Controller *self)
{
    int clip = fn_8009B04C(*Controller_GetActor(self));
    return Controller_GetState(self) == 0xC && clip == 0x50;
}

void Controller_SetMotionEnding(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x1;
    } else {
        self->flags &= ~0x1;
    }
}

void Controller_SetAttacking(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x2;
    } else {
        self->flags &= ~0x2;
    }
}

void Controller_SetMoving(register Controller *self, register int on)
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

void Controller_SetBlocking(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x100;
    } else {
        self->flags &= ~0x100;
    }
}

void Controller_SetDown(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x8000;
    } else {
        self->flags &= ~0x8000;
    }
}

void Controller_SetFlying(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x200;
    } else {
        self->flags &= ~0x200;
    }
}

void Controller_SetPowered(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x400;
    } else {
        self->flags &= ~0x400;
    }
}

void Controller_SetUninterruptible(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x200000;
    } else {
        self->flags &= ~0x200000;
    }
}

void Controller_SetInvulnerable(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x80000;
    } else {
        self->flags &= ~0x80000;
    }
}

void Controller_SetReplaying(register Controller *self, register int on)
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

void Controller_SetRooted(register Controller *self, register int on)
{
    if (on) {
        self->flags |= 0x100000;
    } else {
        self->flags &= ~0x100000;
    }
}

void Controller_SetSkippedToImpact(register Controller *self, register int on)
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

void Controller_AllowCancel(register Controller *self)
{
    self->flags |= 0x4000;
}

void Controller_DenyCancel(register Controller *self)
{
    self->flags &= ~0x4000;
}

int Controller_IsSuspended(register Controller *self)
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

void Controller_SetHeld(register Controller *self, register int handle, register int b, register int notify)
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
    return gameThing_FromHandleV(self->fE8);
}

int fn_800CD974(register Controller *self)
{
    return self->fE8 != 0;
}

Actor *Controller_GetHeld(register Controller *self)
{
    return gameThing_FromHandleA(self->fF0);
}

int fn_800CD9F4(register Controller *self)
{
    return self->fF0;
}

int Controller_IsHolding(register Controller *self)
{
    if (self->fF0 && !gameThing_FromHandleV(self->fF0)) {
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

void *fn_800CDD30(register Controller *self)
{
    return (void *)1;
}

int fn_800CDD58(register Controller *self)
{
    return self->fB0;
}

void Controller_SetTimedValue(register Controller *self, register int a, register int ms)
{
    self->fB0 = a;
    self->fB4 = Clock_GetGameMs(lbl_80593BE8) + ms;
}

void Controller_RegisterState(register int id, register ChangeFn enter, register StateFn update, register StateFn run, register const char *name, register ChangeFn exit, register EventFn events, register StateFn contact)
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

void Controller_HandleEvent(register ActorController *self, register void *ch, register int type, register int value, register int extra)
{
    if (lbl_8066A160[self->state].events) {
        if ((self->*lbl_8066A160[self->state].events)(ch, type, value, extra)) {
            return;
        }
    }
    Controller_DefaultEvent(self, ch, type, value, extra);
}

void *fn_800CE0FC(register ActorController *self)
{
    if (self->f424) {
        return gameThing_FromHandleV(self->f424);
    } else {
        return 0;
    }
}

void fn_800CE158(register ActorController *self, register void *e)
{
    if (e) {
        self->f424 = gameThing_GetHandleV(e);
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

Ent *fn_800CE204(register ActorController *self)
{
    return self->f480;
}

void *fn_800CE230(register ActorController *self)
{
    return &self->vec920;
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
    Controller_CreateCharacterBody(self);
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
    Controller_RegisterStates();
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

Controller *fn_800CE5F4(register ActorController *self)
{
    return fn_80085B1C(self->actor);
}

inline void sn_label_decl3() { clear:; }

void fn_800CE638(void)
{
    fn_800CBFE8(1, 65535);
}
}
static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800CE638;
