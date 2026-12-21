// The controller: constructors, turning, the held object, state registration and reset (docs/controller.md row 5).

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
    virtual void v10(Controller *owner);
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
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
    float fD8;
    float fDC;
    char padE0[4];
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
    char pad418[0x18];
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
    void fn_800BFF08() __asm__("fn_800BFF08");
    void fn_800BFFC8() __asm__("fn_800BFFC8");
    void fn_800C00AC() __asm__("fn_800C00AC");
    void fn_800C0F48() __asm__("fn_800C0F48");
    void fn_800C3B44() __asm__("fn_800C3B44");
    void fn_800C3D9C() __asm__("fn_800C3D9C");
    void fn_800C3E74() __asm__("fn_800C3E74");
    void fn_800C40A8() __asm__("fn_800C40A8");
    void fn_800C440C() __asm__("fn_800C440C");
    void fn_800C4CA4() __asm__("fn_800C4CA4");
    void fn_800C509C() __asm__("fn_800C509C");
    void fn_800C57B8() __asm__("fn_800C57B8");
    void fn_800C5A84() __asm__("fn_800C5A84");
    void fn_800C5F18() __asm__("fn_800C5F18");
    void fn_800C60A4() __asm__("fn_800C60A4");
    void fn_800C6FF8() __asm__("fn_800C6FF8");
    void fn_800C72B0() __asm__("fn_800C72B0");
    void fn_800C753C() __asm__("fn_800C753C");
    void fn_800C76B8() __asm__("fn_800C76B8");
    void fn_800C8C8C() __asm__("fn_800C8C8C");
    void fn_800CA8F8() __asm__("fn_800CA8F8");
    void fn_800CA9E8() __asm__("fn_800CA9E8");
    void fn_800CAA6C() __asm__("fn_800CAA6C");
    void fn_800CB25C() __asm__("fn_800CB25C");
    void fn_800CB324() __asm__("fn_800CB324");
    void fn_800CB454() __asm__("fn_800CB454");
    void fn_800CB534() __asm__("fn_800CB534");
    void fn_800CB664() __asm__("fn_800CB664");
    void fn_800CB6C4() __asm__("fn_800CB6C4");
    void fn_800CB6F8() __asm__("fn_800CB6F8");
    void fn_800CED68() __asm__("fn_800CED68");
    void fn_800CEF80() __asm__("fn_800CEF80");
    void fn_800CF058() __asm__("fn_800CF058");
    void fn_800CF27C() __asm__("fn_800CF27C");
    void fn_800CF378() __asm__("fn_800CF378");
    void fn_800CF3CC() __asm__("fn_800CF3CC");
    void fn_800CFBDC() __asm__("fn_800CFBDC");
    void fn_800CFC54() __asm__("fn_800CFC54");
    void fn_800CFD2C() __asm__("fn_800CFD2C");
    void fn_800D0454() __asm__("fn_800D0454");
    void fn_800D0544() __asm__("fn_800D0544");
    void fn_800D05BC() __asm__("fn_800D05BC");
    void fn_800D199C() __asm__("fn_800D199C");
    void fn_800D1BEC() __asm__("fn_800D1BEC");
    void fn_800D23E0() __asm__("fn_800D23E0");
    void fn_800D244C() __asm__("fn_800D244C");
    void fn_800D25CC() __asm__("fn_800D25CC");
    void fn_800D2C98() __asm__("fn_800D2C98");
    void fn_800D2DA8() __asm__("fn_800D2DA8");
    void fn_800D3DC0() __asm__("fn_800D3DC0");
    void fn_800D4870() __asm__("fn_800D4870");
    void fn_800D4DCC() __asm__("fn_800D4DCC");
    void fn_800D4F20() __asm__("fn_800D4F20");
    void fn_800D569C() __asm__("fn_800D569C");
    void fn_800D579C() __asm__("fn_800D579C");
    void fn_800D58B0() __asm__("fn_800D58B0");
    void fn_800D5BC0() __asm__("fn_800D5BC0");
    void fn_800D5C54() __asm__("fn_800D5C54");
    void fn_800D6974() __asm__("fn_800D6974");
    void fn_800D6AFC() __asm__("fn_800D6AFC");
    void fn_800D7370() __asm__("fn_800D7370");
    void fn_800D73B0() __asm__("fn_800D73B0");
    void fn_800D7CDC() __asm__("fn_800D7CDC");
    void fn_800D875C() __asm__("fn_800D875C");
    void fn_800D8D00() __asm__("fn_800D8D00");
    void fn_800DA5F8() __asm__("fn_800DA5F8");
    void fn_800DBF1C() __asm__("fn_800DBF1C");
    void fn_800E1570() __asm__("fn_800E1570");
    void fn_800E2788() __asm__("fn_800E2788");
    void fn_800E3720() __asm__("fn_800E3720");
    void fn_800E3934() __asm__("fn_800E3934");
    void fn_800E3FC8() __asm__("fn_800E3FC8");
    void fn_800E4268() __asm__("fn_800E4268");
    void fn_800E44DC() __asm__("fn_800E44DC");
    void fn_800E4F3C() __asm__("fn_800E4F3C");
    void fn_800E50AC() __asm__("fn_800E50AC");
    void fn_800E5308() __asm__("fn_800E5308");
    void fn_800E592C() __asm__("fn_800E592C");
    void fn_800EA2F8() __asm__("fn_800EA2F8");
    void fn_800EB3DC() __asm__("fn_800EB3DC");
    void fn_800ECD1C() __asm__("fn_800ECD1C");
    void fn_800ECE1C() __asm__("fn_800ECE1C");
    void fn_800ED448() __asm__("fn_800ED448");
    void fn_800ED808() __asm__("fn_800ED808");
    void fn_800EEE48() __asm__("fn_800EEE48");
    void fn_800F02E8() __asm__("fn_800F02E8");
    void fn_800F0780() __asm__("fn_800F0780");
    void fn_800F095C() __asm__("fn_800F095C");
    void fn_800F0A3C() __asm__("fn_800F0A3C");
    void fn_800F1D8C() __asm__("fn_800F1D8C");
    void fn_800F218C() __asm__("fn_800F218C");
    void fn_800F21C0() __asm__("fn_800F21C0");
    void fn_800F25D8() __asm__("fn_800F25D8");
    void fn_800F2780() __asm__("fn_800F2780");
    void fn_800F30E8() __asm__("fn_800F30E8");
    void fn_800F3254() __asm__("fn_800F3254");
    void fn_800F3384() __asm__("fn_800F3384");
    void fn_800F3AE0() __asm__("fn_800F3AE0");
    void fn_800F4030() __asm__("fn_800F4030");
    void fn_800F4110() __asm__("fn_800F4110");
    void fn_800F4338() __asm__("fn_800F4338");
    void fn_800F66C8() __asm__("fn_800F66C8");
    void fn_800F6960() __asm__("fn_800F6960");
    void fn_800F7E90() __asm__("fn_800F7E90");
    void fn_800F8334() __asm__("fn_800F8334");
    void fn_800F8710() __asm__("fn_800F8710");
    void fn_800F8798() __asm__("fn_800F8798");
    void fn_800F8C34() __asm__("fn_800F8C34");
    void fn_800F90CC() __asm__("fn_800F90CC");
    void fn_800F924C() __asm__("fn_800F924C");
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
    int fn_800E1788(void *ch, int type, int value, int extra) __asm__("fn_800E1788");
    int fn_800E4FCC(void *ch, int type, int value, int extra) __asm__("fn_800E4FCC");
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

struct Clip {
    char pad0[0x28];
    float f28;
};

struct Model {
    char pad0[0xB0];
    char *fB0;
};

struct Slot {
    char pad0[0x30];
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
    char pad[0x75C];
};

extern GameState lbl_80552110; // the game-state object G
extern char lbl_80593BE8[]; // the clock
extern StateEntry lbl_8066A160[38];
extern char lbl_804F54B0[], lbl_804F5348[]; // Controller's and ActorController's vtables
extern int lbl_8066B818;
extern int lbl_8066B81C;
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
Model *fn_8009AD80(Ent &actor);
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
void fn_800CC278(void *self, int a);
int fn_800CCC28(void *self);
void fn_800CD3F4(void *self, int on);
void fn_800CD55C(void *self, int on);
int fn_800CD804(void *self);
int fn_800CD9F4(void *self);
int fn_800CDA20(void *self);
void fn_800CDDD8(int id, StateFn enter, StateFn update, StateFn run, const char *name, StateFn exit, EventFn events, StateFn contact);
void fn_800CDF4C(int id, int a);
void fn_800CE158(void *self, void *thing);
void *fn_800CE5B0(void *self);
Controller *fn_800CE5F4(void *self);
void fn_800D93CC(void);
void fn_800E8474(void *self);
Ent *fn_800C94C8(void *self);
int fn_800F64F0(void *self, void *thing, int a);

void Vector_Set(Vector *v, float x, float y, float z);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
float Vector_Dot(Vector *a, Vector *b);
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
void fn_80446460(int p, int a);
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
void fn_8005A828(Ent &actor, Vector *p);
void fn_80063BCC(Ent &actor, int flag);
void fn_80066A48(Ent &actor, void *thing);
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
void fn_801A57F4(void *model, int kind, int a, int b, Matrix *world, int c, int d, int e);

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
    Actor *target = fn_800CD9B0(self);
    if (!target || gameThing_IsDisabled(target)) {
        if (target) {
            fn_80066A48(*Entity_GetActor(self), target);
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
    if (fn_8009B270(held) != Entity_GetActor(self)) {
        return;
    }
    if (!fn_800CC60C(self) && gameThing_IsProp(held) && fn_800A4468(gameThing_AsProp(held))) {
        fn_8044674C(fn_8009AD80(*(Ent *)held), 1);
    }
    Matrix hand;
    fn_8042D7B0(&hand);
    fn_801A4F78(fn_8009AD80(*Entity_GetActor(self)), 8, 2, &hand, fn_800B1668(*Entity_GetActor(self)));
    Model *model = fn_8009AD80(*(Ent *)held);
    void *grip = fn_801A4E5C(model, self->f138);
    Matrix out;
    fn_8042D7B0(&out);
    if (!grip) {
        Vector fwd;
        Vector_Init(&fwd);
        Vector_RotateZ(&fwd, (Vector *)hand.m[1], self->f13C);
        Matrix_FromForward(&out, &fwd);
        Vector_Copy((Vector *)out.m[3], (Vector *)hand.m[3]);
    } else {
        if (gameThing_IsProp(held) && fn_800A4130(gameThing_AsProp(held))) {
            Matrix_Copy(&out, &hand);
        } else {
            Vector rot;
            Vector_Init(&rot);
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
    Sector *sector = fn_8004DCA0(fn_800B1CC8(*Entity_GetActor(self)), out.m[3]);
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
        if (fn_800CC60C(self)) {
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
    if (index >= fn_801A4B84(fn_8009AD80(*Entity_GetActor(self)), 0xE) || !fn_801A5104(fn_8009AD80(*Entity_GetActor(self)), 0xE, index, out, fn_800B1668(*Entity_GetActor(self)))) {
        Vector_Copy(out, fn_800B1724(*Entity_GetActor(self)));
        if (!fn_800CCC28(self)) {
            out->z += gameThing_GetHeight(*Entity_GetActor(self)) * 0.5f;
        }
    }
}

void fn_800BAF24(register Controller *self, int a, int b)
{
    fn_801A57F4(fn_8009AD80(*Entity_GetActor(self)), 0xE, a, b, fn_800B1668(*Entity_GetActor(self)), 0, 0, 0);
}

void fn_800BAFB0(register Controller *self, int a, int *out)
{
    *out = a;
}

void fn_800BAFE4(register Controller *self)
{
    fn_80063BCC(*Entity_GetActor(self), 0);
}

void fn_800BB02C(register Controller *self, int on)
{
    fn_800B2590(*Entity_GetActor(self), on);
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
    return fn_800B24AC(*Entity_GetActor(self));
}

void fn_800BB288(register Controller *self, float a)
{
}

void fn_800BB2AC(register Controller *self, float a)
{
}

void fn_800BB2D0(void)
{
    fn_800CDDD8(0x0, 0, 0, 0, "Invalid", 0, 0, 0);
    fn_800CDDD8(0x1, &ActorController::fn_800BFF08, &ActorController::fn_800BFFC8, &ActorController::fn_800C72B0, "Dead", &ActorController::fn_800C00AC, &ActorController::fn_800C0114, 0);
    fn_800CDDD8(0x2, &ActorController::fn_800C40A8, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Stand", &ActorController::fn_800C440C, &ActorController::fn_800C3658, 0);
    fn_800CDDD8(0x3, &ActorController::fn_800C3E74, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Walk", 0, 0, &ActorController::fn_800C8C8C);
    fn_800CDDD8(0x4, &ActorController::fn_800C3B44, &ActorController::fn_800C0F48, &ActorController::fn_800C72B0, "Run", &ActorController::fn_800C3D9C, 0, &ActorController::fn_800C8C8C);
    fn_800CDDD8(0x7, &ActorController::fn_800C4CA4, &ActorController::fn_800C509C, &ActorController::fn_800C72B0, "Jump", &ActorController::fn_800C57B8, &ActorController::fn_800C5618, 0);
    fn_800CDDD8(0x5, &ActorController::fn_800C6FF8, &ActorController::fn_800C5A84, &ActorController::fn_800C72B0, "Fall", 0, 0, 0);
    fn_800CDDD8(0x6, &ActorController::fn_800C5F18, &ActorController::fn_800C60A4, &ActorController::fn_800C72B0, "Flail", 0, 0, 0);
    fn_800CDDD8(0x8, &ActorController::fn_800D0454, &ActorController::fn_800D05BC, &ActorController::fn_800C753C, "WallClimb", &ActorController::fn_800D0544, &ActorController::fn_800D10D0, 0);
    fn_800CDDD8(0x9, &ActorController::fn_800CED68, &ActorController::fn_800CF058, &ActorController::fn_800C76B8, "LedgeHang", &ActorController::fn_800CEF80, &ActorController::fn_800CF4FC, 0);
    fn_800CDDD8(0xA, &ActorController::fn_800CF27C, &ActorController::fn_800CF3CC, &ActorController::fn_800C72B0, "PullUp", &ActorController::fn_800CF378, 0, 0);
    fn_800CDDD8(0x17, &ActorController::fn_800D2DA8, &ActorController::fn_800D3DC0, &ActorController::fn_800C72B0, "Flying", &ActorController::fn_800D4870, &ActorController::fn_800D4970, 0);
    fn_800CDDD8(0x19, &ActorController::fn_800D199C, &ActorController::fn_800D1BEC, &ActorController::fn_800C753C, "WallRunHoriz", &ActorController::fn_800D23E0, 0, 0);
    fn_800CDDD8(0x1A, &ActorController::fn_800D244C, &ActorController::fn_800D25CC, &ActorController::fn_800C753C, "WallRunVert", &ActorController::fn_800D2C98, 0, 0);
    fn_800CDDD8(0x1B, &ActorController::fn_800CFBDC, &ActorController::fn_800CFD2C, &ActorController::fn_800C753C, "Wallflip", &ActorController::fn_800CFC54, &ActorController::fn_800D0020, 0);
    fn_800CDDD8(0xB, &ActorController::fn_800DA5F8, &ActorController::fn_800DBF1C, &ActorController::fn_800C72B0, "Melee", &ActorController::fn_800E1570, &ActorController::fn_800E1788, &ActorController::fn_800E2788);
    fn_800CDDD8(0x11, &ActorController::fn_800E3720, &ActorController::fn_800E3934, &ActorController::fn_800C72B0, "DiveAttack", &ActorController::fn_800E3FC8, &ActorController::fn_800E1788, &ActorController::fn_800E2788);
    fn_800CDDD8(0x15, &ActorController::fn_800E4268, &ActorController::fn_800E44DC, &ActorController::fn_800C72B0, "Block", &ActorController::fn_800E4F3C, &ActorController::fn_800E4FCC, 0);
    fn_800CDDD8(0x16, &ActorController::fn_800E50AC, &ActorController::fn_800E5308, &ActorController::fn_800C72B0, "SuperBlock", &ActorController::fn_800E592C, &ActorController::fn_800E4FCC, 0);
    fn_800CDDD8(0x18, &ActorController::fn_800F0780, &ActorController::fn_800F095C, &ActorController::fn_800C72B0, "Ranged", &ActorController::fn_800F0A3C, &ActorController::fn_800E1788, 0);
    fn_800CDDD8(0xC, &ActorController::fn_800EA2F8, &ActorController::fn_800EB3DC, &ActorController::fn_800C72B0, "HitReaction", &ActorController::fn_800ECD1C, &ActorController::fn_800EA408, &ActorController::fn_800ECE1C);
    fn_800CDDD8(0xD, &ActorController::fn_800ED448, &ActorController::fn_800ED808, &ActorController::fn_800C72B0, "HugeReaction", &ActorController::fn_800F02E8, &ActorController::fn_800EE060, &ActorController::fn_800EEE48);
    fn_800CDDD8(0xE, &ActorController::fn_800F1D8C, &ActorController::fn_800F21C0, &ActorController::fn_800C72B0, "Strafe", &ActorController::fn_800F218C, &ActorController::fn_800F257C, 0);
    fn_800CDDD8(0xF, &ActorController::fn_800F25D8, &ActorController::fn_800F2780, &ActorController::fn_800C72B0, "Prone", &ActorController::fn_800F30E8, &ActorController::fn_800F31BC, 0);
    fn_800CDDD8(0x1C, &ActorController::fn_800F3254, &ActorController::fn_800F3384, &ActorController::fn_800C72B0, "Dodge", &ActorController::fn_800F3AE0, &ActorController::fn_800F3C2C, 0);
    fn_800CDDD8(0x1D, &ActorController::fn_800F4030, &ActorController::fn_800F4110, &ActorController::fn_800C72B0, "Prone", &ActorController::fn_800F4338, &ActorController::fn_800F436C, 0);
    fn_800CDDD8(0x13, &ActorController::fn_800F66C8, &ActorController::fn_800F6960, &ActorController::fn_800C72B0, "PickUpObject", &ActorController::fn_800F7E90, &ActorController::fn_800F7F88, 0);
    fn_800CDDD8(0x14, &ActorController::fn_800F8334, &ActorController::fn_800F8710, &ActorController::fn_800C72B0, "MoveToPickUp", &ActorController::fn_800F8798, &ActorController::fn_800F87CC, 0);
    fn_800CDDD8(0x12, &ActorController::fn_800F8C34, &ActorController::fn_800F90CC, &ActorController::fn_800C72B0, "ThrowObject", &ActorController::fn_800F924C, &ActorController::fn_800F97F4, 0);
    fn_800CDDD8(0x1E, &ActorController::fn_800D4DCC, &ActorController::fn_800D4F20, &ActorController::fn_800C72B0, "Swing", &ActorController::fn_800D569C, &ActorController::fn_800D532C, &ActorController::fn_800D5C54);
    fn_800CDDD8(0x21, &ActorController::fn_800D579C, &ActorController::fn_800D58B0, &ActorController::fn_800C72B0, "Zipline", &ActorController::fn_800D5BC0, &ActorController::fn_800D5DC8, &ActorController::fn_800D5C54);
    fn_800CDDD8(0x22, &ActorController::fn_800D6974, &ActorController::fn_800D6AFC, &ActorController::fn_800C72B0, "WirePickup", &ActorController::fn_800D7370, &ActorController::fn_800D73F0, &ActorController::fn_800D73B0);
    fn_800CDDD8(0x23, &ActorController::fn_800CA8F8, &ActorController::fn_800CAA6C, &ActorController::fn_800C72B0, "Replay", &ActorController::fn_800CA9E8, &ActorController::fn_800CACCC, 0);
    fn_800CDDD8(0x1F, &ActorController::fn_800CB25C, &ActorController::fn_800CB324, &ActorController::fn_800C72B0, "Animtest", 0, 0, &ActorController::fn_800C8C8C);
    fn_800CDDD8(0x20, &ActorController::fn_800CB454, &ActorController::fn_800CB534, &ActorController::fn_800C72B0, "Animscrub", 0, 0, &ActorController::fn_800C8C8C);
    fn_800CDDD8(0x24, &ActorController::fn_800CB664, &ActorController::fn_800CB6F8, &ActorController::fn_800C72B0, "PlayAnim", &ActorController::fn_800CB6C4, 0, 0);
    fn_800CDDD8(0x25, &ActorController::fn_800D7CDC, &ActorController::fn_800D875C, &ActorController::fn_800C72B0, "Hover", &ActorController::fn_800D8D00, &ActorController::fn_800D8DF8, 0);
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
    fn_800CD55C(self, 0);
    fn_800C98BC(self, 0, 1);
    self->f480 = 0;
    self->state = 3;
    if (fn_800CE5B0(self)) {
        fn_80096F40(fn_800CE5B0(self), 1.0f, 0.0f);
    }
    fn_800CC278(self, 0);
    if (fn_800CE5B0(self) && fn_800CE5F4(self)) {
        fn_80446460(fn_800CE5F4(self)->f3A0, 1);
    }
    fn_8009AEC8(*Entity_GetActor(self), 0);
    fn_80097CE8(*Entity_GetActor(self), 1, 1, 30.0f, 0, 7.5f, -1.0f);
    fn_800CD3F4(self, 0);
    self->f488 = 0.0f;
    fn_8044667C(fn_8009AD80(*Entity_GetActor(self))->fB0 + 0x94, 0, 0.0f, 0.0f, 0);
    fn_800B9C28(self);
    char *anim = fn_8009AF80(*Entity_GetActor(self));
    void *set = fn_8009AE00(*Entity_GetActor(self));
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

void fn_800BD2D0(register ActorController *self, unsigned int ms)
{
    self->fB8 = Clock_GetGameMs(lbl_80593BE8) + (unsigned int)((float)ms / fn_80085A04(Entity_GetActor(self)));
}

void fn_800BD3A8(register ActorController *self, unsigned int ms)
{
    self->fBC = Clock_GetGameMs(lbl_80593BE8) + (unsigned int)((float)ms / fn_80085A04(Entity_GetActor(self)));
}

int fn_800BD480(register ActorController *self)
{
    Ent *target;
    Vector v;

    Vector_Init(&v);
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
    Vector_Init(&pos);
    if (!Entity_GetActor(self) || !fn_800B1CC8(*Entity_GetActor(self))) {
        return 0;
    }
    if (fn_800CDA20(self)) {
        return 0;
    }
    fn_800B16D8(*Entity_GetActor(self), &pos);
    pos.z += gameThing_GetHeight(*Entity_GetActor(self)) / 2.0f;
    fn_80434C88(&q);
    fn_80434CDC(&q, 2);
    fn_80434CDC(&q, 8);
    fn_80434D18(&q, Entity_GetActor(self));
    if (!fn_8004E4B4(&q, &pos, 8.5f, fn_800B1CC8(*Entity_GetActor(self)))) {
        return 0;
    }
    found = fn_80050568(gameThing_AsActor(*Entity_GetActor(self)), &q, 8.0f);
    if (found) {
        if (!gameThing_IsProp(found)) {
            return 0;
        }
        Vector dir;
        Vector_Init(&dir);
        Vector from;
        Vector_Init(&from);
        Vector to;
        Vector_Init(&to);
        Vector_Copy(&from, fn_800B1724(*Entity_GetActor(self)));
        Vector_Copy(&to, fn_800B1724(*found));
        from.z = 0.0f;
        to.z = 0.0f;
        Vector_Sub(&dir, &from, &to);
        Vector_Normalize(&dir);
        if (Vector_Dot(fn_800B1750(*Entity_GetActor(self)), &dir) > 0.0f) {
            return 0;
        }
        fn_800CE158(self, found);
        fn_8005A828(*Entity_GetActor(self), fn_800B1724(*found));
        self->flags |= 0x8000000;
        self->v30(0x22);
        return 1;
    }
    return 0;
}

int fn_800BD86C(register ActorController *self, void *ch, int type, int value, int extra)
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
}
