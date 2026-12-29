// Combat states: the combat log, Melee, DiveAttack, Block, hits, reactions, Ranged, Strafe, Prone, Dodge and the
// attack volumes, then the static initializer and _GLOBAL_.I (docs/combat.md rows 2-11).

inline int sn_return_decl(int a) { return a; }

// .rodata 0x8048D350-0x8048D5A0: only "invalid" is read
__asm__(".section .rodata\n\t.balign 8\n\t.type font_names,@object\nfont_names:\n"
        "\t.asciz \"UI/eafont0\"\n\t.balign 4\n"
        "\t.asciz \"UI/eafont1\"\n\t.balign 4\n"
        "\t.asciz \"UI/eafont3\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt0\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt1\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt3\"\n\t.balign 4\n"
        "\t.asciz \"Eurostile LT Std\"\n\t.balign 4\n"
        "\t.asciz \"Eurostile LT Std Condensed\"\n\t.balign 4\n"
        "\t.asciz \"EAS SansCondensed\"\n\t.balign 4\n"
        "\t.size font_names,0x8C\n"
        "\t.type invalid_name,@object\ninvalid_name:\n\t.asciz \"invalid\"\n\t.size invalid_name,8\n"
        "\t.type debris_names,@object\ndebris_names:\n"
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
        "\t.size debris_names,0x1BC\n\t.text");

class Vector
{
public:
    float x, y, z, w;
    Vector();
    Vector(float x, float y, float z, float w) __asm__("Float4_Init");
} __attribute__((aligned(8)));

class Vec4
{
public:
    float x, y, z, w;
    Vec4(float x, float y, float z, float w);
} __attribute__((aligned(8)));

class Ent
{
public:
    int f0;
    char *GetString(int id) __asm__("fn_800ACD20");
    int IsAlive() __asm__("gameThing_GetHandle");
};

class ActorBase : public Ent
{
public:
    char pad4[0x2C];
    unsigned int f30;
    char pad34[0xC8];
    char name[0x9C]; // +0xFC
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(Vector *out, int mode);
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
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
    char pad19C[0x304 - 0x19C];
    unsigned int f304;
    unsigned int f308; // ACTOR_ABILITIES
    char pad30C[0x3DC - 0x30C];
    int f3DC;
};

struct Prop {
    char pad0[0x2D4];
    int f2D4;
    int f2D8;
};

class ActorSub : public Actor
{
public:
    int pad;
};

class Actor60
{
public:
    void clearX();
};

class Actor1F0
{
public:
    void clear();
};

struct Handle {
    char pad0[0x28];
    float f28; // clip length (30.0f / f28 is the rate)
    char pad2C[0xC8 - 0x2C];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(Vector *pos, int z); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(int a, int b); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53(int a, int b);
    virtual void s54(); virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58();
};

struct HandleSub : Handle {
    int pad;
};

class Controller // 0x3B0 bytes
{
public:
    char pad0[5];
    unsigned char b5;
    char pad6[2];
    unsigned char state; // +0x8
    char pad9[3];
    unsigned int fC;
    unsigned int f10;
    char pad14[4];
    unsigned int f18;
    char pad1C[0x3C - 0x1C];
    int f3C;
    char pad40[0xB8 - 0x40];
    unsigned int fB8; // a time on the Clock_GetGameMs clock
    char padBC[0xC4 - 0xBC];
    unsigned int fC4;
    int fC8; // ms spent in SuperBlock
    unsigned int fCC; // when HitReaction began
    int fD0;          // handle of what caused the reaction
    unsigned int fD4; // no dodge before this Clock_GetGameMs time
    float fD8;
    float fDC;
    unsigned int fE0; // a time on the Clock_GetGameMs clock
    Ent *actor;       // +0xE4
    char padE8[0x394 - 0xE8];
    Handle *f394;
    Handle *f398;
    Handle *f39C;
    char pad3A0[4];
    Handle *f3A4; // the SuperBlock effect
    char pad3A8[4];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(int state);
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
    virtual void vB0(); virtual void *vB8();
    virtual void vC0(); virtual void vC8(); virtual void vD0(); virtual void vD8(); virtual void vE0();
    virtual void vE8(); virtual int vF0(); virtual void vF8(); virtual void v100(); virtual void v108();
    virtual void v110(); virtual void v118(); virtual void v120(); virtual void v128();
};

class ActorController;

struct Volume { // an attack volume (docs/characters.md section 4)
    ActorController *owner;
    unsigned int number;     // 1-7
    unsigned int started;    // time of the last test; 0 until the first
    int padC;
    Vector lastFrom;         // +0x10
    Vector lastTo;           // +0x20
    int hits[12];            // +0x30, targets already hit this activation
    unsigned short hitCount; // +0x60
    float cooldown;          // +0x64, until the next world hit
    unsigned short flags;    // +0x68, 1 on
    unsigned char worldHits; // +0x6A
    int fromKind;            // +0x6C
    int toKind;
    int fromIndex;
    int toIndex;             // +0x78
};

struct Fx {
    char pad0[0x10];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(Vector *v, int a, int b);
};

struct HkBody {
    int f0;
};

struct HkBodySub : HkBody {
    int pad;
};

struct HkRef { // 4 bytes, returned by value
    int f0;
    int fn_80436294() __asm__("fn_80436294");
};

class ActorController : public Controller // 0x960 bytes
{
public:
    virtual int v130(int motion, Vector *a, int b, float f, void *set, int id, int c, int d);
    virtual void v138(Vector *a, int b, int c, int d);
    char pad3B0[0x3EC - 0x3B0];
    char b3EC;
    char pad3ED[2];
    unsigned char b3EF;
    char pad3F0[4];
    unsigned int f3F4; // hit flags
    float f3F8;        // hit strength
    int f3FC;          // hit reaction
    int f400;          // the combo's next motion
    float f404;
    unsigned char b408;
    unsigned char b409;
    unsigned char b40A;
    unsigned char b40B;
    unsigned char b40C;
    int f410;
    float f414; // energy cost of the motion
    float f418; // rage points of the motion
    char pad41C[0x430 - 0x41C];
    Vector f430; // the point DiveAttack dives to
    char pad440[0x4E4 - 0x440];
    int f4E4; // id of the grabbed entity
    int f4E8;
    char pad4EC[0x534 - 0x4EC];
    void *f534;
    char pad538[0x55C - 0x538];
    unsigned int f55C; // in DiveAttack, when the actor stopped moving
    char pad560[0x580 - 0x560];
    Volume volumes[7];
};

struct Projectile {
    char pad0[0xBC];
    char name[4]; // +0xBC
};

struct LogLine {
    char text[0x60];
    int f60;
    unsigned int color; // +0x64
};

struct ClipEvent {
    int pad0;
    unsigned short kind; // +0x4
    char pad6[6];
};

class Key
{
public:
    float frame;
    short v[4];
    Vector value();
};

struct Track {
    int pad0;
    int channel;        // +0x4
    unsigned int count; // +0x8
    Key *keys;          // +0xC
};

class Matrix
{
public:
    float m[16];
    Matrix() __asm__("fn_8042D7B0");
};

struct Clip {
    char pad0[0x2C];
    unsigned int nTracks; // +0x2C
    Track *tracks;        // +0x30
    char pad34[0x3C - 0x34];
    unsigned int count; // +0x3C
    ClipEvent *entries; // +0x40
};

struct Channel {
    int f0;
    float time; // +0x4
    char pad8[0x1C - 0x8];
    Clip *clip; // +0x1C
    unsigned int *keys; // +0x20, each track's current key
};

struct Slot {
    char pad0[0x30];
} __attribute__((aligned(8)));

struct Query {
    char pad0[0x40];
    Slot slot[0x80];    // +0x40
    unsigned int count; // +0x1840
    char pad1844[0xC];
};

struct Contact {
    void *p0; // the two bodies
    void *p4;
    char pad8[8];
    void *p10;
    int pad14;
    float f18;
};

class Placement // a ray's hit record
{
public:
    Vector d[4];
    Placement();
};

class Segment
{
public:
    Vector d[4];
    Segment() __asm__("fn_80446A74");
};

class ObjEx // a sweep's result
{
public:
    char d[0xD0];
    ObjEx();
} __attribute__((aligned(8)));

class Body
{
public:
    char d[0x10];
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void v20(ObjEx *o, int mask, int z);
};

class VectorTriple // a ray
{
public:
    char pad0[0x40];
    VectorTriple(void *a, void *b, float s);
} __attribute__((aligned(8)));

struct Mgr {
    char pad0[0x78];
    int f78;
};

class HkShape
{
public:
    virtual void v08(); virtual void v10();
    virtual int v18();
};

class Global
{
public:
    char pad0[0x28];
    int unk28; // +0x28
};

struct State {
    char pad[0x75C];
};

enum Motion {
    MOTION_NONE = -1
};

extern "C" {
int lbl_8066BA80 = 0;
int lbl_8066BA84 = 1;          // attack volumes test bodies without sweeping them
void *lbl_8066BA88 = 0;        // log file
unsigned int lbl_8066BA8C = 0; // next slot
unsigned int lbl_8066BA90 = 0; // oldest slot
unsigned int lbl_8066BA94 = 0; // count
int lbl_8066BA98 = 0;          // enabled
int lbl_8066BA9C = 0;
int lbl_8066BAA0 = 0x33826;

float lbl_80552BE0[4] __attribute__((aligned(8))); // Float4s, set by the static initializer
float lbl_80552BF0[4] __attribute__((aligned(8)));
LogLine lbl_80552C00[10] __attribute__((aligned(8)));

extern const char invalid_name[];
extern char *lbl_8054F1F0[0x174]; // motion-state names, by motion id
extern void *lbl_8066D6DC;        // the overlay text object (docs/versus.md section 6)
extern State lbl_80552110;        // the game-state object G
extern Global *lbl_8066D654;
extern char lbl_8057217C[];
extern void *lbl_8066BE10;
extern char lbl_80593BE8[];
extern unsigned int lbl_8066C7D8;
extern int lbl_8066F060;
extern void *lbl_8066C6C8; // the GLOBALS record
extern char lbl_8064AA80[];
extern char lbl_80593DD0[];
extern Vector lbl_80593DE0; // up

int sprintf(char *dst, const char *fmt, ...);
char *strncpy(char *dst, const char *src, unsigned int n);
void stdFile_Printf(void *file, const char *fmt, ...);
Actor *Controller_GetActor(void *self);
Handle *fn_80393B28(Ent &actor, Handle *h);
int fn_800B91D0(void *self, const char *s, float x, float y, unsigned int color, int a, int font, int b);
int fn_800FE284(int index);
void fn_80101188(void *text, float height);
int fn_800ACD20(Ent &actor, int id);
Handle *fn_80393D0C(Ent &actor, int id, int a, int b);
void fn_800CC578(void *self, int a, int b);
void fn_800CC3CC(void *self);
void Controller_SetAttacking(void *self, int v);
void fn_800BB02C(void *self, int v);
void Physics_SetFriction(Ent &actor, float v);
void Physics_GetVelocity(Ent &actor, Vector *v);
Vector *fn_800B1724(Ent &actor);
Ent *Controller_GetTarget(void *self);
int fn_80095608(Ent &actor);
int fn_80085D3C(void *actor);
int gameThing_IsActor(void *actor);
void *gameThing_AsActor(void *c);
int gameThing_GetHandle(Ent &actor);
void fn_8003EE24(int id, int other, int a, int b);
char *fn_8009AF80(Ent &actor);
Clip *fn_804355C0(void *channel);
int fn_800B18EC(Ent &actor, int id);
float fn_800B1884(Ent &actor, int id);
Ent *Controller_GetHeld(void *self);
int gameThing_IsProp(void *c);
void *gameThing_AsProp(void *c);
float fn_800A4620(void *p);
int fn_800CC148(void *self, int id);
int fn_80086B6C(void *actor);
int fn_80084A60(void *actor, float f);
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
int Controller_HasSkippedToImpact(void *self);
void Physics_ZeroVelocity(Ent &actor);
void Controller_Land(void *self, float z);
int fn_80097CE8(Ent &actor, int a, int mode, float speed, void *set, float blend, float f);
void Controller_StartTimer(void *self, int handle);
int fn_800BEAC0(void *self, int v);
float Clock_GetGameDelta(void *p);
void fn_800D3398(void *self);
void fn_800BE638(void *self);
int fn_800861EC(void *actor);
void fn_8009AEC8(Ent &actor, int v);
ActorController *Actor_GetController(void *p);
int fn_800CCCBC(Controller &c);
int Controller_IsRooted(void *self);
void fn_800BE2F8(void *self, Vector *v);
Vector *fn_800B1750(Ent &actor);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
float Vector_NormalizeLen(Vector *v);
float Vector_Dot(Vector *a, Vector *b);
void gameThing_FaceDir(Ent &actor, Vector *dir);
int Controller_GetState(Controller &c);
void Physics_SetPosition(void *p, Vector *v);
void Physics_SetVelocity(void *p, Vector *v);
int fn_800CC0BC(void *self, int id);
int Controller_TryJump(void *self, int v);
int Controller_CanCancel(void *self);
int Controller_IsHolding(void *self);
float fn_800CC1D4(void *self, int id, Vector *v);
int fn_800CBF20(void *self);
void *gameThing_FromHandle(int handle);
void Physics_EnableCollision(Ent &actor, void *p);
int fn_80432844(State *g);
int fn_80432870(State *g);
void fn_800924BC(State *g);
int fn_8009AC68(void *actor);
unsigned int strlen(const char *s);
int fn_80171F8C();
int fn_800578E4(char *a, Global *b, void *c, void *d, int e, int f, int g);
void fn_80086410(void *actor);
void fn_8007EBE4(void *a, void *b);
int fn_8008606C(void *actor);
int fn_800860CC(void *actor);
int fn_800A4130(void *p);
void Vector_Copy(Vector *dst, Vector *src);
int Controller_IsAI(void *self);
int fn_80086374(void *actor);
void fn_800CE3F0(void *self);
int Controller_IsPowered(void *self);
int fn_80084B68(void *actor, float f);
void *fn_800CE5B0(void *self);
int fn_8043B31C(void *p);
void HandleList_Invoke(void *p, int v);
Vector *fn_8042FB28(Vector *v);
int gameThing_IsPlayerChar(void *c);
Actor *gameThing_AsPlayerChar(void *c);
int Controller_IsDown(Controller &c);
void Controller_SetTarget(void *self, void *thing, int b);
void *fn_8009AE00(Ent &actor);
Handle *fn_8008FCEC(void *set, int a, int b, float f);
Controller *fn_80085928(void *p);
void Vector_Normalize(Vector *v);
float fn_801BE3C4(float f);
int fn_804470BC(void *self, void *a, void *b, float v, float w, int mode);
void gameThing_FacePoint(Ent &actor, Vector *p);
int fn_80447460(void *p);
void fn_8004E9C8(Query *q);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int bit);
void fn_80434D40(Query *q, int v);
void fn_80434D18(Query *q, void *ignore);
void *fn_800B1CC8(Ent &actor);
void fn_8004E4B4(Query *q, Vector *pos, float r, void *world);
Ent *fn_80434C2C(Slot *s);
void fn_800B9CE8(void *a, int b, void *c, void *d);
Actor60 *fn_8009AF80A(Ent &actor) __asm__("fn_8009AF80");
ActorSub *fn_800E89B0A(void *self, float minDot, float radius, int useOwner, Vector *dir, int all) __asm__("Controller_FindTarget");
int fn_80085F4C(void *a);
int Controller_IsUninterruptible(void *c);
int fn_80085F1C(void *a);
int fn_800CCA08(void *c);
int fn_800CD85C(void *c);
int fn_800CE1B0(void *c);
int fn_800CD0EC(void *c);
int Controller_IsFlying(void *c);
int fn_8004AC84(Vector *a, Vector *b, int c, int id, int mask);
int fn_800866C0(void *a);
int fn_800CCF90(Controller &c);
float fn_80086730(void *a);
float fn_8008677C(void *a);
int Controller_IsBlocking(void *c);
void gameThing_FaceAway(void *e, Vector *dir);
void *gameThing_AsModel(void *e);
float fn_8008FD58(void *set, int motion);
void Physics_DisableCollision(Ent &a, void *e);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void *fn_800B24AC(Ent &e);
int fn_80048EBC(void *a, Vector *v, int b, void *c, int d, float f, int e);
void Controller_SetMotionEnding(Controller &c, int v);
void Controller_StartTimedMove(Controller &c, Vector *v, float f);
void Controller_SetUninterruptible(Controller &c, int v);
void Controller_SetInvulnerable(Controller &c, int v);
void fn_8019C514(void *p, int a, int b);
void fn_8009AF28(Ent &a);
void fn_8019C408(void *p);
void Controller_DenyCancel(Controller &c);
void fn_8011C258(void *p, int v);
void fn_8010CDCC(Ent &a, int id, void *e, int b, int c, int d, int f);
void fn_80130F88(void *p, void *e);
void fn_80041588(void *a, void *b, int c);
int fn_8009AFC8(Ent &a);
unsigned int Clock_GetGameMs(void *g);
Actor1F0 *fn_8009AF80B(Ent &actor) __asm__("fn_8009AF80");
float fn_80199F24(Clip *clip, int tag);
void fn_8002FD50(void *a, void *b, int c, int d, float f, void *g, void *h, int i, int j, float k, int l, Vector *m, int n, int o);
float fn_80447434(Channel *ch);
void fn_8019DB24(Channel *ch, float time);
void fn_8019BA58(void *self, int force, int root, int noTargets);
void Physics_SetGravity(Ent &actor, int a, int b);
int Controller_IsMotionEnding(void *self);
void fn_80086A2C(void *p, float f);
void fn_800CBE8C(void *self);
int fn_800862AC(void *actor);
void *fn_8009AD80(Ent &actor);
void fn_80446784(void *p);
int Controller_IsSuspended(void *self);
void fn_80041E80(int id);
int fn_8044667C(void *axis, void *owner, float v, float w, int mode);
void Vector_AddScaledTo(Vector *out, Vector *dir, float t);
void fn_800D5514(void *self);
void fn_800CBE1C(void *self, void *target);
int fn_800CD064(void *self);
void Controller_AllowCancel(void *self);
void *fn_80436684(void *p);
void *fn_804366AC(void *p);
void fn_80434BA4(Vector *out, void *v);
ActorSub *Controller_GetTargetA(void *self) __asm__("Controller_GetTarget");
int Controller_GetTargetI(void *self) __asm__("Controller_GetTarget");
HandleSub *Controller_GetTargetH(void *self) __asm__("Controller_GetTarget");
int fn_8008618C(void *actor);
void fn_800BED04(void *self, int a, int b);
void *fopen(const char *path, const char *mode);
void Controller_SetPowered(void *self, int v);
int fn_80095608A(void *actor) __asm__("fn_80095608");
void fn_80065CB0A(Ent &actor, Vector *v) __asm__("Physics_SetVelocity");
void *fn_80085980(void *actor);
Ent *fn_80134870(void *a);
float fn_8015F538(void *a, Vector *pos, Vector *dir);
void fn_800B16D8(Ent *e, Vector *out);
float fn_80440EDC(Vector *v);
void fn_800BDF20(void *self);
int fn_800419AC(void);
int fn_80041F00(int v);
void fn_80040CE0(void *actor, Vector *v, float f, int z);
float fn_80434040(Vector *v);
float fn_800B2670(Ent &actor);
void fn_80435530(Vector *v, float s);
Vector *fn_800B17A8(Ent &actor);
int fn_800CCD8C(void *self);
void fn_800CC3A4(void *self);
int fn_800CB7A0(void *self);
int fn_800C388C(void *self, Vector *dir, Vector *out, float f, Vector *outPos);
int fn_800861BC(void *actor);
void Controller_SetBlocking(void *self, int v);
void Physics_SetKeyframed(Ent &actor, int a);
void *fn_80114950(int a, int id);
void fn_80114D70(void *p, int v);
unsigned int fn_804324EC(void *g);
int fn_8008627C(void *actor);
int fn_8003119C(void *p);
int fn_800CD21C(void *self);
void Controller_SetDown(void *self, int v);
Handle *fn_80393A60(Ent &actor, int id, int a);
float Vector_Distance(Vector *a, Vector *b);
int AI_IsBehaviorEnabled(void *o, unsigned int bit);
int fn_800CCF60(void *self);
int fn_8008572C(void *a, void *b);
int fn_8008615C(void *actor);
int fn_8009AC94(void *a);
float fn_80433D20(void *record, int id, int slot);
void fn_80086818(void *actor, float v);
void fn_800CD894(void *self, int a, int b);
void fn_800F8190(void *self, void *other);
int fn_800A43A0(void *c);
int fn_800B23EC(void *a);
int fn_800A4190(void *a);
int fn_800B1D48(void *a);
HkBodySub *fn_800B24ACA(Ent &e) __asm__("fn_800B24AC");
HkRef fn_80317960(HkBody &body);
int Physics_IsKeyframed(void *a);
int fn_800B23BC(void *a);
int fn_800A4370(void *a);
int fn_800A4468(void *a);
void *fn_803A20D8(char *tbl, int a, void *self, int b, int c, int d, int e, float f);
void fn_80393938(void *self, void *c, int flag);
void fn_800A2B3C(void *self, int a, int b, int c, int d);
void *fn_80318E84(void *body);
int Math_LaunchAngles(Vector *from, Vector *to, float speed, float g, float *high, float *low);
float Vector_Heading(Vector *v);
void fn_801BEBBC(Vector *out, void *m, Vector *in);
void fn_803190C4(void *body, Vector *v);
void Controller_SetTimedValue(void *self, int a, int b);
void *gameThing_AsActorA(Ent &actor) __asm__("gameThing_AsActor");
int fn_8009ABC0(Ent &actor);
int fn_8009ABC0A(void *a) __asm__("fn_8009ABC0");
void Vector_Negate(Vector *out, Vector *v);
void fn_8039F4D8(char *tbl, int a, void *n, Vector *pos, Vector *dir, int one, float f1, float f2, int z1, int z2, float f3);
void fn_803A0674(char *tbl, int a, int b, void *n1, void *n2, Vector *pos, Vector *dir, unsigned char fl);
void fn_803A07C4(char *tbl, int a, int b, void *n1, void *n2, Vector *pos, Vector *dir, unsigned char fl);
void fn_8039FF60(char *tbl, int a, int b, void *n, void *c, Vector *pos, Vector *dir, unsigned char fl, unsigned char f2);
int fn_801A5104(void *model, unsigned char kind, unsigned short index, Vector *out, int e);
int fn_800F46D8(Volume *v);
int Controller_IsInvulnerable(void *self);
int Controller_IsAIA(Controller &c) __asm__("Controller_IsAI");
Ent *Controller_GetHeldA(Controller &c) __asm__("Controller_GetHeld");
Actor *gameThing_AsPropA(void *c) __asm__("gameThing_AsProp");
void *gameThing_AsModelA(Ent &e) __asm__("gameThing_AsModel");
unsigned int fn_8009ABEC(Ent &e);
int fn_8009ABECA(void *c) __asm__("fn_8009ABEC");
void fn_8010D050(void *actor, int event, int bank, int a2, int a3, void *target, int a5);
int fn_80085EBC(void *actor);
Fx *Ragdoll_Find(void *actor);
void Vector_Scale(Vector *out, Vector *v, float f);
void fn_80040B98(void *actor, Vector *v, int a);
void *memset(void *p, int c, unsigned long n);
void *fn_80085AF0(void *actor);
int fn_8043B2C8(void *p);
int fn_80442624(void *slot);
void Pad_Rumble(int id, float a, float b, int c, int d);
int gameThing_HasModel(void *c);
void fn_8004BBA8(void *body, Vector *v, Vector *pos, float f, float g, int z, Vector *o1, Vector *o2);
int fn_804476F0(Volume *v);
void fn_804477D8(Volume *v, int id);
int fn_800B0FB8(void *prop);
void fn_800A2F94(void *a, void *b, int c, int d, float f, Vector *pos, void *h, float k, int l);
void Physics_ApplyImpulse(void *a, Vector *v, int b, int c, int d);
void fn_80066F74(void *a, Vector *v, int b);
void fn_800A140C(void *a, void *b, Vector *pos, Vector *d, float f);
int fn_80086344(void *actor);
void AttackVolume_Init(Volume *v, ActorController *self, int n);
void fn_8044775C(Volume *v);
void fn_804477A8(Volume *v);
int AttackVolume_Test(Volume *v);
void fn_80434CB0(Query *q);
void fn_80447490(Query *q);
void fn_804474BC(Query *q, int on);
void fn_80446A2C(Query *q, int on);
int fn_80434C2CT(Slot *s) __asm__("fn_80434C2C");
int fn_800CD9F4(void *self);
int fn_800B11F8(Ent &e);
int fn_800B1258(void *c);
int fn_80085D9C(void *c);
void fn_803A0588(char *tbl, int a, int b, void *n1, void *n2, Vector *pos, Vector *dir, unsigned char fl);
int fn_800419E8(int a);
Slot *fn_8004E334(Query *q);
void *fn_80434C2CV(Slot *s) __asm__("fn_80434C2C");
int fn_800B1258A(Ent &c) __asm__("fn_800B1258");
void fn_8005AB90A(Ent &actor, Vector *dir) __asm__("gameThing_FaceAway");
void fn_8007DE08(void *actor);
int fn_8008529C(void *actor);
void fn_80199FC8(Clip *clip, float time, Vector *vel);
int fn_800D01A4(void *self);
int gameThing_IsActorK(void *actor);
void *gameThing_AsActorK(void *actor);
int Controller_DropHeld(void *self, void *thing, int a, int b);
void fn_800C86B8(void *self, int motion);
int fn_800D2CF8(void *self);
void fn_8003ECF0(int a);
void fn_80030930(void *a, void *src, int kind, int type, float dmg, int b, int c, int flags, int d, float f);
float fn_80086614(void *actor);
void Contact_GetNormal(Vector *out, Contact *c, int a, int b);
float fn_800A4054(void *prop);
float fn_804473BC(Key *k);
void fn_8019C4D0(void *anim, Vector *out);
void fn_80433FFC(Vector *v);
void fn_804342EC(Matrix *m, Vector *rot);
void fn_80435754(Vector *v, void *m);
void *fn_800B1668(Ent &actor);
void fn_800BE228(void *self);
void Controller_StartTimer2(void *self, unsigned int ms);
void fn_803A0760(char *tbl, void *actor);
void fn_800CC540(Controller &c);
int fn_800CD064A(Controller &c) __asm__("fn_800CD064");
ActorSub *gameThing_FromHandleA(int handle) __asm__("gameThing_FromHandle");
ActorSub &gameThing_FromHandleR(int handle) __asm__("gameThing_FromHandle");
int fn_800B2054(void *thing);
float *fn_804352C8(void *v, int i);
void *fn_80436754(void *body);
HkShape *fn_80435340(void *p);
void *fn_80434ED0(void *shape);
int fn_8043D82C(void *body);
void fn_8008A624(void *shape, int key, unsigned short *material);
void fn_80444F20(char *tbl, int a, int b, Vector *pos, float f, void *world, void *thing, Vector *normal, int material, int c);
float gameThing_GetHeight(Ent &actor);
int fn_8004A8A4(VectorTriple *ray, int mask, Placement *hit, void *ignore, void *world, int a, int b);
int fn_8008603C(void *actor);
Actor *gameThing_AsActorP(void *c) __asm__("gameThing_AsActor");
int gameThing_IsPlayerCharA(Ent &c) __asm__("gameThing_IsPlayerChar");
void *fn_800FD5FC(int name, int flag);
Mgr *fn_800531AC(void);
int fn_80426AB0(State *g);
const Ent *fn_80432924(State *g);
int Controller_IsReplaying(void *self);
int fn_800B1668A(Ent &actor) __asm__("fn_800B1668");
int fn_800B1318(Ent &actor);
int fn_800862DC(void *actor);
void Matrix_FromForward(Matrix *m, Vector *forward);
void *fn_800503B8(void *tpl, Matrix *m, void *actor, int owner, int b, int c, int d, int e);
void fn_800A1100(void *projectile, void *target, int a);
void Vector_Cross(Vector *out, Vector *a, Vector *b);
unsigned int fn_80435904(void);
int fn_8015E2FC(void *ai, Vector *to, float r, int *hit, float height);
int fn_801600DC(void *ai, int side, float r);
void fn_80136214(void *ai, int behavior);
void AI_DisableBehavior(void *ai, unsigned int behavior);
void Controller_SetMoving(void *self, int v);
void fn_8019A8C0(void *anim, int a);
int fn_8008609C(void *actor);
float fn_804341BC(Vector *a, Vector *b);
void fn_80447378(Vector *v, float f);
int fn_800CE554(void *self);
float fn_800CE584(void *self);
unsigned char fn_8009AB64(void *prop);
int fn_8004DCA0(void *world, Vector *pos);
int fn_80095BC4(State *g);
void fn_80438928(Segment *s, Vector *from, Vector *dir, float len);
void fn_80447670(Segment *s, Vector *a, Vector *b);
void fn_80447504(ObjEx *o, Segment *s);
int fn_804373A4(ObjEx *o);
Placement *fn_804374E8(ObjEx *o);
Body *HitRegions_Find(void *thing);
void fn_80437B60(void *body, ObjEx *o, int z);
void Vector_AddTo(Vector *a, Vector *b);
Vector *fn_804471A8(Placement *p);
Vector *fn_80437168(Placement *p);
int fn_80437194(Placement *p);
int fn_80447724(Volume *v);
int fn_8004A758(Vector *from, Vector *dir, float len, int mask, Placement *hit, void *ignore, int e, int f, int g);
Ent *fn_80048A74(Placement *p);
HkShape *fn_804471D4(Placement *p);
int *fn_80434E7C(Placement *p);
int gameThing_IsRemoved(void *thing);
void Float4_InitA(float *v, float x, float y, float z, float w) __asm__("Float4_Init");

void CombatLog_Add(const char *text, unsigned int color);
void fn_800DD3F8(ActorController *self);
int Controller_StartAttack(ActorController *self, int motion, int retarget);
int fn_800DF03C(ActorController *self, int super, int retarget);
int Controller_SkipToImpact(ActorController *self);
int Controller_TryAirThrow(ActorController *self, int retarget);
int fn_800E4048(ActorController *self);
int Controller_CanSwat(ActorController *self, Ent *other);
void fn_800E673C(ActorController *self, int a, int b, void *c, Vector *pos, Vector *dir, unsigned char flags, unsigned char f2);
void fn_800E6B44(ActorController *self, unsigned int slot);
void fn_800E6D54(ActorController *self, Actor *a, Vector *pos, Vector *dir, int d, unsigned char e, int f, int g, int h);
void Controller_LandHit(ActorController *self, Ent *a, Vector *pos, Vector *dir, int d, unsigned char e, int f, int g, int h, int i);
int fn_800E82C0(ActorController *self, int unused);
void fn_800E8508(ActorController *self, int motion);
void fn_800E8628(ActorController *self, int reaction);
void Controller_StartVolume(ActorController *self, int n);
void fn_800E880C(ActorController *self, int n);
int fn_800E8884(ActorController *self);
void Controller_StopVolumes(ActorController *self);
Ent *Controller_FindTarget(ActorController *self, float minDot, float radius, int useOwner, Vector *dir, int all);
Ent *fn_800E906C(ActorController *self, int a, int b);
Actor *fn_800E9630(ActorController *self, float range, Vector *dir, Ent *ignore, Ent *from);
Ent *Controller_FindRangedTarget(ActorController *self, float range, float height, float minDot, int behind, Vector *dir);

void fn_800ECA34(ActorController *self);
void fn_800EE970(ActorController *self);
int fn_800F0C70(ActorController *self, int retarget, int noTarget, int face, Vector *at);
void fn_800F2F80(ActorController *self);

void fn_800D93CC(void)
{
    lbl_8066BA8C = 0;
    lbl_8066BA90 = 0;
    lbl_8066BA94 = 0;
    lbl_8066BA98 = 0;
}

void fn_800D9408(ActorBase *a, ActorBase *b, const char *what, const char *detail, unsigned int color)
{
    const char *from = "*nobody*";
    const char *to = "*nobody*";
    char buf[0x100];
    if (a)
        from = a->name;
    if (b)
        to = b->name;
    if (detail && what)
        sprintf(buf, "%s->%s: %s (%s)", from, to, what, detail);
    else if (what)
        sprintf(buf, "%s->%s: %s", from, to, what);
    else
        sprintf(buf, "%s->%s:", from, to);
    CombatLog_Add(buf, color);
}

void fn_800D9538(ActorBase *actor, int motion, float dmg, unsigned int flags, int react)
{
    char buf[0x100];
    sprintf(buf, "ATTACK %s: %s, dmg=%d, dmgFlags=0x%x, react=%s", actor ? actor->name : "*nobody*",
            lbl_8054F1F0[motion] ? lbl_8054F1F0[motion] : invalid_name, (unsigned int)dmg, flags,
            lbl_8054F1F0[react] ? lbl_8054F1F0[react] : invalid_name);
    CombatLog_Add(buf, 0xFFFF4040);
}

void fn_800D96A0(ActorBase *victim, ActorBase *thrower, ActorBase *prop, float dmg, int flags, int react)
{
    char buf[0x100];
    sprintf(buf, "PROPHIT %s: %s thrown by %s, dmg=%.1f, dmgFlags=0x%x, react=%s", victim ? victim->name : "*nobody*",
            prop ? prop->name : "*noprop*", thrower ? thrower->name : "*nobody*", dmg, flags,
            lbl_8054F1F0[react] ? lbl_8054F1F0[react] : invalid_name);
    CombatLog_Add(buf, 0xFFFF4040);
}

void fn_800D97D0(ActorBase *victim, Projectile *projectile, ActorBase *shooter, float dmg)
{
    char buf[0x100];
    sprintf(buf, "PROJECTILE %s: %s fired by %s, dmg=%.1f", victim ? victim->name : "*nobody*",
            projectile ? projectile->name : "UNKNOWN", shooter ? shooter->name : "*nobody*", dmg);
    CombatLog_Add(buf, 0xFFFF4040);
}

void fn_800D98B0(ActorBase *actor, float dmg, float strength, int super)
{
    char buf[0x100];
    if (super)
        sprintf(buf, "SUPERBLOCK %s: damage=%.0f", actor ? actor->name : "*nobody*", dmg);
    else
        sprintf(buf, "BLOCK %s: damage=%.0f < blockStr=%.0f", actor ? actor->name : "*nobody*", dmg, strength);
    CombatLog_Add(buf, 0xFF80FF80);
}

void fn_800D99AC(ActorBase *actor, int motion)
{
    char buf[0x100];
    sprintf(buf, "HITREACT %s: %s", actor ? actor->name : "*nobody*",
            lbl_8054F1F0[motion] ? lbl_8054F1F0[motion] : invalid_name);
    CombatLog_Add(buf, 0xFF8080FF);
}

void fn_800D9A74(ActorBase *actor, Ent *src, float dmg, float stamina, float health, int type, float armour, unsigned int kind)
{
    char buf[0x100];
    const char *name = "*nobody*";
    if (actor)
        name = actor->name;
    if (dmg == 0.0f)
        return;
    switch (kind) {
    case 1:
        sprintf(buf, "MELEEDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 2:
        sprintf(buf, "PROJECTILEDMG %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 7:
        sprintf(buf, "IMPACTDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 3:
    case 4:
        sprintf(buf, "EFFECTDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    default:
        sprintf(buf, "DAMAGE %s: Amt=%0.f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    }
    CombatLog_Add(buf, 0xFF40FF40);
}

void fn_800D9D68(ActorBase *victim, const char *effect, ActorBase *cause, float dmg, float radius, float maxRadius, float lerp, int unused)
{
    char buf[0x100];
    sprintf(buf, "EFFECTDMG %s: Effect=%s, BaseDmg=%.1f, Cause=%s, Radius=%.1f, MaxRadius=%f, DmgLerp=%f",
            victim ? victim->name : "nobody", effect ? effect : invalid_name, dmg, cause ? cause->name : "UNKNOWN",
            radius, maxRadius, lerp);
    CombatLog_Add(buf, 0xFFFF4040);
}

void CombatLog_Add(const char *text, unsigned int color)
{
    if (lbl_8066BA98) {
        LogLine *line = &lbl_80552C00[lbl_8066BA8C];
        strncpy(line->text, text, sizeof(line->text));
        line->text[sizeof(line->text) - 1] = 0;
        line->color = color;
        lbl_8066BA94++;
        if (++lbl_8066BA8C >= 10)
            lbl_8066BA8C = 0;
        if (lbl_8066BA94 >= 10)
            lbl_8066BA90 = lbl_8066BA8C;
        else
            lbl_8066BA90 = 0;
    }
    if (lbl_8066BA88)
        stdFile_Printf(lbl_8066BA88, "%s\r\n", text);
}

void fn_800D9F74(void)
{
    if (!lbl_8066BA98)
        return;
    unsigned int n = lbl_8066BA94 > 10 ? 10 : lbl_8066BA94;
    unsigned int slot = lbl_8066BA90;
    for (unsigned int i = 0; i < n; i++) {
        LogLine *line = &lbl_80552C00[slot];
        fn_80101188(lbl_8066D6DC, 15.0f);
        fn_800B91D0(&lbl_8066D6DC, line->text, 51.0f, i * 14.0f + 31.0f, 0xFF000000, 0, fn_800FE284(5), 0);
        fn_800B91D0(&lbl_8066D6DC, line->text, 50.0f, i * 14.0f + 30.0f, line->color, 0, fn_800FE284(5), 0);
        if (++slot >= 10)
            slot = 0;
    }
}

inline void openLog()
{
    lbl_8066BA88 = fopen("log", "wa");
}

void fn_800DA134(register ActorController *self)
{
    if (self->f398) {
        if (self->f398 = fn_80393B28(*Controller_GetActor(self), self->f398)) {
            self->f398->s54();
            self->f398 = 0;
        }
    }
    if (self->f39C) {
        if (self->f39C = fn_80393B28(*Controller_GetActor(self), self->f39C)) {
            self->f39C->s54();
            self->f39C = 0;
        }
    }
}

void fn_800DA254(register ActorController *self, int on, unsigned char a, unsigned char b, unsigned char c, unsigned char d)
{
    if (on) {
        fn_800DA134(self);
        int p = fn_800ACD20(*Controller_GetActor(self), 0x4A);
        int q = fn_800ACD20(*Controller_GetActor(self), 0x4B);
        self->f398 = fn_80393D0C(*Controller_GetActor(self), p, 0xFF, 0xFF);
        if (self->f398)
            self->f398->s58();
        self->f39C = fn_80393D0C(*Controller_GetActor(self), q, 0xFF, 0xFF);
        if (self->f39C)
            self->f39C->s58();
        self->f10 |= 0x80;
    } else if (!on) {
        fn_800DA134(self);
        int q = fn_800ACD20(*Controller_GetActor(self), 0x43);
        int p = fn_800ACD20(*Controller_GetActor(self), 0x44);
        self->f398 = fn_80393D0C(*Controller_GetActor(self), q, 0xFF, 0xFF);
        if (self->f398)
            self->f398->s58();
        self->f39C = fn_80393D0C(*Controller_GetActor(self), p, 0xFF, 0xFF);
        if (self->f39C)
            self->f39C->s58();
        self->f10 &= ~0x80;
    }
    if (a != 0xFF && b != 0xFF && c != 0xFF && d != 0xFF && self->f39C) {
        self->f39C->s48(a, b);
        self->f39C->s53(c, d);
    }
}

int fn_800DA5F8(register ActorController *self, int unused)
{
    fn_800CC578(self, 0, 0);
    fn_800CC3CC(self);
    self->f10 = 0;
    self->f18 &= ~0x4000;
    Controller_SetAttacking(self, 1);
    fn_800BB02C(self, 1);
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    self->f10 |= 0x20;
    self->f10 &= ~0x2080C;
    self->f10 &= ~0x10;
    if (Controller_GetActor(self)->f308 & 0x4000)
        Controller_GetActor(self)->f30 |= 0x40000000;
    Vector v10;
    Physics_GetVelocity(*Controller_GetActor(self), &v10);
    self->fDC = v10.z;
    self->fD8 = fn_800B1724(*Controller_GetActor(self))->z;
    Actor *f20 = Controller_GetActor(self);
    Ent *f24 = Controller_GetTarget(self);
    if (fn_80095608(*f20) || fn_80085D3C(f20)) {
        int f28 = 0;
        if (f24 && gameThing_IsActor(f24)) {
            void *f2c = gameThing_AsActor(f24);
            if (f2c && (fn_80085D3C(f2c) || fn_80095608(*(Ent *)f2c)))
                f28 = gameThing_GetHandle(*f24);
        }
        if ((!f24 || (f24 && f28)) && self->state != 0xB)
            fn_8003EE24(gameThing_GetHandle(*Controller_GetActor(self)), f28, 0, 0);
    }
    return 1;
}

void Controller_SetupHit(register ActorController *self, int motion)
{
    int attack = 0;
    self->f400 = 0;
    self->f3F4 = 0x50;
    self->f404 = 1.0f;
    self->b408 = 0;
    self->b3EF = fn_800B18EC(*Controller_GetActor(self), 0xA9);
    self->f414 = 0.0f;
    self->f418 = 0.0f;
    self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
    switch (motion) {
    case 0x2F:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6C;
        self->f400 = 0x28;
        attack = 1;
        break;
    case 0x30:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6F;
        self->f400 = 0x29;
        attack = 1;
        break;
    case 0x31:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x6F;
        self->f400 = 0x2A;
        self->f3F4 |= 0x2000;
        attack = 1;
        break;
    case 0x32:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x6F;
        self->f3F4 |= 0x2000;
        attack = 1;
        break;
    case 0x35:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x76;
        self->f400 = 0x28;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0x24);
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBF);
        break;
    case 0x40:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6C;
        attack = 1;
        break;
    case 0x33:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x6F;
        self->f400 = 0x28;
        attack = 1;
        break;
    case 0x3B:
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0x23);
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        attack = 1;
        break;
    case 0x34:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x1A);
        self->f3FC = 0x7E;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xBB);
        attack = 1;
        break;
    case 0x36:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x1A);
        self->f3FC = 0x84;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE3);
        break;
    case 0xA2:
    case 0xA3:
    case 0xA4:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0;
        attack = 1;
        break;
    case 0x9F:
    case 0xA0:
    case 0xA1:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0;
        break;
    case 0xAC:
    case 0xAD:
    case 0xAE:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0;
        break;
    case 0xB3:
    case 0xB4:
    case 0xB5:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE5);
        break;
    case 0x27:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x6C;
        self->f400 = 0x28;
        break;
    case 0x28:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x6F;
        self->f400 = 0x29;
        break;
    case 0x29:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x7F;
        self->f400 = 0x2A;
        break;
    case 0x2A:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x7F;
        break;
    case 0x3E:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x6C;
        self->f3F4 |= 0x8;
        break;
    case 0x4F:
    case 0x50:
    case 0x5E:
    case 0x5F:
        self->f3F8 = 0.0f;
        self->f3FC = 0;
        break;
    case 0x37:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6C;
        self->f400 = 0x38;
        break;
    case 0x42:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        self->f404 = 0.75f;
        self->f3F4 |= 0x8;
        break;
    case 0x39:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x7F;
        self->f404 = 0.75f;
        self->f3F4 |= 0x8;
        break;
    case 0x48:
    case 0x4A:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x7F;
        self->f404 = 0.75f;
        self->f3F4 |= 0x8;
        break;
    case 0x45:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x1A);
        self->f3FC = 0x7F;
        self->f404 = 1.5f;
        attack = 1;
        self->f3F4 |= 0x8;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBF);
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE2);
        self->f3F4 |= 0x2000;
        break;
    case 0x3C:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x7F;
        self->f404 = 1.5f;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE1);
        break;
    case 0x49:
    case 0x4B:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        self->f404 = 1.5f;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE6);
        break;
    case 0x2D:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x16);
        self->f3FC = 0x75;
        self->f400 = 0x28;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBF);
        break;
    case 0x5C:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x72;
        break;
    case 0x5D:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x72;
        attack = 1;
        self->f414 = fn_800B1884(*Controller_GetActor(self), 0xE4);
        self->f3F4 |= 0x2000;
        break;
    case 0x38:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x80;
        break;
    case 0x2C:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7D;
        break;
    case 0x2E:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x72;
        break;
    case 0x2B:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x6F;
        self->f400 = 0x28;
        self->f3F4 |= 0x8;
        break;
    case 0x3F:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6F;
        self->f3F4 |= 0x8;
        break;
    case 0xF0:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x7F;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBE);
        if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self)))
            self->f3F8 = fn_800A4620(gameThing_AsProp(Controller_GetHeld(self)));
        break;
    case 0xEC:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        self->f400 = 0xED;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBE);
        if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self)))
            self->f3F8 = fn_800A4620(gameThing_AsProp(Controller_GetHeld(self)));
        break;
    case 0xF7:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBE);
        if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self)))
            self->f3F8 = fn_800A4620(gameThing_AsProp(Controller_GetHeld(self)));
        break;
    case 0xED:
        self->f400 = 0xEC;
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
        self->f3FC = 0x7F;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBE);
        if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self)))
            self->f3F8 = fn_800A4620(gameThing_AsProp(Controller_GetHeld(self)));
        break;
    case 0xF1:
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x7E;
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBE);
        if (Controller_GetHeld(self) && gameThing_IsProp(Controller_GetHeld(self)))
            self->f3F8 = fn_800A4620(gameThing_AsProp(Controller_GetHeld(self)));
        break;
    case 0xE3:
        self->f3F8 = 0.0f;
        break;
    case 0x3A:
        break;

    default:
        if (fn_800CC148(self, 7))
            attack = 1;
        break;
    }
    if (attack) {
        self->f10 &= ~0x1000;
        self->f10 |= 0x80;
        if (self->f414 == 0.0f)
            self->f414 = fn_800B1884(*Controller_GetActor(self), 0x1F);
        if (self->f418 == 0.0f)
            self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBD);
        if (fn_80086B6C(Controller_GetActor(self)))
            self->f414 = 0.0f;
        if (self->f3F4 & 8) {
            fn_80084A60(Controller_GetActor(self), self->f414);
            self->f414 = 0.0f;
        }
    } else {
        if (fn_80085D3C(Controller_GetActor(self)) || fn_80095608(*Controller_GetActor(self)))
            self->f3F4 |= 1;
        self->f10 &= ~0x80;
        if (self->f418 == 0.0f)
            self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBC);
    }
    fn_800D9538(Controller_GetActor(self), motion, self->f3F8, self->f3F4, self->f3FC);
    fn_800DA254(self, attack, 0xFF, 0xFF, 0xFF, 0xFF);
}

void fn_800DBC90(register ActorController *self, int flag)
{
    Clip *t = fn_804355C0(fn_8009AF80(*Controller_GetActor(self)) + 0x2C);
    int idx = 0;
    if (self->f394) {
        self->f394->s54();
        self->f394 = 0;
    }
    if (!flag)
        return;
    if (!t)
        return;
    for (unsigned int i = 0; i < t->count; i++) {
        switch (t->entries[i].kind) {
        case 5:
        case 0x18:
            idx = 1;
            break;
        case 0x1F:
        case 0x39:
            idx = 2;
            break;
        case 0x20:
        case 0x3C:
            idx = 3;
            break;
        case 0x21:
        case 0x3E:
            idx = 4;
            break;
        case 0x22:
            idx = 5;
            break;
        case 0x56:
            idx = 7;
            break;
        }
        if (idx)
            break;
    }
    if (idx) {
        self->f394 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), idx + 0xAF), 0xFF, 0xFF);
        if (self->f394)
            self->f394->s58();
    }
}

void fn_800DBF1C(register ActorController *self)
{
    int f8 = 1;
    int fc = 0;
    Vector v10 = Vector(0.0f, 0.0f, 1.0f, 1.0f);
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->v30(1);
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
            if (!Controller_HasSkippedToImpact(self) && Controller_GetActor(self)->v1D0(0.15f) && !Controller_SkipToImpact(self)) {
                Physics_ZeroVelocity(*Controller_GetActor(self));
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
                Controller_StartAttack(self, 0x3A, 0);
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
                Controller_StartAttack(self, 0x3D, 0);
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
            if (!Controller_HasSkippedToImpact(self) && fn_800C4D70(self, 1, 0.0f, 0)) {
                fn_800BEAC0(self, 0);
                if (!Controller_SkipToImpact(self)) {
                    Vector v28;
                    Physics_GetVelocity(*Controller_GetActor(self), &v28);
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
            if (!fn_800861EC(Controller_GetActor(self)) && !(self->f10 & 2) && !Controller_GetActor(self)->v1D8(0.7f, &v10, 0.7f)) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(5);
                return;
            }
        }
        if (Controller_GetTarget(self) && gameThing_IsActor(Controller_GetTarget(self)) && Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))
            && fn_800CCCBC(*Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))))
            f8 = 0;
        if (Controller_IsRooted(self)) {
            Physics_ZeroVelocity(*Controller_GetActor(self));
        } else if (!fc) {
            if (self->f10 & 2)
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
                    gameThing_FaceDir(*Controller_GetActor(self), &v28);
            }
            if (gameThing_IsActor(Controller_GetTarget(self)) && Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))
                && Controller_GetState(*Actor_GetController(gameThing_AsActor(Controller_GetTarget(self)))) == 0xD)
                self->f10 &= ~0x400;
            if (self->f10 & 0x400) {
                void *f3c = gameThing_AsActor(Controller_GetTarget(self));
                Vector v28;
                if (f3c && gameThing_IsActor(f3c)) {
                    Physics_SetPosition(f3c, fn_800B1724(*Controller_GetActor(self)));
                    Physics_GetVelocity(*Controller_GetActor(self), &v28);
                    Physics_SetVelocity(f3c, &v28);
                }
            }
        }
        fn_800E8884(self);
        if (self->f10 & 4) {
            if (fn_800CC0BC(self, 2) || self->f10 & 0x800) {
                if (self->f400) {
                    fn_800DD3F8(self);
                    return;
                }
            }
            if (fn_800CC0BC(self, 5) || self->f10 & 8) {
                if (Controller_GetActor(self)->v1D0(0.15f)) {
                    fn_800BEAC0(self, 0);
                    if (Controller_TryJump(self, 0))
                        return;
                }
            }
            if (fn_800CC0BC(self, 0x12) || self->f10 & 0x20000) {
                fn_800BEAC0(self, 0);
                if (Controller_GetActor(self)->v1D0(0.15f)) {
                    if (fn_800DF03C(self, 0, 0))
                        return;
                } else {
                    if (Controller_TryAirThrow(self, 0))
                        return;
                }
            }
        } else {
            if (fn_800CC0BC(self, 2) && self->f400) {
                self->f10 |= 0x800;
                self->f10 &= ~0x20008;
            }
            if (fn_800CC0BC(self, 5)) {
                self->f10 |= 8;
                self->f10 &= ~0x20800;
            }
            if (fn_800CC0BC(self, 0x12)) {
                self->f10 |= 0x20000;
                self->f10 &= ~0x808;
            }
        }
        if (self->f10 & 0x10000) {
            if (fn_800CC0BC(self, 5) || self->f10 & 8) {
                if (Controller_GetActor(self)->v1D0(0.15f) && Controller_TryJump(self, 0))
                    return;
            }
        }
        if (Controller_CanCancel(self)) {
            if (fn_800CC0BC(self, 2)) {
                self->v30(2);
                if (Controller_StartAttack(self, 0, 0))
                    return;
            }
            if (fn_800CC0BC(self, 0x12)) {
                if (Controller_GetActor(self)->v1D0(0.15f)) {
                    if (fn_800DF03C(self, 0, 0))
                        return;
                } else {
                    if (Controller_TryAirThrow(self, 0))
                        return;
                }
            }
            if (Controller_GetActor(self)->v1D0(0.15f)) {
                if (!Controller_IsHolding(self)) {
                    if (fn_800CC148(self, 0xC) && fn_800E4048(self))
                        return;
                    if (fn_800CC148(self, 0)) {
                        self->v30(0x15);
                        return;
                    }
                }
                if (fn_800CC148(self, 0xB) && !Controller_IsHolding(self)) {
                    self->v30(0xE);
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
                    self->v30(4);
                }
            } else if (fn_800CC148(self, 9) && fn_800CBF20(self)) {
                if (fn_800861EC(Controller_GetActor(self)))
                    self->v30(0x25);
                else
                    self->v30(0x17);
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
        void *f3c = gameThing_FromHandle(self->f4E4);
        if (f3c)
            Physics_EnableCollision(*Controller_GetActor(self), f3c);
        break;
    }
    default:
        break;
    }
    if (Controller_GetActor(self)->v1D0(0.15f))
        self->v30(2);
    else
        self->v30(5);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Controller_StartTimer(self, 0);
}

void fn_800DD3F8(register ActorController *self)
{
    int motion = self->f400;
    if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE)) {
        fn_800BED04(self, 0, 0);
        self->v30(2);
        return;
    }
    if (motion == 0xED && !Controller_IsHolding(self))
        return;
    self->f10 |= 0x10;
    self->f10 &= ~0x180C;
    self->f18 &= ~0x100000;
    fn_800BEAC0(self, 1);
    int powered = Controller_IsPowered(self);
    if (((fn_8008582C(Controller_GetActor(self)) && fn_80085D3C(Controller_GetActor(self))) || !powered) && Controller_GetTarget(self)
        && gameThing_IsProp(Controller_GetTarget(self))) {
        Vector toTarget;
        float dist;
        float reach = fn_800B1884(*Controller_GetActor(self), 1);
        Vector_Sub(&toTarget, fn_800B1724(*Controller_GetTarget(self)), fn_800B1724(*Controller_GetActor(self)));
        float height = toTarget.z < 0.0f ? -toTarget.z : toTarget.z;
        fn_8042FB28(&toTarget)->z = 0.0f;
        dist = Vector_NormalizeLen(&toTarget);
        if (fn_800CC148(self, 0x19)
            || (Controller_CanSwat(self, (Ent *)gameThing_AsProp(Controller_GetTarget(self))) && height < 1.0f
                && ((fn_8008582C(Controller_GetActor(self)) && fn_80085D3C(Controller_GetActor(self))) || dist < reach))) {
            Controller_StartAttack(self, 0xE3, 0);
            return;
        }
    }
    switch ((Motion)motion) {
    case 0x28:
        if (powered && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
            motion = 0x30;
        break;
    case 0x29:
        if (powered && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
            motion = 0x31;
        break;
    case 0x2A:
        if (powered && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
            motion = 0x32;
        break;
    case 0x38:
        if (!(self->f10 & 0x8000))
            return;
        break;
    }
    self->f10 &= ~0x8000;
    Vector dir;
    float stick = fn_800CC1D4(self, 0, &dir);
    float dist;
    float reach;
    Ent *target;
    if (stick > 0.2f && !Controller_IsAI(self)) {
        Vector_Normalize(&dir);
        target = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xDF), fn_800B1884(*Controller_GetActor(self), 2), 1, &dir, 0);
    } else {
        target = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xDF), fn_800B1884(*Controller_GetActor(self), 2), 1, 0, 0);
        Vector_Copy(&dir, fn_800B1750(*Controller_GetActor(self)));
    }
    if (target) {
        Vector toTarget;
        reach = fn_800B1884(*Controller_GetActor(self), 1);
        Vector_Sub(&toTarget, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
        float height = toTarget.z < 0.0f ? -toTarget.z : toTarget.z;
        fn_8042FB28(&toTarget)->z = 0.0f;
        dist = Vector_NormalizeLen(&toTarget);
        gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*Controller_GetTarget(self)));
        if (gameThing_IsActor(target) && fn_80085928(gameThing_AsActor(target)))
            fn_800B9CE8(fn_80085928(gameThing_AsActor(target)), 4, 0, Controller_GetActor(self));
        if (dist <= reach && gameThing_IsActor(target) && Controller_IsDown(*Actor_GetController(gameThing_AsActor(target))) && height < 0.5f
            && dist < fn_800B1884(*Controller_GetActor(self), 0xA2)) {
            if (powered)
                motion = 0x34;
            else
                motion = 0x2C;
        }
    } else {
        gameThing_FaceDir(*Controller_GetActor(self), &dir);
    }
    Controller_StopVolumes(self);
    Controller_SetupHit(self, motion);
    int handle = fn_80097CE8(*Controller_GetActor(self), motion, 0, 30.0f, 0, 7.5f, -1.0f);
    if (handle > 0) {
        fn_800DBC90(self, 1);
        Controller_StartTimer(self, handle);
    }
}

int Controller_StartAttack(register ActorController *self, int motion, int retarget)
{
    int f10 = -1;
    int f14 = 0x27;
    float f18 = 0.0f;
    Vector v20;
    int f30 = 0;
    int f34 = fn_800CC148(self, 0xD);
    int f38 = 1;
    Ent *f3C = 0;
    int f40 = 0;
    Vector v48;
    int f58 = 0;
    Vector v60;
    if (fn_8008606C(Controller_GetActor(self)) && fn_800860CC(Controller_GetActor(self)) && Controller_GetActor(self)->v1D0(0.15f))
        f34 = 0;
    Ent *f70 = Controller_GetHeld(self);
    if (f70 && gameThing_IsProp(f70) && !fn_800A4130(gameThing_AsProp(f70)))
        return 0;
    Controller_StopVolumes(self);
    if (fn_800BEAC0(self, 0))
        return 0;
    Vector_Copy(&v60, fn_800B1750(*Controller_GetActor(self)));
    if (retarget) {
        f3C = Controller_GetTarget(self);
        Vector_Copy(&v60, fn_800B1750(*Controller_GetActor(self)));
    } else {
        Vector v78;
        float f88 = fn_800CC1D4(self, 0, &v78);
        if (f88 > 0.2f && !Controller_IsAI(self))
            Vector_Copy(&v60, &v78);
        else
            Vector_Copy(&v60, fn_800B1750(*Controller_GetActor(self)));
        if ((motion == 0x5D || motion == 0x36) && fn_80086374(Controller_GetActor(self)))
            f3C = Controller_FindRangedTarget(self, fn_800B1884(*Controller_GetActor(self), 0xA), fn_800B1884(*Controller_GetActor(self), 9),
                              fn_800B1884(*Controller_GetActor(self), 0x14), 0, &v60);
        else
            f3C = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xDF), fn_800B1884(*Controller_GetActor(self), 2), 0, &v60, 0);
    }
    self->f3F4 = 0;
    self->f18 &= ~0x100004;
    fn_800CE3F0(self);
    int f8C = 0;
    if (Controller_IsPowered(self)) {
        if (fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
            f8C = 1;
        else if (!fn_8008582C(Controller_GetActor(self)))
            HandleList_Invoke(lbl_8057217C, fn_8043B31C(fn_800CE5B0(self)));
    }
    if (motion) {
        f14 = motion;
        if (f14 == 0x50 || f14 == 0x4F)
            f38 = 0;
    } else if (f3C) {
        Vector v78;
        float f88;
        float f90;
        float f94 = fn_800B1884(*Controller_GetActor(self), 1);
        Vector_Sub(&v78, fn_800B1724(*f3C), fn_800B1724(*Controller_GetActor(self)));
        float f98 = v78.z < 0.0f ? -v78.z : v78.z;
        fn_8042FB28(&v78)->z = 0.0f;
        f88 = Vector_NormalizeLen(&v78);
        f90 = Vector_Dot(&v60, &v78);
        if (Controller_GetHeld(self) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            if (gameThing_IsPlayerChar(f3C) && Controller_IsDown(*Actor_GetController(gameThing_AsPlayerChar(f3C))) && f88 < f94 && f98 < 1.0f)
                f14 = 0xF1;
            else
                f14 = 0xEC;
            goto picked;
        }
        if (Controller_GetHeld(self))
            return 0;
        if (f88 > f94 && f90 < fn_800B1884(*Controller_GetActor(self), 0x13)) {
            Controller_SetTarget(self, 0, 1);
            goto notarget;
        }
        if (gameThing_IsPlayerChar(f3C) && Controller_IsDown(*Actor_GetController(gameThing_AsPlayerChar(f3C))) && f98 < 0.5f
            && f88 < fn_800B1884(*Controller_GetActor(self), 0xA2)) {
            if (f8C)
                f14 = 0x34;
            else
                f14 = 0x2C;
        } else if (fn_800CC148(self, 0x19)
                   || (gameThing_IsProp(f3C) && Controller_CanSwat(self, (Ent *)gameThing_AsProp(f3C)) && f98 < 1.0f
                       && ((fn_8008582C(Controller_GetActor(self)) && fn_80085D3C(Controller_GetActor(self))) || (!f8C && f88 < f94)))) {
            f14 = 0xE3;
        } else if (f8C) {
            if ((fn_80086374(Controller_GetActor(self)) && gameThing_IsProp(f3C))
                || (fn_80086374(Controller_GetActor(self)) && gameThing_IsPlayerChar(f3C) && f98 > 2.0f))
                return 0;
            if (f34) {
                f14 = 0x35;
            } else if (f88 > f94) {
                f14 = 0x33;
                f58 = 1;
            } else {
                f14 = 0x2F;
            }
        } else if (f34) {
            f14 = 0x2D;
        } else if (f88 > f94) {
            f14 = 0x2B;
        } else {
            f14 = 0x27;
        }
    } else {
    notarget:
        f38 = 0;
        gameThing_FaceDir(*Controller_GetActor(self), &v60);
        if (Controller_GetHeld(self) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self)))) {
            f14 = 0xEC;
        } else if (f8C) {
            if (f34)
                f14 = 0x35;
            else if (fn_80086374(Controller_GetActor(self)))
                return 0;
            else if (Controller_GetActor(self)->f308 & 0x4000)
                f14 = 0x33;
            else
                f14 = 0x2F;
        } else if (f34) {
            f14 = 0x2D;
        }
    }
picked:
    if (f58 && f3C) {
        void *f9C = fn_8009AE00(*Controller_GetActor(self));
        if (fn_8008FCEC(f9C, 0x12F, 0, -1.0f) && fn_8008FCEC(f9C, 0x12E, 0, -1.0f)) {
            Vector v78;
            Vector vA0;
            Vector_Copy(&vA0, fn_800B1724(*f3C));
            if (gameThing_IsActor(f3C) && fn_80085928(gameThing_AsActor(f3C)) && Controller_IsDown(*fn_80085928(gameThing_AsActor(f3C)))
                && fn_800B1724(*Controller_GetActor(self))->z >= vA0.z - 0.4f)
                vA0.z -= 0.8f;
            Vector_Sub(&v78, &vA0, fn_800B1724(*Controller_GetActor(self)));
            Vector_Normalize(&v78);
            float f98 = fn_801BE3C4(v78.z);
            fn_804470BC(fn_8009AF80(*Controller_GetActor(self)) + 0x94, fn_8008FCEC(f9C, 0x12E, 0, -1.0f), fn_8008FCEC(f9C, 0x12F, 0, -1.0f),
                        f98 * 0.022222223f, 0.0f, 0);
        }
    }
    f10 = fn_80097CE8(*Controller_GetActor(self), f14, 0, 30.0f, 0, 7.5f, -1.0f);
    if (f10 < 0)
        return 0;
    Controller_SetupHit(self, f14);
    if (f14 == 0x3C) {
        fn_80084A60(Controller_GetActor(self), self->f414);
        self->f10 |= 0x1000;
        self->f414 = 0.0f;
    } else if (f14 == 0x3D) {
        self->f10 |= 0x1000;
        self->f414 = 0.0f;
    }
    fn_800DBC90(self, 1);
    Controller_StartTimer(self, f10);
    if (f38 && f3C)
        gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*f3C));
    else if (f38)
        gameThing_FaceDir(*Controller_GetActor(self), &v60);
    if (fn_8009AF80(*Controller_GetActor(self)) && fn_80447460(fn_8009AF80(*Controller_GetActor(self)) + 0x2C)) {
        Query q;
        fn_8004E9C8(&q);
        fn_80434C88(&q);
        fn_80434CDC(&q, 7);
        fn_80434D40(&q, 1);
        fn_80434D18(&q, Controller_GetActor(self));
        fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), 7.0f, fn_800B1CC8(*Controller_GetActor(self)));
        Slot *f9C;
        Ent *hit;
        for (unsigned int i = 0; i < q.count; i++) {
            f9C = &q.slot[i];
            if (!f9C)
                continue;
            hit = fn_80434C2C(f9C);
            if (!gameThing_IsActor(hit))
                continue;
            if (!fn_8008582C(gameThing_AsActor(hit)))
                continue;
            fn_800B9CE8(fn_80085928(gameThing_AsActor(hit)), 9, 0, Controller_GetActor(self));
        }
    } else if (f3C && gameThing_IsActor(f3C) && fn_80085928(gameThing_AsActor(f3C))) {
        fn_800B9CE8(fn_80085928(gameThing_AsActor(f3C)), 4, 0, Controller_GetActor(self));
    }
    self->b3EC = 0;
    self->b40A = 0;
    self->b409 = 0;
    self->b40B = 1;
    self->b40C = 0x15;
    self->f410 = 0xCA;
    self->v30(0xB);
    return 1;
}

int fn_800DEDB4(register void *self, void *target)
{
    int flags = 0x100670;
    float roll;

    if (fn_80432844(&lbl_80552110) != 0 || fn_80432870(&lbl_80552110) != 0) {
        flags |= 0x2000;
    }
    if (target == 0 || gameThing_IsActor(target) == 0) {
        return 0;
    }
    fn_800924BC(&lbl_80552110);
    if (Controller_GetActor(self)->GetString(fn_8009AC68(target) + 0xCE) == 0 || strlen(Controller_GetActor(self)->GetString(fn_8009AC68(target) + 0xCE)) == 0) {
        return 0;
    }
    roll = (float)fn_80171F8C() * 4.656612873077393e-10f;
    if (roll < 0.33f) {
        flags |= 0x80;
    } else if (roll < 0.66f) {
        flags |= 0x100;
    }
    lbl_8066D654->unk28 = Controller_GetActor(self)->IsAlive();
    if (fn_800578E4(Controller_GetActor(self)->GetString(fn_8009AC68(target) + 0xCE), lbl_8066D654, Controller_GetActor(self), target, flags, 0, 0x3E7) == 0) {
        return 0;
    }
    fn_80086410(target);
    fn_80086410(Controller_GetActor(self));
    fn_8007EBE4(target, Controller_GetActor(self));
    return 1;
}

int fn_800DF03C(register ActorController *self, int super, int retarget)
{
    int f10 = -1;
    int f14 = 0x27;
    float f18 = 0.0f;
    Vector v20;
    int f30 = 0;
    Vector v38;
    Ent *f48 = Controller_GetHeld(self);
    Vector v50;
    float dist;
    float dot;
    int motion;
    int motion2;
    float f70;
    ActorController *ctrl = 0;
    int f78 = 0;
    Actor *target;
    Vector v80;
    Vector v90;
    Vector vA0;
    Vector vB0;
    Vector vC0;
    int fD0 = 0;
    int fD4 = 0;
    Vector vD8;
    float fE8;
    float fEC;
    float fF0;
    if (retarget) {
        target = (Actor *)Controller_GetTargetA(self);
        if (!target || !gameThing_IsActor(target))
            return 0;
        ctrl = Actor_GetController(target);
        if (!ctrl)
            return 0;
        Vector_Sub(&v50, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
    } else {
        fn_800BEAC0(self, 1);
        fn_800C05BC(self);
        if (f48)
            return 0;
        fE8 = fn_800CC1D4(self, 0, &vD8);
        if (fE8 > 0.2f && !Controller_IsAI(self))
            Vector_Copy(&v80, &vD8);
        else
            Vector_Copy(&v80, fn_800B1750(*Controller_GetActor(self)));
        if (Controller_IsPowered(self) && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x25)))
            target = (Actor *)fn_800E89B0A(self, fn_800B1884(*Controller_GetActor(self), 0xF1), fn_800B1884(*Controller_GetActor(self), 0x1C), 0, &v80, 1);
        else
            target = (Actor *)fn_800E89B0A(self, fn_800B1884(*Controller_GetActor(self), 0xE0), fn_800B1884(*Controller_GetActor(self), 0x1B), 0, &v80, 1);
        if (!target || !gameThing_IsActor(target) || !(ctrl = Actor_GetController(target)))
            goto fail;
        if (fn_80085F4C(target) || Controller_IsUninterruptible(ctrl) || fn_80085EEC(target) || fn_80085F1C(target))
            goto fail;
        if (fn_800CCA08(ctrl))
            goto fail;
        if (Controller_IsDown(*ctrl) || fn_8009B04C(*gameThing_AsPlayerChar(target)) == 0x7E || fn_8009B04C(*gameThing_AsPlayerChar(target)) == 0x7D)
            goto fail;
        if (Controller_GetState(*ctrl) == 0xB) {
            if (fn_800CD85C(ctrl) || fn_80085D3C(target))
                goto fail;
            if (fn_800CE1B0(ctrl) == gameThing_GetHandle(*Controller_GetActor(self)))
                goto fail;
        }
        if (fn_800CD0EC(ctrl) || Controller_GetState(*ctrl) == 0xD)
            goto fail;
        if (Controller_GetState(*ctrl) == 7)
            goto fail;
        if (Controller_GetState(*ctrl) == 9)
            goto fail;
        if (Controller_IsFlying(ctrl))
            goto fail;
        Controller_GetActor(self)->v30(&v90, 0);
        target->v30(&vB0, 0);
        Vector_Copy(&vA0, fn_800B1724(*Controller_GetActor(self)));
        Vector_Copy(&vC0, fn_800B1724(*target));
        vA0.z += 0.5f;
        vC0.z += 0.5f;
        if (fn_8004AC84(&vA0, &vC0, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0x4D))
            goto fail;
        if (fn_8004AC84(&v90, &vB0, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0x4D))
            goto fail;
        Vector_Sub(&v50, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
        if ((v50.z < 0.0f ? -v50.z : v50.z) > 0.5f)
            goto fail;
    }
    self->f18 &= ~0x100004;
    self->f3F4 = 0;
    dist = Vector_NormalizeLen(&v50);
    dot = Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &v50);
    if (!retarget && fn_80085D3C(gameThing_AsPlayerChar(target)) && (fn_800866C0(gameThing_AsPlayerChar(target)) || lbl_8066BA80) && Controller_IsPowered(self)
        && !fn_80085EEC(gameThing_AsPlayerChar(target)) && !fn_80085F1C(gameThing_AsPlayerChar(target)) && !Controller_IsDown(*Actor_GetController(gameThing_AsPlayerChar(target)))
        && !fn_800CCF90(*Actor_GetController(gameThing_AsPlayerChar(target))) && Controller_GetState(*Actor_GetController(gameThing_AsPlayerChar(target))) != 0x16
        && (dist >= fn_800B1884(*Controller_GetActor(self), 5) ? dist <= fn_800B1884(*Controller_GetActor(self), 6) : 0)
        && fn_80086730(self->actor) / fn_8008677C(self->actor) >= 0.25f && !(target->f304 & 0x2000000)) {
        if (fn_800DEDB4(self, gameThing_AsActor(target)))
            return 1;
        super = 1;
    }
    if (!super) {
        if (Controller_IsPowered(self)) {
            fEC = fn_800B1884(*Controller_GetActor(self), 0x1C);
            fF0 = 0.0f;
            if (fEC > 5.0f && dist < fF0) {
                fD0 = 1;
                fEC = fn_800B1884(*Controller_GetActor(self), 0x1B);
            }
        } else {
            fEC = fn_800B1884(*Controller_GetActor(self), 0x1B);
        }
        if (dist > fEC)
            goto fail;
        if (Controller_IsBlocking(ctrl) && Controller_IsPowered(ctrl))
            goto fail;
    }
    gameThing_FaceDir(*Controller_GetActor(self), &v50);
    gameThing_FaceAway(target, &v50);
    if (super) {
        motion = fn_8009AC68(gameThing_AsModel(target)) + 0xBA;
        motion2 = fn_8009AC68(gameThing_AsModel(target)) + 0xBD;
        f70 = fn_8008FD58(fn_8009AE00(*Controller_GetActor(self)), motion);
    } else if (!fD0 && Controller_IsPowered(self) && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x25))) {
        motion = fn_8009AC68(gameThing_AsModel(target)) + 0xA2;
        motion2 = fn_8009AC68(gameThing_AsModel(target)) + 0xA9;
        f70 = fn_8008FD58(fn_8009AE00(*Controller_GetActor(self)), motion);
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBD);
        fD4 = 1;
    } else {
        motion = fn_8009AC68(gameThing_AsModel(target)) + 0x9F;
        motion2 = fn_8009AC68(gameThing_AsModel(target)) + 0xA6;
        f70 = fn_8008FD58(fn_8009AE00(*Controller_GetActor(self)), motion);
        self->f418 = fn_800B1884(*Controller_GetActor(self), 0xBC);
    }
    Physics_DisableCollision(*Controller_GetActor(self), target);
    self->f4E4 = gameThing_GetHandle(*target);
    if (f70 >= 0.0f)
        Vector_AddScaled(&v38, fn_800B1724(*target), fn_800B1750(*target), f70);
    else
        Vector_Copy(&v38, fn_800B1724(*self->actor));
    if (fn_80048EBC(self->vB8(), &v38, 0, fn_800B24AC(*target), Controller_GetActor(self)->vB0(), -0.11f, 0)) {
        f78 = 1;
        Vector_Copy(&v38, fn_800B1724(*Controller_GetActor(self)));
    }
    fn_8009AF80A(*Controller_GetActor(self))->clearX();
    f10 = fn_80097CE8(*Controller_GetActor(self), motion, 0, 30.0f, 0, 7.5f, -1.0f);
    if (f10 < 0) {
        Physics_EnableCollision(*Controller_GetActor(self), target);
        return 0;
    }
    Controller_SetMotionEnding(*self, 0);
    Controller_SetupHit(self, motion);
    if (f78)
        Controller_StartTimedMove(*ctrl, &v38, 0.1f);
    else
        Controller_StartTimedMove(*self, &v38, 0.1f);
    self->v30(0xB);
    Controller_StartTimer(self, f10);
    Controller_SetUninterruptible(*self, 1);
    Controller_SetInvulnerable(*self, 1);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    fn_8019C514(fn_8009AF80(*gameThing_AsPlayerChar(target)), 1, 0);
    fn_8019C514(fn_8009AF80(*gameThing_AsPlayerChar(target)), 0, 0);
    fn_8009AF28(*gameThing_AsPlayerChar(target));
    fn_8009AEC8(*gameThing_AsPlayerChar(target), 0);
    fn_8019C408(fn_8009AF80(*gameThing_AsPlayerChar(target)));
    Physics_ZeroVelocity(*gameThing_AsPlayerChar(target));
    if (gameThing_IsPlayerChar(target) && Actor_GetController(gameThing_AsPlayerChar(target))) {
        Controller_DenyCancel(*ctrl);
        Controller_SetUninterruptible(*ctrl, 0);
        Controller_SetTarget(ctrl, Controller_GetActor(self), 1);
        Actor_GetController(gameThing_AsPlayerChar(target))->v130(motion2, 0, 1, self->f404, fn_8009AE00(*Controller_GetActor(self)),
                                                gameThing_GetHandle(*Controller_GetActor(self)), 0, 0);
        Controller_SetUninterruptible(*Actor_GetController(gameThing_AsPlayerChar(target)), 1);
    }
    Physics_DisableCollision(*Controller_GetActor(self), target);
    self->b40A = 0;
    self->b409 = 0;
    self->b40B = 1;
    self->b40C = 0x15;
    self->f410 = 0xCA;
    if (super) {
        if (fn_800CD85C(self))
            fn_8011C258(lbl_8066BE10, 0x6E);
        else
            fn_8011C258(lbl_8066BE10, 0x78);
    } else {
        fn_8011C258(lbl_8066BE10, 0x14);
        fn_8010CDCC(*Controller_GetActor(self), 0x22, target, 0, 0x64, 0, 0);
    }
    fn_80130F88(fn_800CE5B0(self), target);
    fn_80041588(target, Controller_GetActor(self), 1);
    return 1;
fail:
    if (super)
        return 0;
    if (!f48 && fn_8009AFC8(*Controller_GetActor(self)) == 4 && !fn_8009B04C(*Controller_GetActor(self))) {
        fn_80097CE8(*Controller_GetActor(self), 0xA5, 0, 30.0f, 0, 7.5f, -1.0f);
        self->fE0 = Clock_GetGameMs(lbl_80593BE8) + 24000;
    }
    return 0;
}

int Controller_SkipToImpact(register ActorController *self)
{
    int f18 = 0;
    Channel *ch = (Channel *)(fn_8009AF80(*Controller_GetActor(self)) + 0x2C);
    Clip *clip = fn_804355C0(ch);
    if (!clip)
        return 0;
    float tag = fn_80199F24(clip, 0x53);
    if (tag >= ch->time) {
        if (fn_800CD0EC(self) && !(self->f10 & 1)) {
            float f28 = 10.0f;
            fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, f28, 0, 0, 0x20, 1, 0.0f, 0,
                        fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
            self->f10 |= 1;
        }
        if (Controller_IsTimerActive(self) && fn_80447434(ch) != 0.0f)
            self->fB8 -= (unsigned int)(1000.0f / fn_80447434(ch) * (tag - ch->time));
        fn_8019DB24(ch, tag);
        fn_8019BA58(fn_8009AF80(*Controller_GetActor(self)), 1, 1, 0);
        fn_8009AF80B(*Controller_GetActor(self))->clear();
        self->f18 |= 4;
        Physics_ZeroVelocity(*Controller_GetActor(self));
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        if (!Controller_IsMotionEnding(self)) {
            Ent *victim = (Ent *)(ActorSub *)Controller_GetTargetI(self);
            Controller_SetMotionEnding(*self, 1);
            if (victim && gameThing_IsActor(victim) && Actor_GetController(victim)) {
                Controller_SetMotionEnding(*Actor_GetController(victim), 1);
                Controller_SkipToImpact(Actor_GetController(victim));
            }
        }
        return 1;
    }
    return 0;
}

int Controller_TryAirThrow(register ActorController *self, int retarget)
{
    int f0C = -1;
    float f10 = 0.0f;
    Vector v18;
    Vector v28;
    Ent *f38 = Controller_GetHeld(self);
    Vector v40;
    float dist;
    float dot;
    int motion;
    int motion2;
    float reach;
    float az;
    ActorController *ctrl = 0;
    float rage;
    Actor *target;
    Vector v78;
    Vector v88;
    Vector v98;
    Vector vA8;
    int fB8 = 0;
    fn_800BEAC0(self, 0);
    fn_800C05BC(self);
    if (retarget) {
        target = (Actor *)Controller_GetTargetA(self);
        if (!target || !gameThing_IsActor(target))
            return 0;
        ctrl = Actor_GetController(target);
        if (!ctrl)
            return 0;
        Vector_Sub(&v40, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
        az = v40.z < 0.0f ? -v40.z : v40.z;
        fn_8042FB28(&v40)->z = 0.0f;
    } else {
        if (f38)
            return 0;
        target = (Actor *)fn_800E89B0A(self, fn_800B1884(*Controller_GetActor(self), 0xEB), fn_800B1884(*Controller_GetActor(self), 0x1D), 0, 0, 0);
        if (!target || !gameThing_IsActor(target) || !(ctrl = Actor_GetController(target)))
            goto fail;
        if (target->v1D0(0.15f))
            goto fail;
        ctrl = Actor_GetController(gameThing_AsPlayerChar(target));
        if (Controller_GetState(*ctrl) == 0xB)
            goto fail;
        if (Controller_GetState(*ctrl) == 9)
            goto fail;
        if (Controller_IsDown(*ctrl))
            goto fail;
        if (fn_800C4D70(ctrl, 1, 1.0f, 0))
            goto fail;
        Vector_Sub(&v40, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
        az = v40.z < 0.0f ? -v40.z : v40.z;
        fn_8042FB28(&v40)->z = 0.0f;
        dist = Vector_NormalizeLen(&v40);
        if (dist <= 0.0001f)
            goto fail;
        dot = Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &v40);
        self->f3F4 = 0;
        if (az > 1.5f)
            goto fail;
        Controller_GetActor(self)->v30(&v78, 0);
        target->v30(&v88, 0);
        Vector_Copy(&v98, fn_800B1724(*Controller_GetActor(self)));
        Vector_Copy(&vA8, fn_800B1724(*target));
        v98.z += 0.5f;
        vA8.z += 0.5f;
        if (fn_8004AC84(&v98, &vA8, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0x4D))
            goto fail;
        if (fn_8004AC84(&v78, &v88, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0x4D))
            goto fail;
    }
    self->f18 &= ~0x100004;
    gameThing_FaceDir(*Controller_GetActor(self), &v40);
    gameThing_FaceAway(target, fn_800B1750(*Controller_GetActor(self)));
    if (Controller_IsPowered(self) && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x25))) {
        motion = fn_8009AC68(gameThing_AsModel(target)) + 0xB3;
        motion2 = fn_8009AC68(gameThing_AsModel(target)) + 0xB6;
        rage = fn_800B1884(*Controller_GetActor(self), 0xBD);
        if (fn_800861EC(target))
            motion2 = 0xB9;
        fB8 = 1;
    } else {
        motion = fn_8009AC68(gameThing_AsModel(target)) + 0xAC;
        motion2 = fn_8009AC68(gameThing_AsModel(target)) + 0xAF;
        rage = fn_800B1884(*Controller_GetActor(self), 0xBC);
        if (fn_800861EC(target))
            motion2 = 0xB2;
    }
    reach = fn_8008FD58(fn_8009AE00(*Controller_GetActor(self)), motion);
    Physics_DisableCollision(*Controller_GetActor(self), target);
    self->f4E4 = gameThing_GetHandle(*target);
    Vector_AddScaled(&v28, fn_800B1724(*target), fn_800B1750(*target), reach);
    if (!retarget) {
        if (fn_80048EBC(self->vB8(), &v28, 0, fn_800B24AC(*target), Controller_GetActor(self)->vB0(), -0.11f, 0)) {
            Physics_EnableCollision(*Controller_GetActor(self), target);
            goto fail;
        }
    }
    f0C = fn_80097CE8(*Controller_GetActor(self), motion, 0, 30.0f, 0, 7.5f, -1.0f);
    if (f0C < 0) {
        Physics_EnableCollision(*Controller_GetActor(self), target);
        return 0;
    }
    Controller_SetMotionEnding(*self, 0);
    Controller_SetupHit(self, motion);
    Controller_StartTimedMove(*self, &v28, 0.1f);
    self->v30(0xB);
    Controller_StartTimer(self, f0C);
    Controller_SetUninterruptible(*self, 1);
    Physics_ZeroVelocity(*Controller_GetActor(self));
    fn_8019C514(fn_8009AF80(*gameThing_AsPlayerChar(target)), 1, 0);
    fn_8019C514(fn_8009AF80(*gameThing_AsPlayerChar(target)), 0, 0);
    fn_8009AF28(*gameThing_AsPlayerChar(target));
    fn_8009AEC8(*gameThing_AsPlayerChar(target), 0);
    fn_8019C408(fn_8009AF80(*gameThing_AsPlayerChar(target)));
    Physics_ZeroVelocity(*gameThing_AsPlayerChar(target));
    if (gameThing_IsPlayerChar(target) && Actor_GetController(gameThing_AsPlayerChar(target))) {
        Controller_DenyCancel(*Actor_GetController(gameThing_AsPlayerChar(target)));
        Controller_SetUninterruptible(*Actor_GetController(gameThing_AsPlayerChar(target)), 0);
        Controller_SetTarget(Actor_GetController(gameThing_AsPlayerChar(target)), Controller_GetActor(self), 1);
        Actor_GetController(gameThing_AsPlayerChar(target))->v130(motion2, 0, 1, self->f404, fn_8009AE00(*Controller_GetActor(self)),
                                                gameThing_GetHandle(*Controller_GetActor(self)), 0, 0);
        Controller_SetUninterruptible(*Actor_GetController(gameThing_AsPlayerChar(target)), 1);
    }
    Physics_DisableCollision(*Controller_GetActor(self), target);
    self->b40A = 0;
    self->b409 = 0;
    self->b40B = 1;
    self->b40C = 0x15;
    self->f410 = 0xCA;
    self->f418 = 0.0f;
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Physics_SetGravity(*target, 0, 0);
    fn_80086A2C(Controller_GetActor(self), rage);
    fn_80086A2C(gameThing_AsPlayerChar(target), -rage * fn_800B1884(*Controller_GetActor(self), 0xC2));
    fn_8011C258(lbl_8066BE10, 0x14);
    fn_8010CDCC(*Controller_GetActor(self), 0x22, target, 0, 0x64, 0, 0);
    fn_80130F88(fn_800CE5B0(self), target);
    return 1;
fail:
    return 0;
}

int fn_800E1570(register ActorController *self, int next)
{
    Controller_SetAttacking(self, 0);
    fn_800BB02C(self, 0);
    self->f18 &= ~0x80000000;
    self->f3F4 &= ~8;
    fn_800DA134(self);
    void *f0c = gameThing_FromHandle(self->f4E4);
    if (f0c)
        Physics_EnableCollision(*Controller_GetActor(self), f0c);
    fn_800CBE8C(self);
    Controller_StopVolumes(self);
    if (fn_800862AC(Controller_GetActor(self)) && fn_8009AD80(*Controller_GetActor(self)))
        fn_80446784(fn_8009AD80(*Controller_GetActor(self)));
    if (self->f10 & 2 && !Controller_IsSuspended(self))
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    self->f18 &= ~0x380000;
    Controller_GetActor(self)->f30 &= ~2;
    fn_800DBC90(self, 0);
    if (next != 0xB)
        fn_80041E80(gameThing_GetHandle(*Controller_GetActor(self)));
    fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0x104, 0, 0.0f, 0.0f, 0);
    Controller_GetActor(self)->f30 &= ~0x40000000;
    return 1;
}

int Controller_AttackEvent(register ActorController *self, int unused, int type, unsigned int value, int extra)
{
    Handle *f18;
    switch (type) {
    case 0x23: {
        if (value == 1)
            f18 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0x15, 2);
        else
            f18 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xA8), 0x15, 1);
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
    case 0x48:
        if (!(self->f10 & 0x1000) && self->f414 != 0.0f) {
            fn_80084A60(Controller_GetActor(self), self->f414);
            self->f10 |= 0x1000;
        }
        break;
    case 0x28:
        self->f10 |= 2;
        if (!Controller_IsSuspended(self))
            Physics_SetGravity(*Controller_GetActor(self), 0, 0);
        break;
    case 0x5A:
        self->f10 &= ~2;
        if (!Controller_IsSuspended(self))
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        break;
    case 0x2C:
    case 0x2F:
        self->f10 |= 4;
        self->f10 &= ~0x10;
        break;
    case 0x2D:
    case 0x30:
        self->f10 &= ~4;
        fn_800CC578(self, 0, 0);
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
    case 0x3C:
        Controller_StartVolume(self, 4);
        break;
    case 0x3D:
        fn_800E880C(self, 4);
        break;
    case 0x3E:
        Controller_StartVolume(self, 5);
        break;
    case 0x3F:
        fn_800E880C(self, 5);
        break;
    case 0x56:
        Controller_StartVolume(self, 6);
        break;
    case 0x57:
        fn_800E880C(self, 6);
        break;
    case 0x65:
        if (value)
            fn_800CBE8C(self);
        else
            fn_800CBE1C(self, Controller_GetTargetH(self));
        break;
    case 0x40:
        f18 = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (f18) {
            self->f18 |= 0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, f18, 0.0f, 30.0f / f18->f28, 1);
        }
        break;
    case 0x41:
        f18 = fn_8008FCEC(fn_8009AE00(*Controller_GetActor(self)), 0x137, 0, -1.0f);
        if (f18) {
            self->f18 &= ~0x1000;
            fn_8044667C(fn_8009AF80(*Controller_GetActor(self)) + 0xCC, f18, 1.0f, 30.0f / f18->f28, 1);
        }
        break;
    case 0x4C:
        self->f3F4 |= value;
        break;
    case 0x4D:
        self->f3F4 &= ~value;
        break;
    case 0x4E:
        self->b409 = (int)value - 1 >= 0 ? ((int)value - 1 <= 3 ? (int)value - 1 : 3) : 0;
        break;
    case 0x4F:
        self->b40B = value;
        if (extra)
            self->b40C = extra;
        else
            self->b40C = 0x15;
        break;
    case 0x50:
        self->b40A = value - 1 <= 3 ? value - 1 : 3;
        break;
    case 0x1C:
        switch (value) {
        case 0:
            self->f400 = 0x27;
            break;
        case 1:
            self->f400 = 0x28;
            break;
        case 2:
            self->f400 = 0x29;
            break;
        case 3:
            self->f400 = 0x2B;
            break;
        case 4:
            self->f400 = 0x2D;
            break;
        case 6:
            self->f400 = 0x2C;
            break;
        case 7:
            self->f400 = 0x2E;
            break;
        case 8:
            self->f400 = 0x37;
            break;
        case 9:
            self->f400 = 0x38;
            break;
        case 10:
            self->f400 = 0x3E;
            break;
        case 11:
            self->f400 = 0x3F;
            break;
        case 12:
            self->f400 = 0x5E;
            break;
        case 13:
            self->f400 = 0x60;
            break;
        case 14:
            self->f400 = 0x62;
            break;
        case 15:
            self->f400 = 0x2A;
            break;
        }
        break;
    case 0x1A:
        switch (value) {
        case 0:
            self->f3FC = 0x69;
            break;
        case 1:
            self->f3FC = 0x6C;
            break;
        case 2:
            self->f3FC = 0x6F;
            break;
        case 3:
            self->f3FC = 0x75;
            break;
        case 4:
            self->f3FC = 0x76;
            break;
        case 5:
            self->f3FC = 0x7F;
            break;
        case 6:
            self->f3FC = 0x84;
            break;
        case 7:
            self->f3FC = 0x72;
            break;
        case 8:
            self->f3FC = 0x73;
            break;
        case 9:
            self->f3FC = 0x7D;
            break;
        case 10:
            self->f3FC = 0x7E;
            break;
        case 11:
            self->f3FC = 0x80;
            break;
        case 12:
            self->f3FC = 0x65;
            break;
        case 13:
            self->f3FC = 0x6A;
            break;
        case 14:
            self->f3FC = 0x6B;
            break;
        case 15:
            self->f3FC = 0x6D;
            break;
        case 16:
            self->f3FC = 0x6E;
            break;
        case 17:
            self->f3FC = 0x70;
            break;
        case 18:
            self->f3FC = 0x71;
            break;
        case 19:
            self->f3FC = 0x66;
            break;
        case 20:
            self->f3FC = 0x67;
            break;
        case 21:
            self->f3FC = 0x68;
            break;
        case 22:
            self->f3FC = 0x81;
            break;
        case 23:
            self->f3FC = 0x82;
            break;
        case 24:
            self->f3FC = 0x83;
            break;
        }
        break;
    case 0x4B:
        self->b408 = value <= 10 ? value : 10;
        break;
    case 0x64:
        self->f3F8 = 0.0f;
        break;
    case 0x1B:
        switch (value) {
        case 0:
            self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x16);
            break;
        case 1:
        default:
            self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
            break;
        case 2:
            self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
            break;
        case 3:
            self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
            break;
        case 4:
            self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x1A);
            break;
        }
        break;
    case 6:
        self->f404 = (float)value * 0.01f;
        self->f404 = self->f404 >= 0.2f ? (self->f404 <= 10.0f ? self->f404 : 10.0f) : 0.2f;
        break;
    case 5:
        fn_800E6B44(self, 0);
        break;
    case 0x1F:
        fn_800E6B44(self, 1);
        break;
    case 0x20:
        fn_800E6B44(self, 4);
        break;
    case 0x21:
        fn_800E6B44(self, 5);
        break;
    case 4:
        fn_800F0C70(self, 1, 0, 0, 0);
        break;
    case 0x16:
        if (!Controller_GetActor(self)->v1D0(0.15f)) {
            if ((fn_800CD0EC(self) || fn_800CD064(self)) && Controller_SkipToImpact(self))
                break;
            fn_8009AEC8(*Controller_GetActor(self), 0);
            Controller_StartTimer(self, 0);
            self->v30(5);
        }
        break;
    case 0x58:
        self->b3EF = value <= 4 ? value : 4;
        break;
    case 0x12:
        Controller_AllowCancel(self);
        break;
    case 0x67:
        self->f10 |= 0x10000;
        break;
    case 0x63:
        if (value)
            self->f10 |= 0x2000;
        else
            self->f10 &= ~0x2000;
        break;
    case 0x59:
        f18 = (Handle *)Controller_GetTargetH(self);
        if (f18 && gameThing_IsActor(f18) && Actor_GetController(f18) && Controller_GetState(*Actor_GetController(f18)) == 0xC) {
            if (value) {
                self->f10 |= 0x400;
                Actor_GetController(f18)->f10 |= 2;
            } else {
                self->f10 &= ~0x400;
                Actor_GetController(f18)->f10 &= ~2;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

int Controller_AttackContact(register ActorController *self, Ent *other, Contact *c, int a, int b)
{
    int f20 = fn_8009B04C(*Controller_GetActor(self));
    if (other && gameThing_IsProp(other) && other == Controller_GetTarget(self) && !fn_800CD064(self) && Controller_GetActor(self)->v1D0(0.15f))
        self->f18 |= 0x100000;
    if (self->f3F4 & 8 && other) {
        Vector v28;
        Vector v38;
        self->f3F4 &= ~8;
        fn_80434BA4(&v28, fn_80436684(c->p10));
        fn_80434BA4(&v38, fn_804366AC(c->p10));
        self->b408 = 0;
        Controller_LandHit(self, other, &v28, &v38, 0, 0, 1, 0xFF, 0xFF, 0);
        Controller_StopVolumes(self);
        return 1;
    }
    return 0;
}

int Controller_TryJumpAttack(register ActorController *self, int a)
{
    int air = (self->f10 & 0x40) || a;
    int motion;
    float f14 = fn_800B1884(*Controller_GetActor(self), 1);
    int f18 = 0;
    int f1C = 0;
    if (self->f18 & 0x80)
        return 0;
    fn_800BEAC0(self, 1);
    fn_800C05BC(self);
    self->f3C = 0;
    if (Controller_IsPowered(self)) {
        if (Controller_GetState(*self) == 0x1E || fn_8009AFC8(*Controller_GetActor(self)) == 0x119) {
            motion = 0x49;
            air = 1;
            f18 = 1;
            if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xE6))) {
                f1C = 1;
                Controller_SetPowered(self, 0);
            }
        } else if (Controller_GetState(*self) == 0x21) {
            motion = 0x4B;
            f14 = fn_800B1884(*Controller_GetActor(self), 2);
            air = 1;
            f18 = 1;
            if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xE6))) {
                f1C = 1;
                Controller_SetPowered(self, 0);
            }
        } else if (air) {
            motion = 0x3C;
            if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xE1))) {
                f1C = 1;
                Controller_SetPowered(self, 0);
            }
        } else {
            if (!(self->f10 & 0x20))
                return 0;
            motion = 0x3B;
            if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x23))) {
                f1C = 1;
                Controller_SetPowered(self, 0);
            }
        }
    }
    if (!Controller_IsPowered(self) || f1C) {
        if (Controller_GetState(*self) == 0x1E || fn_8009AFC8(*Controller_GetActor(self)) == 0x119) {
            motion = 0x48;
            air = 1;
            f18 = 1;
        } else if (Controller_GetState(*self) == 0x21) {
            motion = 0x4A;
            f14 = fn_800B1884(*Controller_GetActor(self), 2);
            air = 1;
            f18 = 1;
        } else if (air) {
            motion = 0x39;
        } else {
            if (!(self->f10 & 0x20))
                return 0;
            motion = 0x37;
        }
        if (f1C) {
            self->f414 = 0.0f;
            if (!fn_8008582C(Controller_GetActor(self)))
                HandleList_Invoke(lbl_8057217C, fn_8043B31C(fn_800CE5B0(self)));
        }
    }
    Vector v20;
    Vector v30;
    float f40 = fn_800CC1D4(self, 0, &v20);
    Ent *target;
    float dist;
    if (f40 > 0.2f && !Controller_IsAI(self)) {
        Vector_Copy(&v30, &v20);
    } else if (Controller_IsAI(self)) {
        target = fn_80134870(fn_80085980(Controller_GetActor(self)));
        if (target && gameThing_IsActor(target))
            dist = fn_8015F538(fn_80085980(Controller_GetActor(self)), fn_800B1724(*target), &v30);
        else
            Vector_Copy(&v30, fn_800B1750(*Controller_GetActor(self)));
    } else {
        Vector_Copy(&v30, fn_800B1750(*Controller_GetActor(self)));
    }
    if ((motion == 0x3B || motion == 0x3C) && fn_80086374(Controller_GetActor(self)))
        target = Controller_FindRangedTarget(self, fn_800B1884(*Controller_GetActor(self), 0xA), fn_800B1884(*Controller_GetActor(self), 9),
                             fn_800B1884(*Controller_GetActor(self), 0x14), 0, &v30);
    else
        target = fn_800E906C(self, air, f18);
    if (!target && Controller_IsAI(self) && fn_80134870(fn_80085980(Controller_GetActor(self)))
        && gameThing_IsActor(fn_80134870(fn_80085980(Controller_GetActor(self)))))
        target = fn_80134870(fn_80085980(Controller_GetActor(self)));
    if (target) {
        Vector v50;
        Vector v60;
        fn_800B16D8(target, &v50);
        Vector_Sub(&v60, &v50, fn_800B1724(*Controller_GetActor(self)));
        v60.z = 0.0f;
        dist = Vector_NormalizeLen(&v60);
        gameThing_FacePoint(*Controller_GetActor(self), &v50);
        if (gameThing_IsActor(target) && fn_80085928(gameThing_AsActor(target)))
            fn_800B9CE8(fn_80085928(gameThing_AsActor(target)), 4, 0, Controller_GetActor(self));
        float reach = fn_8008FD58(fn_8009AE00(*Controller_GetActor(self)), motion);
        if ((reach - dist < 0.0f ? -(reach - dist) : reach - dist) < 0.5f) {
            Vector v78;
            Vector_AddScaled(&v78, fn_800B1724(*Controller_GetActor(self)), &v60, dist - reach);
            v78.z = fn_800B1724(*Controller_GetActor(self))->z;
            Controller_StartTimedMove(*self, &v78, 0.1f);
        }
        Controller_SetTarget(self, target, 1);
    } else {
        Controller_SetTarget(self, 0, 1);
    }
    self->f18 |= 0x80;
    if (air)
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    else
        Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    Controller_StartAttack(self, motion, 1);
    return 1;
}

int fn_800E339C(register ActorController *self)
{
    Ent *node = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xEC), fn_800B1884(*Controller_GetActor(self), 0x4C), 0, 0, 1);
    if (self->f18 & 0x80)
        return 0;
    fn_800BEAC0(self, 0);
    fn_800C05BC(self);
    Vector_Copy(&self->f430, fn_800B1724(*Controller_GetActor(self)));
    self->f430.z = self->f430.z - 40.0f;
    Vector_AddScaledTo(&self->f430, fn_800B1750(*Controller_GetActor(self)), 40.0f);
    if (node) {
        Vector v10;
        Vector v20;
        fn_800B16D8(node, &v10);
        Vector_Sub(&v20, &v10, fn_800B1724(*Controller_GetActor(self)));
        float f30;
        float f34 = v20.z;
        v20.z = 0.0f;
        f30 = Vector_NormalizeLen(&v20);
        if (f34 < -2.0f && f30 > 2.0f) {
            if (gameThing_IsActor(node) && fn_80085928(gameThing_AsActor(node))) {
                fn_800B9CE8(fn_80085928(gameThing_AsActor(node)), 4, 0, Controller_GetActor(self));
            }
            gameThing_FacePoint(*Controller_GetActor(self), &v10);
            Vector_Copy(&self->f430, &v10);
        }
    }
    int state = 0x42;
    if (Controller_IsPowered(self)) {
        if (fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x23)))
            state = 0x45;
    }
    self->v30(0x11);
    int handle = fn_80097CE8(*Controller_GetActor(self), state, 0, 30.0f, 0, 7.5f, -1.0f);
    if (handle > 0)
        Controller_StartTimer(self, handle);
    Controller_SetupHit(self, state);
    return 1;
}

int fn_800E3720(register ActorController *self, int unused)
{
    self->f55C = 0;
    fn_800BEAC0(self, 0);
    fn_800C05BC(self);
    fn_800CC578(self, 0, 0);
    fn_800CC3CC(self);
    self->f10 = 0;
    Controller_SetAttacking(self, 1);
    fn_800DA254(self, Controller_IsPowered(self), 255, 255, 255, 255);
    if (Controller_IsPowered(self)) {
        self->f10 |= 0x80;
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x18);
        self->f3FC = 0x6F;
    } else {
        self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x17);
        self->f3FC = 0x6C;
    }
    Actor *a = Controller_GetActor(self);
    Ent *c = Controller_GetTarget(self);
    if (fn_80095608A(a) || fn_80085D3C(a)) {
        if (c && gameThing_IsActor(c)) {
            void *d = gameThing_AsActor(c);
            if (d && (fn_80085D3C(d) || fn_80095608A(d)))
                fn_8003EE24(gameThing_GetHandle(*Controller_GetActor(self)), gameThing_GetHandle(*c), 0, 0);
        }
    }
    return 1;
}

void fn_800E3934(register ActorController *self)
{
    int f8 = 0;
    int type = fn_8009B04C(*Controller_GetActor(self));
    int isFlag = type == 0x45;
    int f14 = 0;
    Vector v18;
    Physics_GetVelocity(*Controller_GetActor(self), &v18);
    if (fn_80440EDC(&v18) < 1.0f) {
        if (self->f55C == 0)
            self->f55C = Clock_GetGameMs(lbl_80593BE8);
    } else {
        self->f55C = 0;
    }
    if (self->f55C != 0 && self->f55C + 3000 < Clock_GetGameMs(lbl_80593BE8)) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(6);
        return;
    }
    if (Controller_IsTimerActive(self)) {
        fn_800BDF20(self);
        switch (type) {
        case 0x42:
        case 0x45:
            f14 = fn_800C4D70(self, 1, 0.0f, 0);
            break;
        }
    }
    if (!Controller_IsTimerActive(self)) {
        switch (type) {
        case 0x45:
            fn_80097CE8(*Controller_GetActor(self), 0x47, 0, 30.0f, 0, 7.5f, -1.0f);
            if (fn_800419AC()) {
                if (fn_80041F00(gameThing_GetHandle(*Controller_GetActor(self)))) {
                    float f28;
                    if (isFlag)
                        f28 = fn_800B1884(*Controller_GetActor(self), 0xA1);
                    else
                        f28 = fn_800B1884(*Controller_GetActor(self), 0xA0);
                    fn_80040CE0(Controller_GetActor(self), &self->f430, f28, 0);
                }
            }
            break;
        case 0x42:
            fn_80097CE8(*Controller_GetActor(self), 0x44, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 0x43:
        case 0x46:
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(2);
            return;
        }
        f14 = fn_800C4D70(self, 1, 0.0f, 1);
        Vector v30;
        Vector_Sub(&v30, &self->f430, fn_800B1724(*Controller_GetActor(self)));
        Vector v40;
        Vector_Copy(&v40, &v30);
        v40.z = 0.0f;
        float f28 = fn_80434040(&v40);
        f28 = f28 - fn_800B2670(*Controller_GetActor(self));
        Vector_Normalize(&v30);
        if (f28 > 0.1f && Vector_Dot(&v30, fn_800B1750(*Controller_GetActor(self))) > 0.0f) {
            if (isFlag)
                fn_80435530(&v30, fn_800B1884(*Controller_GetActor(self), 0xA1));
            else
                fn_80435530(&v30, fn_800B1884(*Controller_GetActor(self), 0xA0));
            fn_80065CB0A(*Controller_GetActor(self), &v30);
            gameThing_FacePoint(*Controller_GetActor(self), &self->f430);
        } else {
            f14 = 1;
        }
    }
    f8 = fn_800E8884(self);
    if (f14) {
        int handle;
        Controller_StartTimer(self, 0);
        if (type == 0x47)
            handle = fn_80097CE8(*Controller_GetActor(self), 0x46, 0, 30.0f, 0, 7.5f, -1.0f);
        else
            handle = fn_80097CE8(*Controller_GetActor(self), 0x43, 0, 30.0f, 0, 7.5f, -1.0f);
        Controller_StartTimer(self, handle);
        self->f18 |= 0x80;
        return;
    } else if (f8) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(5);
    }
}

int fn_800E3FC8(register ActorController *self, int next)
{
    fn_800DA134(self);
    Controller_StopVolumes(self);
    Controller_SetAttacking(self, 0);
    fn_80041E80(gameThing_GetHandle(*Controller_GetActor(self)));
    return 1;
}

int fn_800E4048(register ActorController *self)
{
    if (Clock_GetGameMs(lbl_80593BE8) < self->fD4)
        return 0;
    Vector dir;
    float len = fn_800CC1D4(self, 0, &dir);
    if (len < 0.1f)
        return 0;
    float fwd = Vector_Dot(&dir, fn_800B1750(*Controller_GetActor(self)));
    float side = Vector_Dot(&dir, fn_800B17A8(*Controller_GetActor(self)));
    int motion;
    if ((fwd < 0.0f ? -fwd : fwd) > (side < 0.0f ? -side : side)) {
        if (fwd > 0.0f)
            motion = 0x56;
        else
            motion = 0x5A;
    } else {
        if (side < 0.0f)
            motion = 0x58;
        else
            motion = 0x59;
    }
    self->v30(0x1C);
    Controller_StartTimer(self, fn_80097CE8(*Controller_GetActor(self), motion, 1, 30.0f, 0, 7.5f, -1.0f));
    return 1;
}

int fn_800E4268(register ActorController *self, int prev)
{
    if (fn_8008618C(Controller_GetActor(self))
        && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
        return 0;
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->v30(1);
        return 0;
    }
    self->fC8 = 1;
    self->fC4 = 0;
    int handle = 0;
    if (Controller_GetState(*self) != 0x1C && self->fC4 < Clock_GetGameMs(lbl_80593BE8))
        handle = fn_80097CE8(*Controller_GetActor(self), 0x4D, 0, 30.0f, 0, 7.5f, -1.0f);
    if (handle > 0) {
        Controller_StartTimer(self, handle);
        self->f10 = 1;
    } else {
        fn_80097CE8(*Controller_GetActor(self), 0x4C, 0, 30.0f, 0, 7.5f, -1.0f);
        Controller_StartTimer(self, 500);
        self->f10 = 0;
    }
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    fn_80097CE8(*Controller_GetActor(self), 0x4C, 1, 30.0f, 0, 7.5f, -1.0f);
    Controller_SetBlocking(self, 1);
    return 1;
}

void fn_800E44DC(register ActorController *self)
{
    int motion = fn_8009B04C(*Controller_GetActor(self));
    int held = 0;
    int active = 0;
    Ent *target = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xE8), fn_800B1884(*Controller_GetActor(self), 0xE9), 1, 0, 0);
    if (fn_8008618C(Controller_GetActor(self))
        && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE)) {
        self->v30(2);
        return;
    }
    if (!fn_800C388C(self, 0, 0, 0.7f, 0)) {
        self->v30(5);
        return;
    }
    int super = fn_800CC148(self, 0) && ((fn_800CC148(self, 7) && !Controller_IsAI(self)) || fn_800CC148(self, 0x17));
    if (fn_800861BC(Controller_GetActor(self))) {
        self->v30(0x16);
        return;
    }
    if (super && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x26))) {
        if (fn_800CCD8C(self)) {
            if (Controller_CanCancel(self) && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x26) * 0.5f)) {
                self->v30(0x16);
                return;
            }
        } else if (fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0xFA))) {
            self->v30(0x16);
            return;
        }
    }
    if (fn_800CC148(self, 0))
        held = 1;
    if (Controller_IsTimerActive(self)) {
        Physics_SetFriction(*Controller_GetActor(self), 0.0f);
        fn_800BDF20(self);
        active = 1;
        if (Controller_CanCancel(self) && fn_800CCD8C(self)) {
            Vector dir;
            if (fn_800CC1D4(self, 0, &dir) > 0.1f) {
                Controller_StartTimer(self, 0);
                Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                Physics_ZeroVelocity(*Controller_GetActor(self));
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(2);
                return;
            }
            if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
                return;
            if (fn_800CC148(self, 9) && fn_800CBF20(self)) {
                self->v30(0x17);
                return;
            }
            if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
                return;
            if (fn_800CC0BC(self, 0x12) && fn_800DF03C(self, 0, 0))
                return;
        }
        if (motion == 0x4E) {
            if (held) {
                fn_8009AEC8(*Controller_GetActor(self), 0);
                fn_800CC3A4(self);
            }
            fn_800CB7A0(self);
        } else if (!held) {
            Controller_SetBlocking(self, 0);
        }
        if (target && gameThing_IsPlayerChar(target) && !fn_800CCCBC(*Actor_GetController(gameThing_AsPlayerChar(target)))) {
            Vector dir;
            Vector_Sub(&dir, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
            dir.z = 0.0f;
            Vector_Normalize(&dir);
            gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
        }
        if (motion == 0x4D)
            fn_800E4048(self);
        return;
    } else {
        Physics_SetFriction(*Controller_GetActor(self), 4.0f);
        Physics_ZeroVelocity(*Controller_GetActor(self));
        if (motion == 0x4E) {
            self->v30(2);
            fn_8009AEC8(*Controller_GetActor(self), 0);
            return;
        } else if (motion) {
            if (!Controller_IsAI(self))
                self->f10 = 0;
            fn_8009AEC8(*Controller_GetActor(self), 0);
        }
    }
    fn_800BED04(self, 0, 0);
    fn_800C05BC(self);
    if (held && !active) {
        Controller_SetBlocking(self, 1);
        if (target && gameThing_IsPlayerChar(target) && !fn_800CCCBC(*Actor_GetController(gameThing_AsPlayerChar(target)))) {
            Vector dir;
            Vector_Sub(&dir, fn_800B1724(*target), fn_800B1724(*target));
            dir.z = 0.0f;
            Vector_Normalize(&dir);
            gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
        }
    } else if (!active) {
        int handle = fn_80097CE8(*Controller_GetActor(self), 0x4E, 0, 30.0f, 0, 7.5f, -1.0f);
        if (handle > 0) {
            Controller_StartTimer(self, handle);
        } else {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(2);
            handle = 1000;
        }
        Controller_SetBlocking(self, 0);
        return;
    }
    if (fn_800E4048(self))
        return;
}

int fn_800E4F3C(register ActorController *self, int next)
{
    if (fn_8009B04C(*Controller_GetActor(self)) == 0x4C)
        fn_8009AEC8(*Controller_GetActor(self), 0);
    self->fC8 = 0;
    Controller_SetBlocking(self, 0);
    return 1;
}

int Controller_BlockEvent(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        break;
    case 0x10:
        fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
        return 1;
    case 0x27:
        self->f10 = 0;
        break;
    case 0x12:
        Controller_AllowCancel(self);
        break;
    }
    return 0;
}

int fn_800E50AC(register ActorController *self, int unused)
{
    self->fC8 = 1;
    self->fC4 = 0;
    fn_80097CE8(*Controller_GetActor(self), 0x55, 0, 30.0f, 0, 7.5f, -1.0f);
    fn_80097CE8(*Controller_GetActor(self), 0x55, 1, 30.0f, 0, 7.5f, -1.0f);
    self->f10 = 0x80;
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Physics_SetKeyframed(*Controller_GetActor(self), 1);
    self->f10 |= 0x80;
    fn_800BED04(self, 1, 1);
    fn_800C05BC(self);
    self->f3A4 = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xCB), 0xFF, 0xFF);
    if (self->f3A4)
        self->f3A4->s56();
    self->f534 = fn_80114950(gameThing_GetHandle(*Controller_GetActor(self)), 0x35);
    fn_80114D70(self->f534, 1000);
    Handle *h = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xCC), 0xFF, 0xFF);
    if (h)
        h->s56();
    return 1;
}

void fn_800E5308(register ActorController *self)
{
    float scale = fn_800B1884(*Controller_GetActor(self), 0x26);
    if (fn_800861BC(Controller_GetActor(self)))
        scale = 0.0f;
    if (!fn_80084A60(Controller_GetActor(self), Clock_GetGameDelta(lbl_80593BE8) * scale)) {
        self->v30(2);
        return;
    }
    if (!fn_800C388C(self, 0, 0, 0.7f, 0)) {
        self->v30(5);
        return;
    }
    int ok;
    ok = fn_800CC148(self, 0) && ((fn_800CC148(self, 7) && !Controller_IsAI(self)) || fn_800CC148(self, 0x17));
    if (fn_800861BC(Controller_GetActor(self)))
        ok = fn_800CC148(self, 0);
    if (!ok) {
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(2);
        return;
    }
    self->fC8 += fn_804324EC(lbl_80593BE8);
    if (!(lbl_8066C7D8 & 3) && fn_8008627C(Controller_GetActor(self))) {
        Query q;
        Ent *e;
        unsigned int i;
        ActorController *other;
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
                    && Actor_GetController(gameThing_AsActor(e))->v130(0x6F, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0)
                    && Controller_IsDown(*other))
                    Controller_SetDown(other, 0);
            }
            lbl_8066F060 = 3;
            fn_8010CDCC(*Controller_GetActor(self), 0xE, 0, 0, 100, 0, 0);
        }
    }
    Controller_SetBlocking(self, 1);
    Ent *t = Controller_GetTarget(self);
    if (t && gameThing_IsPlayerChar(t) && !fn_800CCCBC(*Actor_GetController(gameThing_AsPlayerChar(t)))) {
        Vector v;
        Vector_Sub(&v, fn_800B1724(*t), fn_800B1724(*Controller_GetActor(self)));
        v.z = 0.0f;
        Vector_Normalize(&v);
        if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &v) > 0.0f)
            gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*t));
    }
}

int fn_800E592C(register ActorController *self, int unused)
{
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    self->fC8 = 0;
    self->f3A4 = fn_80393B28(*Controller_GetActor(self), self->f3A4);
    if (self->f3A4)
        self->f3A4->s54();
    if (fn_800861BC(Controller_GetActor(self))) {
        Handle *h = fn_80393A60(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0x51), 0);
        if (h)
            h->s54();
    }
    fn_80114D70(self->f534, 0);
    Handle *g = fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), 0xCD), 0xFF, 0xFF);
    if (g)
        g->s56();
    Controller_SetBlocking(self, 0);
    return 1;
}

int fn_800E5B2C(register ActorController *self, Ent *other, Vector *pos, Vector *dir, float f, int u1, int u2)
{
    int near = Vector_Distance(fn_800B1724(*other), fn_800B1724(*Controller_GetActor(self))) < 2.0f;
    if ((Controller_IsAI(self) && AI_IsBehaviorEnabled(fn_80085980(Controller_GetActor(self)), 7) && near && fn_800CCF60(self))
        || Controller_GetState(*self) == 0x22) {
        Ent *x = other;
        if (gameThing_IsProp(x)
            && (fn_8008572C(Controller_GetActor(self), x) || (fn_8008615C(Controller_GetActor(self)) && Controller_IsPowered(self)))
            && !fn_800A4130(x)) {
            if (fn_8009AC94(x) != gameThing_GetHandle(*Controller_GetActor(self)))
                fn_80086818(Controller_GetActor(self), fn_80433D20(lbl_8066C6C8, 7, 0));
            fn_800CD894(self, gameThing_GetHandle(*x), 0);
            fn_800F8190(self, x);
            self->v30(0x13);
            Physics_ZeroVelocity(*x);
            int clip;
            if (!fn_800A43A0(x))
                clip = fn_80097CE8(*Controller_GetActor(self), 0xE1, 0, 30.0f, 0, 7.5f, -1.0f);
            else
                clip = fn_80097CE8(*Controller_GetActor(self), 0xE0, 0, 30.0f, 0, 7.5f, -1.0f);
            if (!Controller_GetActor(self)->v1D0(0.15f))
                clip = fn_80097CE8(*Controller_GetActor(self), 0xE2, 0, 30.0f, 0, 7.5f, -1.0f);
            if (clip > 0)
                Controller_StartTimer(self, clip);
            fn_803A0588(lbl_8064AA80, 0, 0, 0, 0, pos, dir, 0);
            return 1;
        }
    }
    return 0;
}

int Controller_CanSwat(register ActorController *self, Ent *other)
{
    if (!other)
        return 0;
    if (fn_800B23EC(other))
        return 0;
    if (!fn_800B24AC(*other))
        return 0;
    if (fn_800A4190(other))
        return 0;
    if (fn_800B1D48(other) != 3 || fn_80317960(*fn_800B24ACA(*other)).fn_80436294())
        return 0;
    if (Physics_IsKeyframed(other) && !fn_800B23BC(other))
        return 0;
    if (!fn_800A4370(other) && !fn_800A4130(other))
        return 0;
    if (!fn_8008572C(Controller_GetActor(self), other))
        return 0;
    return 1;
}

int fn_800E6094(register ActorController *self, Ent *other)
{
    int base = fn_800A4468(other);
    float f10;
    float f14;
    Actor *p = 0;
    int ret = 0;
    if (!Controller_CanSwat(self, other))
        return 0;
    if (Controller_IsPowered(self)) {
        f14 = fn_800B1884(*Controller_GetActor(self), base + 0x7D);
        f10 = fn_800B1884(*Controller_GetActor(self), base + 0x7A);
    } else {
        f10 = fn_800B1884(*Controller_GetActor(self), base + 0x74);
        f14 = fn_800B1884(*Controller_GetActor(self), base + 0x77);
    }
    if (((Prop *)other)->f2D4) {
        fn_80393938(other, fn_803A20D8(lbl_8064AA80, 0, other, 0, ((Prop *)other)->f2D4, 0, 0, 0.0f), 1);
    }
    if (Physics_IsKeyframed(other) && ((Prop *)other)->f2D8) {
        fn_80393938(other, fn_803A20D8(lbl_8064AA80, 0, other, 0, ((Prop *)other)->f2D8, 0, 0, 0.0f), 1);
    }
    Physics_SetKeyframed(*other, 0);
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
        fn_80434BA4(&v20, fn_80318E84(fn_800B24AC(*other)));
        p->v30(&v38, 0);
        Vector_Sub(&v58, &v38, &v20);
        Vector_Normalize(&v58);
        if (!Math_LaunchAngles(&v20, &v38, f14, 20.0f, &f30, &f34))
            goto steer;
        f68 = f34;
        if (f34 > 70.0f)
            f68 = f30;
        if (f68 < -50.0f)
            goto steer;
        fn_8042FB28(&v48)->x = f68;
        fn_8042FB28(&v48)->z = Vector_Heading(&v58);
        fn_8042FB28(&v48)->y = 0.0f;
        {
            Vector v70;
            fn_801BEBBC(&v70, lbl_80593DD0, &v48);
            fn_80435530(&v70, f14);
            Physics_SetVelocity(other, &v70);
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
        Physics_SetVelocity(other, &v70);
        ret = 1;
    }
    if (fn_800B24AC(*other)) {
        Vec4 w((float)fn_80171F8C() * 4.656612873077393e-10f * 15.0f, 0.0f, (float)fn_80171F8C() * 4.656612873077393e-10f * 20.0f, 0.0f);
        fn_803190C4(fn_800B24AC(*other), (Vector *)&w);
    }
    Controller_SetTimedValue(self, gameThing_GetHandle(*other), 1000);
    return ret;
}

void fn_800E673C(register ActorController *self, int a, int b, void *c, Vector *pos, Vector *dir, unsigned char flags, unsigned char f2)
{
    unsigned char fl;
    int x;
    if (f2 && !(self->f18 & 0x1000))
        return;
    fl = 0;
    x = fn_8009ABC0(*Controller_GetActor(self));
    Vector v;
    Vector *pv = 0;
    if (dir) {
        Vector_Negate(&v, dir);
        pv = &v;
    }
    if (c && gameThing_IsActor(c)) {
        Actor *act = Controller_GetActor(self);
        int g = act->f3DC;
        if (g) {
            if (Controller_IsPowered(self))
                fl |= 1;
            if (fn_80086B6C(Controller_GetActor(self)))
                fl |= 2;
        }
        if (self->b408 && !(flags & 8))
            fn_8039F4D8(lbl_8064AA80, fn_800ACD20(*Controller_GetActor(self), self->b408 + 0x4F), gameThing_AsActor(c), pos, dir, 1, 0.0f, -99999.0f, 0, 0, 0.0f);
        if (flags & 0x10)
            fn_803A0588(lbl_8064AA80, a, b, gameThing_AsActorA(*Controller_GetActor(self)), gameThing_AsActor(c), pos, dir, fl);
        else if (flags & 0x20)
            fn_803A0674(lbl_8064AA80, a, b, gameThing_AsActorA(*Controller_GetActor(self)), gameThing_AsActor(c), pos, dir, fl);
        else if ((flags & 8) || (flags & 2))
            fn_803A07C4(lbl_8064AA80, a, b, gameThing_AsActorA(*Controller_GetActor(self)), gameThing_AsActor(c), pos, dir, fl);
    } else {
        if (Controller_IsPowered(self))
            fl |= 1;
        if (fn_80086B6C(Controller_GetActor(self)))
            fl |= 2;
        fn_8039FF60(lbl_8064AA80, a, b, gameThing_AsActorA(*Controller_GetActor(self)), c, pos, dir, fl, f2);
    }
}

void fn_800E6B44(register ActorController *self, unsigned int slot)
{
    Vector pos;
    int kind;
    int index;
    if (!(self->f10 & 0x1000) && self->f414 != 0.0f) {
        fn_80084A60(Controller_GetActor(self), self->f414);
        self->f10 |= 0x1000;
    }
    if (fn_800CD064(self)) {
        if (!Controller_GetTarget(self))
            return;
        switch (slot) {
        case 0:
            kind = 0x15;
            index = 1;
            break;
        case 1:
            kind = 0x15;
            index = 2;
            break;
        case 4:
            kind = 0x13;
            index = 2;
            break;
        case 5:
            kind = 0x13;
            index = 1;
            break;
        }
        if (!fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), kind, index, &pos, 0))
            return;
        self->f3FC = 0;
        Controller_LandHit(self, Controller_GetTargetA(self), &pos, fn_800B1750(*Controller_GetActor(self)), 0, 0, 1, 0xFF, 0xFF, 0);
    } else {
        Volume *s = &self->volumes[slot];
        fn_800F46D8(s);
    }
}

void fn_800E6D54(register ActorController *self, Actor *a, Vector *pos, Vector *dir, int d, unsigned char e, int f, int g, int h)
{
    fn_80130F88(fn_800CE5B0(self), a);
    ActorController *tc = Actor_GetController(a);
    int blocking = 0;
    int superblock = 0;
    int i40 = 0;
    int stopped = 0;
    unsigned char fl = 0;
    float dot;
    float angle;
    float cone;
    float guard;
    int id;
    int x;
    if (fn_80085F4C(a))
        return;
    if (Controller_IsInvulnerable(tc))
        return;
    if (Controller_IsAI(self) && Actor_GetController(a) && Controller_IsAIA(*Actor_GetController(a)))
        return;
    if (Controller_IsDown(*tc)) {
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x2C: case 0x2D:
        case 0x33: case 0x34: case 0x35:
        case 0x39: case 0x3A:
        case 0x3C: case 0x3D:
        case 0x42:
        case 0x45:
        case 0x48: case 0x49: case 0x4A: case 0x4B:
        case 0xF1:
            break;
        default:
            return;
        }
    }
    if (Controller_IsBlocking(tc)) {
        blocking = 1;
        fl |= 4;
        if (Controller_GetState(*tc) == 0x16) {
            superblock = 1;
            fl |= 2;
            stopped = 1;
            fl &= ~8;
            fn_800D98B0(a, self->f3F8, 0.0f, 1);
        } else {
            if (Vector_Dot(fn_800B1750(*Controller_GetActor(self)), fn_800B1750(*a)) < -0.56 && Controller_GetState(*tc) == 0x15
                && fn_8009B04C(*a) == 0x4D && (tc->f10 & 1)) {
                if (self->f10 & 0x2000) {
                    fn_800D9408(a, Controller_GetActor(self), "SoftRedirect", 0, 0xFFA08000);
                    Controller_StartAttack(tc, 0x50, 0);
                    self->v130(0x5F, 0, 0, 1.0f, 0, 0, 0, 0);
                } else {
                    fn_800D9408(a, Controller_GetActor(self), "HardRedirect", 0, 0xFFA08000);
                    Controller_StartAttack(tc, 0x4F, 0);
                    self->v130(0x5E, 0, 0, 1.0f, 0, 0, 0, 0);
                }
                fn_80086818(a, fn_80433D20(lbl_8066C6C8, 5, 0));
                fl |= 0x10;
                fn_800E673C(self, 1, d, a, pos, dir, fl, e);
                return;
            }
            dot = Vector_Dot(fn_800B1750(*Controller_GetActor(self)), fn_800B1750(*a));
            angle = 140.0f;
            cone = angle / 180.0f + -1.0f;
            guard = fn_800B18EC(*a, d + 0x81);
            if (dot > cone) {
                stopped = 0;
                fl &= ~8;
            } else if (guard < self->f3F8) {
                fn_800D9408(Controller_GetActor(self), 0, "BlockBroken", 0, 0xFFA08000);
                fl |= 0x20;
                fn_800E8628(Actor_GetController(a), self->f3FC);
                self->f3FC = 0;
                stopped = 1;
            } else {
                fn_800D98B0(a, self->f3F8, guard, 0);
                stopped = 1;
                fl |= 8;
            }
        }
    }
    fn_800E673C(self, 1, d, a, pos, dir, fl, e);
    id = 200;
    if (Controller_IsHolding(self) && Controller_GetHeld(self) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self))))
        id = fn_8009ABEC(*gameThing_AsPropA(Controller_GetHeld(self)));
    else if ((g == 0x28 || g == 0x2A) && (h == 1 || h == 2))
        id = 210;
    else if (self->f18 & 0x1000)
        id = 201;
    x = fn_800E82C0(self, self->f3FC);
    fn_8010D050(Controller_GetActor(self), 9, id, x, fn_8009ABC0A(gameThing_AsModelA(*Controller_GetActor(self))), a, 0);
    if (stopped) {
        if (superblock) {
            if (fn_8008627C(a))
                self->v138(fn_800B1724(*a), 0x100, 0, 0);
        } else {
            gameThing_FacePoint(*a, fn_800B1724(*Controller_GetActor(self)));
            fn_800E8508(tc, self->f3FC);
        }
        fn_80086818(a, fn_80433D20(lbl_8066C6C8, 4, 0));
        return;
    }
    fn_80086A2C(Controller_GetActor(self), self->f418);
    fn_80086A2C(a, -self->f418 * fn_800B1884(*a, 0xC2));
    fn_8002FD50(a, Controller_GetActor(self), 1, d, self->f3F8, pos, dir, self->f3F4 | 0x10000000, f, 0.0f, 0,
                fn_800B1750(*Controller_GetActor(self)), g, h);
    if ((self->f3FC != 0x7E) & Controller_IsDown(*tc))
        self->f3FC = 0x7D;
    if (fn_800CD21C(tc) && fn_8009B04C(*a) != 0x72 && fn_8009B04C(*Controller_GetActor(self)) == 0x37 && !a->v1D0(0.15f)) {
        tc->v130(0x7F, fn_800B1724(*Controller_GetActor(self)), 1, self->f404, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0, 0);
        fn_80041588(a, Controller_GetActor(self), 1);
    } else if (self->f3FC) {
        tc->v130(self->f3FC, fn_800B1724(*Controller_GetActor(self)), 1, self->f404, 0, gameThing_GetHandle(*Controller_GetActor(self)), 0,
                0);
        fn_80041588(a, Controller_GetActor(self), 1);
    }
    if (!fn_80085EEC(a) && !fn_80085F1C(a)) {
    } else {
        fn_800D9408(Controller_GetActor(self), a, "Killed", 0, 0xFFA08000);
        if (fn_80085EBC(a)) {
            Fx *fx = Ragdoll_Find(a);
            if (fx) {
                Vector v;
                Vector_Scale(&v, fn_800B1750(*Controller_GetActor(self)), 100.0f);
                fx->v30(&v, 0, 0);
                fn_80040B98(Controller_GetActor(self), &v, 0);
            }
        }
    }
    int m = fn_8009B04C(*Controller_GetActor(self));
    if (m == 0x4A && a && gameThing_IsPlayerChar(a) && Controller_IsDown(*fn_80085928(gameThing_AsPlayerChar(a))))
        self->v30(5);
}

void Controller_LandHit(register ActorController *self, Ent *a, Vector *pos, Vector *dir, int d, unsigned char e, int f, int g, int h, int i)
{
    unsigned char fl = 0;
    self->f18 &= ~0x100000;
    if (!e && fn_80085AF0(Controller_GetActor(self)) && fn_8043B2C8(fn_80085AF0(Controller_GetActor(self)))) {
        float t = (self->f10 & 0x80) ? 0.5f : 0.3f;
        int n = 50;
        if (h == 1)
            Pad_Rumble(fn_80442624(fn_80085AF0(self->actor)), 0.0f, t, n, 2);
        else
            Pad_Rumble(fn_80442624(fn_80085AF0(self->actor)), t, 0.0f, n, 2);
    }
    if (!a) {
        if (!e) {
            if (Controller_GetHeldA(*Actor_GetController(Controller_GetActor(self)))) {
                if (gameThing_HasModel(Controller_GetHeldA(*Actor_GetController(Controller_GetActor(self)))))
                    fn_8010D050(Controller_GetActor(self), 9, fn_8009ABECA(gameThing_AsModel(Controller_GetHeldA(*Actor_GetController(Controller_GetActor(self))))), 500, i, 0, 0);
                else
                    fn_8010D050(Controller_GetActor(self), 9, 200, 500, i, 0, 0);
            } else
                fn_8010D050(Controller_GetActor(self), 9, 200, 500, i, 0, 0);
        }
        fn_800E673C(self, 1, d, a, pos, dir, fl, e);
        return;
    }
    Vector v38;
    Vector v48;
    if (fn_800B24AC(*a)) {
        Vector v58;
        fn_80434BA4(&v58, fn_80318E84(fn_800B24AC(*a)));
        fn_8004BBA8(fn_800B24AC(*a), &v58, pos, 3.0f, 300.0f, 0, &v38, &v48);
    } else {
        memset(&v38, 0, sizeof(Vector));
        memset(&v48, 0, sizeof(Vector));
    }
    if (gameThing_IsPlayerChar(a)) {
        for (int k = 0; k < sizeof(self->volumes) / sizeof(Volume); k++) {
            Volume *s = &self->volumes[k];
            if (fn_804476F0(s) && k != h)
                fn_804477D8(s, gameThing_GetHandle(*a));
        }
        fn_800E6D54(self, (Actor *)gameThing_AsActor(a), pos, fn_800B1750(*self->actor), d, e, f, g, h);
        self->f10 |= 0x8000;
        self->f3F4 &= ~0x8;
        return;
    }
    fn_800E673C(self, 1, d, a, pos, dir, fl, e);
    int id = 200;
    if (Controller_IsHolding(self) && Controller_GetHeld(self) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self))))
        id = fn_8009ABEC(*gameThing_AsPropA(Controller_GetHeld(self)));
    else if ((g == 0x28 || g == 0x2A) && (h == 1 || h == 2))
        id = 210;
    else if (self->f18 & 0x1000)
        id = 201;
    int x = fn_800E82C0(self, self->f3FC);
    fn_8010D050(Controller_GetActor(self), 9, id, x, i, a, 0);
    if (gameThing_IsProp(a)) {
        Actor *node = gameThing_AsPropA(a);
        if (fn_8009B04C(*Controller_GetActor(self)) != 0x2B || (fn_8009B04C(*Controller_GetActor(self)) == 0x2B && fn_800B0FB8(node)))
            fn_800A2F94(node, Controller_GetActor(self), 1, d, self->f3F8, pos, 0, 0.0f, 0);
        int r = 0;
        if (Controller_CanSwat(self, node)) {
            r = fn_800E6094(self, node);
            fn_803A0588(lbl_8064AA80, 0, 0, 0, 0, pos, dir, 0);
        }
        if (!r) {
            Physics_ApplyImpulse(node, &v38, 0, 0, 0);
            fn_80066F74(node, &v48, 0);
        }
        Vector v58;
        Vector_Negate(&v58, dir);
        fn_800A140C(node, Controller_GetActor(self), pos, &v58, self->f3F8);
        if (fn_80086344(Controller_GetActor(self))) {
            if (fn_8009B04C(*Controller_GetActor(self)) == 0x33 || fn_8009B04C(*Controller_GetActor(self)) == 0x36) {
                Channel *anim = (Channel *)(fn_8009AF80(*Controller_GetActor(self)) + 0x2C);
                Clip *clip = fn_804355C0(anim);
                if (clip) {
                    float at = fn_80199F24(clip, 0x53);
                    if (at >= anim->time)
                        fn_8019DB24(anim, at);
                }
            }
        }
    }
}

int fn_800E82C0(register ActorController *self, int unused)
{
    int ms;
    switch (self->f3FC) {
    case 0x65:
    case 0x69:
    case 0x6A:
    case 0x6B:
        ms = 200;
        break;
    case 0x6C:
    case 0x6D:
    case 0x6E:
        ms = 500;
        break;
    case 0x6F:
        ms = 800;
        break;
    case 0x72:
        ms = 700;
        break;
    case 0x73:
        ms = 900;
        break;
    case 0x75:
        ms = 300;
        break;
    case 0x76:
        ms = 400;
        break;
    case 0x77:
    case 0x78:
        ms = 250;
        break;
    case 0x79:
        ms = 500;
        break;
    case 0x7A:
        ms = 800;
        break;
    case 0x7B:
        ms = 500;
        break;
    case 0x7C:
        ms = 800;
        break;
    case 0x7D:
        ms = 500;
        break;
    case 0x7E:
        ms = 800;
        break;
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        ms = 1000;
        break;
    default:
        ms = 500;
        break;
    }
    return ms;
}

void fn_800E8474(register ActorController *self)
{
    for (unsigned short i = 0; i <= 6; i++)
        AttackVolume_Init(&self->volumes[i], self, i + 1);
}

void fn_800E8508(register ActorController *self, int motion)
{
    switch ((Motion)motion) {
    case 0x69:
    case 0x6A:
    case 0x6B:
        motion = 0x78;
        break;
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x74:
        motion = 0x77;
        break;
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x75:
        motion = 0x79;
        break;
    case 0:
        return;
    case 0x6F:
    case 0x70:
    case 0x71:
    default:
        motion = 0x7A;
        break;
    }
    int handle = fn_80097CE8(*Controller_GetActor(self), motion, 0, 30.0f, 0, 7.5f, -1.0f);
    if (handle > 0)
        Controller_StartTimer(self, handle);
}

void fn_800E8628(register ActorController *self, int reaction)
{
    int motion;
    Controller_StartTimer(self, 0);
    Controller_SetBlocking(self, 0);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    self->f18 |= 0x20000;
    switch ((Motion)reaction) {
    case 0x69:
    case 0x6A:
    case 0x6B:
        motion = 0x52;
        break;
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x74:
        motion = 0x51;
        break;
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x75:
        motion = 0x53;
        break;
    default:
        motion = 0x54;
        break;
    }
    self->v130(motion, 0, 0, 1.0f, 0, 0, 0, 0);
}

void Controller_StartVolume(register ActorController *self, int n)
{
    Volume *v = &self->volumes[n];
    if (!(self->f10 & 0x1000) && self->f414 != 0.0f) {
        fn_80084A60(Controller_GetActor(self), self->f414);
        self->f10 |= 0x1000;
    }
    fn_8044775C(v);
}

void fn_800E880C(register ActorController *self, int n)
{
    Volume *v = &self->volumes[n];
    if (fn_804476F0(v))
        AttackVolume_Test(v);
    fn_804477A8(v);
}

int fn_800E8884(register ActorController *self)
{
    int hit = 0;
    Volume *v;
    unsigned int i;
    for (i = 0; i <= 6; i++) {
        v = &self->volumes[i];
        if (!fn_804476F0(v))
            continue;
        if (AttackVolume_Test(v))
            hit = 1;
    }
    return hit;
}

void Controller_StopVolumes(register ActorController *self)
{
    unsigned int i;
    for (i = 0; i <= 6; i++)
        fn_804477A8(&self->volumes[i]);
}

Ent *Controller_FindTarget(register ActorController *self, float minDot, float radius, int useOwner, Vector *dir, int all)
{
    Ent *owner = 0;
    Vector pos;
    Vector fwd;
    Query q;
    Actor *cand;
    if (useOwner)
        owner = Controller_GetTarget(self);
    if (dir)
        Vector_Copy(&fwd, dir);
    else
        Vector_Copy(&fwd, fn_800B1750(*Controller_GetActor(self)));
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    if (!all)
        fn_80434CDC(&q, 2);
    fn_80434CB0(&q);
    fn_80447490(&q);
    fn_80434D18(&q, Controller_GetActor(self));
    fn_804474BC(&q, 1);
    if (fn_8008582C(Controller_GetActor(self)))
        fn_80446A2C(&q, 1);
    Controller_GetActor(self)->v30(&pos, 0);
    fn_8004E4B4(&q, &pos, radius, fn_800B1CC8(*Controller_GetActor(self)));
    Actor *best = 0;
    float bestScore = 99999.9f;
    float score;
    Vector v1;
    Vector v2;
    float dot;
    float dist;
    float dz = 0.0f;
    for (unsigned int i = 0; i < q.count; i++) {
        cand = (Actor *)(ActorSub *)fn_80434C2CT(&q.slot[i]);
        if (!cand || !gameThing_HasModel(cand))
            continue;
        if (fn_800CD9F4(self) == gameThing_GetHandle(*cand))
            continue;
        if (gameThing_IsProp(cand) && fn_800B11F8(*gameThing_AsPropA(cand)))
            continue;
        cand->v30(&v2, 0);
        Vector_Sub(&v1, &v2, &pos);
        dz = v1.z < 0.0f ? -v1.z : v1.z;
        v1.z = 0.0f;
        if (dz > 10.0f)
            continue;
        dist = Vector_NormalizeLen(&v1) * 0.2f;
        dot = Vector_Dot(&fwd, &v1);
        if (dot < minDot)
            continue;
        score = dist * 10.0f;
        score = score - dot * 100.0f;
        if (dz > 2.0f)
            score = score + 30.0f;
        if ((void *)cand == owner) {
            if (gameThing_IsActor(cand) && !fn_80085D3C(gameThing_AsActor(cand)))
                score = score - 10.0f;
            else
                score = score - 20.0f;
        }
        void *node;
        if (gameThing_IsProp(fn_80434C2C(&q.slot[i]))) {
            node = gameThing_AsProp(fn_80434C2C(&q.slot[i]));
            if (fn_8008582C(Controller_GetActor(self)) || !fn_800B1258(node))
                continue;
            if (!fn_800B0FB8(node) && (dot < 0.8f || dist > 1.0f)) {
                score = score + 200.0f;
            } else {
            }
        } else {
            node = (Actor *)(ActorSub *)fn_80434C2CT(&q.slot[i]);
            if (!gameThing_IsActor(node) || fn_80085EEC(node) || fn_80085D9C(node))
                continue;
            if (fn_8008582C(node) && Controller_IsDown(*fn_80085928(node)))
                score = score + 10.0f;
        }
        if (score < bestScore) {
            best = cand;
            bestScore = score;
        }
    }
    Controller_SetTarget(self, best, 0);
    return best;
}

Ent *fn_800E906C(register ActorController *self, int a, int b)
{
    Ent *owner = Controller_GetTarget(self);
    Query q;
    Actor *best;
    float bestScore;
    float score;
    fn_8004E9C8(&q);
    best = 0;
    bestScore = 99999.9f;
    Vector v1;
    Actor *cand;
    float f188c = 0.0f;
    float f1890;
    float f1894;
    float f1898;
    float f189c;
    Vector v2;
    Vector v3;
    unsigned int i;
    void *node;
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434CDC(&q, 2);
    fn_80434CB0(&q);
    fn_80447490(&q);
    fn_80434D18(&q, Controller_GetActor(self));
    fn_804474BC(&q, 1);
    if (fn_8008582C(Controller_GetActor(self)))
        fn_80446A2C(&q, 1);
    if (b) {
        f1898 = 20.0f;
        f189c = fn_800B1884(*Controller_GetActor(self), 0xE7);
    } else {
        f1898 = fn_800B1884(*Controller_GetActor(self), 1);
        f189c = fn_800B1884(*Controller_GetActor(self), 0xDF);
    }
    Controller_GetActor(self)->v30(&v3, 0);
    fn_8004E4B4(&q, &v3, fn_800B1884(*Controller_GetActor(self), 2), fn_800B1CC8(*Controller_GetActor(self)));
    for (i = 0; i < q.count; i++) {
        cand = (Actor *)(ActorSub *)fn_80434C2CT(&q.slot[i]);
        if (!cand || !gameThing_HasModel(cand))
            continue;
        if (fn_800CD9F4(self) == gameThing_GetHandle(*cand))
            continue;
        cand->v30(&v2, 0);
        Vector_Sub(&v1, &v2, &v3);
        f188c = v1.z;
        v1.z = 0.0f;
        if (a && f188c > 1.0f)
            continue;
        else if (!a && f188c < -1.0f)
            continue;
        f1890 = Vector_NormalizeLen(&v1) * 0.2f;
        f1894 = Vector_Dot(fn_800B1750(*Controller_GetActor(self)), &v1);
        if (f1894 < f189c)
            continue;
        score = f1890 * 10.0f;
        score = score - f1894 * 100.0f;
        if (gameThing_IsProp(cand)) {
            node = gameThing_AsProp(cand);
            if (fn_8008582C(Controller_GetActor(self)))
                continue;
            if (!fn_800B0FB8(node))
                score = score + 200.0f;
        } else {
            node = gameThing_AsActor(cand);
            if (!gameThing_IsActor(node) || fn_80085EEC(node) || fn_80085D9C(node))
                continue;
            if (fn_8008582C(node) && Controller_IsDown(*fn_80085928(node)))
                score = score + 10.0f;
            if ((void *)cand == owner)
                score = score - 20.0f;
        }
        if (score < bestScore) {
            best = cand;
            bestScore = score;
        }
    }
    Controller_SetTarget(self, best, 0);
    return best;
}

Actor *fn_800E9630(register ActorController *self, float range, Vector *dir, Ent *ignore, Ent *from)
{
    Ent *owner = 0;
    Vector fwd;
    if (dir)
        Vector_Copy(&fwd, dir);
    else
        Vector_Copy(&fwd, fn_800B1750(*Controller_GetActor(self)));
    Vector pos;
    if (from) {
        if (fn_800B24AC(*from))
            fn_80434BA4(&pos, fn_80318E84(fn_800B24AC(*from)));
        else
            Vector_Copy(&pos, fn_800B1724(*from));
    } else {
        Vector_Copy(&pos, fn_800B1724(*Controller_GetActor(self)));
    }
    Query q;
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434CDC(&q, 2);
    fn_80434CB0(&q);
    fn_80447490(&q);
    fn_80434D18(&q, Controller_GetActor(self));
    fn_804474BC(&q, 1);
    if (fn_8008582C(Controller_GetActor(self)))
        fn_80446A2C(&q, 1);
    fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), range, fn_800B1CC8(*Controller_GetActor(self)));
    Ent *cand;
    Ent *best = 0;
    float bestScore = 99999.9f;
    float score;
    Vector delta;
    for (unsigned int i = 0; i < q.count; i++) {
        cand = fn_80434C2C(&q.slot[i]);
        if (!cand)
            continue;
        if (cand == ignore)
            continue;
        void *node;
        if (gameThing_IsProp(cand)) {
            node = gameThing_AsProp(cand);
            if (fn_800B0FB8(node))
                score = 0.1f;
            else
                score = 100.0f;
        } else if (gameThing_IsActor(cand)) {
            node = gameThing_AsActor(cand);
            if (fn_80085EEC(node) || fn_80085D9C(node))
                continue;
            score = 0.1f;
        }
        Vector_Sub(&delta, fn_800B1724(*cand), &pos);
        score = score + Vector_NormalizeLen(&delta) * 0.1f;
        float dot = Vector_Dot(&delta, &fwd);
        if (dot < fn_800B1884(*Controller_GetActor(self), 0x14))
            continue;
        score = score - dot * 50.0f;
        score += (delta.z < 0.0f ? -delta.z : delta.z) * 5.0f;
        if (score < bestScore) {
            best = cand;
            bestScore = score;
        }
    }
    Controller_SetTarget(self, best, 0);
    return (Actor *)best;
}

Ent *Controller_FindRangedTarget(register ActorController *self, float range, float height, float minDot, int behind, Vector *dir)
{
    Ent *owner = 0;
    Actor *cand;
    Ent *best = 0;
    float bestScore = 99999.9f;
    float score;
    float dot;
    Vector delta;
    Query q;
    fn_8004E9C8(&q);
    Vector fwd;
    if (dir)
        Vector_Copy(&fwd, dir);
    else
        Vector_Copy(&fwd, fn_800B1750(*Controller_GetActor(self)));
    Vector pos;
    Controller_GetActor(self)->v30(&pos, 0);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434CB0(&q);
    fn_80447490(&q);
    fn_80434D18(&q, Controller_GetActor(self));
    if (fn_8008582C(Controller_GetActor(self)))
        fn_80446A2C(&q, 1);
    fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), range, fn_800B1CC8(*Controller_GetActor(self)));
    for (unsigned int i = 0; i < q.count; i++) {
        cand = (Actor *)(ActorSub *)fn_80434C2CT(&q.slot[i]);
        if (!cand)
            continue;
        if (fn_80085D9C(cand))
            continue;
        Vector candPos;
        cand->v30(&candPos, 0);
        score = 0.0f;
        if (Controller_IsDown(*fn_80085928(cand)))
            score = score + 20.0f;
        Vector_Sub(&delta, fn_800B1724(*cand), fn_800B1724(*Controller_GetActor(self)));
        score += (delta.z < 0.0f ? -delta.z : delta.z) * 5.0f;
        delta.z = 0.0f;
        score = score + Vector_NormalizeLen(&delta) * 0.2f;
        dot = Vector_Dot(&delta, &fwd);
        if (behind)
            dot = -dot;
        if (dot < minDot)
            continue;
        score = score - dot * 50.0f;
        if (score < bestScore) {
            if (fn_8004AC84(&pos, &candPos, 0, gameThing_GetHandle(*Controller_GetActor(self)), 8))
                continue;
            best = cand;
            bestScore = score;
        }
    }
    fn_80434C88(&q);
    fn_80434CDC(&q, 2);
    fn_80434CDC(&q, 8);
    fn_804474BC(&q, 1);
    fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), range * 0.7f, fn_800B1CC8(*Controller_GetActor(self)));
    for (unsigned int i = 0; i < q.count; i++) {
        Actor *prop = (Actor *)(ActorSub *)fn_80434C2CT(&q.slot[i]);
        Vector candPos;
        if (!prop || !gameThing_IsProp(prop) || !fn_800B1258(prop))
            continue;
        prop->v30(&candPos, 0);
        if (fn_800B0FB8(prop))
            score = 0.0f;
        else
            score = 1000.0f;
        Vector_Sub(&delta, &candPos, fn_800B1724(*Controller_GetActor(self)));
        score += (delta.z < 0.0f ? -delta.z : delta.z) * 5.0f;
        delta.z = 0.0f;
        score = score + Vector_NormalizeLen(&delta) * 0.2f;
        dot = Vector_Dot(&delta, &fwd);
        if (behind)
            dot = -dot;
        if (dot < minDot)
            continue;
        score = score - dot * 50.0f;
        if (score < bestScore) {
            if (fn_8004AC84(&pos, &candPos, 0, gameThing_GetHandle(*Controller_GetActor(self)), 8))
                continue;
            best = prop;
            bestScore = score;
        }
    }
    if (!best)
        Controller_SetTarget(self, 0, 1);
    return best;
}

int fn_800EA2F8(register ActorController *self, int prev)
{
    Physics_SetKeyframed(*Controller_GetActor(self), 0);
    self->b5 = 2;
    self->f10 &= 0x70;
    self->fCC = Clock_GetGameMs(lbl_80593BE8);
    self->f4E8 = 0;
    Controller_DenyCancel(*self);
    self->f18 &= ~0x400000;
    if (Controller_IsAI(self)) {
    } else {
        switch ((unsigned int)Controller_GetState(*self)) {
        case 2:
        case 3:
        case 4:
        case 0xB:
        case 0xC:
        case 0x15:
        case 0x1C:
            break;
        default:
            self->f10 |= 0x8;
            break;
        }
    }
    return 1;
}

int fn_800EA408(register ActorController *self, Channel *ch, int type, unsigned int value, int extra)
{
    Vector v18;
    switch (type) {
    case 0x10:
        fn_8019DB24(ch, fn_80199F24(ch->clip, 0x11));
        return 1;
    case 0x60:
        self->f18 |= 0x400000;
        break;
    case 0x12:
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x7D:
        case 0x7E:
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
            self->v30(0xF);
            Controller_StartTimer(self, 0);
            return 1;
        case 0x66:
            Controller_AllowCancel(self);
            Controller_StartTimer(self, 0);
            break;
        default:
            Controller_AllowCancel(self);
            break;
        }
        break;
    case 0x28:
        self->f10 |= 0x4;
        Physics_SetGravity(*Controller_GetActor(self), 0, 0);
        break;
    case 0x5A:
        self->f10 &= ~0x4;
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        break;
    case 0x55: {
        Actor *target;
        Clip *clip = fn_804355C0(ch);
        if (clip) {
            unsigned int i;
            unsigned int n;
            for (i = 0; clip->tracks[i].channel != 1 && i < clip->nTracks; i++)
                ;
            if (i >= clip->nTracks || (n = clip->tracks[i].count) <= 1) {
                Vector vel;
                vel.x = vel.y = vel.z = 0.0f;
                fn_80065CB0A(*Controller_GetActor(self), &vel);
            } else {
                unsigned int k;
                for (k = ch->keys[i]; k < clip->tracks[i].count && fn_804473BC(&clip->tracks[i].keys[k + 1]) < ch->time; k++)
                    ;
                Vector vel;
                Vector to = clip->tracks[i].keys[k].value();
                Vector from = clip->tracks[i].keys[k - 1].value();
                Vector_Sub(&vel, &to, &from);
                float dt = fn_804473BC(&clip->tracks[i].keys[k]) - fn_804473BC(&clip->tracks[i].keys[k - 1]);
                fn_80435530(&vel, fn_80447434(ch) / dt);
                Vector rot;
                fn_8019C4D0(fn_8009AF80(*Controller_GetActor(self)), &rot);
                if (rot.x != 0.0f || rot.y != 0.0f || rot.z != 0.0f) {
                    Matrix m;
                    fn_80433FFC(&rot);
                    fn_804342EC(&m, &rot);
                    fn_80435754(&vel, &m);
                }
                fn_80435754(&vel, fn_800B1668(*Controller_GetActor(self)));
                fn_80065CB0A(*Controller_GetActor(self), &vel);
            }
        } else {
            Vector vel;
            vel.x = vel.y = vel.z = 0.0f;
            fn_80065CB0A(*Controller_GetActor(self), &vel);
        }
        target = (Actor *)Controller_GetTargetA(self);
        if (target && gameThing_IsActor(target) && Actor_GetController(target) && fn_800CD064A(*Actor_GetController(target))) {
            Controller_SetUninterruptible(*Actor_GetController(target), 0);
            Controller_SetInvulnerable(*Actor_GetController(target), 0);
        }
        fn_800CC3A4(self);
        self->v30(0xD);
        switch (value) {
        case 0:
            fn_80097CE8(*Controller_GetActor(self), 0x86, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 1:
            fn_80097CE8(*Controller_GetActor(self), 0x88, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 2:
            fn_80097CE8(*Controller_GetActor(self), 0x90, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 3:
            fn_80097CE8(*Controller_GetActor(self), 0x92, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 4:
            fn_80097CE8(*Controller_GetActor(self), 0x8A, 0, 30.0f, 0, 7.5f, -1.0f);
            Physics_GetVelocity(*Controller_GetActor(self), &v18);
            break;
        case 5:
            fn_80097CE8(*Controller_GetActor(self), 0x8C, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        case 6:
            fn_80097CE8(*Controller_GetActor(self), 0x8E, 0, 30.0f, 0, 7.5f, -1.0f);
            break;
        }
        break;
    }
    case 0x16:
        if (!Controller_GetActor(self)->v1D0(0.15f)) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            Controller_StartTimer(self, 0);
            self->v30(6);
        }
        break;
    }
    return 0;
}

int Controller_StartReaction(register ActorController *self, int motion, Vector *from, int turn, float speed, void *set, int id, int force, int d)
{
    Vector dir;
    int handle;
    if (fn_80085EEC(Controller_GetActor(self)) || fn_80085F1C(Controller_GetActor(self)) || Controller_GetState(*self) == 1)
        return 0;
    void *other = gameThing_FromHandle(id);
    if (Controller_IsUninterruptible(self) || fn_80085F4C(Controller_GetActor(self)))
        return 0;
    if (fn_800419E8(1) == 3)
        return 0;
    if (Controller_IsHolding(self)) {
        Ent *held = Controller_GetHeld(self);
        if (held && gameThing_IsActorK(held) && Controller_DropHeld(self, gameThing_AsActorK(held), 1, 0)) {
            void *by = other;
            if (by && gameThing_IsActor(by) && fn_80085928(by))
                Controller_SetTimedValue(fn_80085928(by), gameThing_GetHandle(*held), 1000);
        }
    }
    fn_800C86B8(self, motion);
    if (from) {
        Vector_Sub(&dir, from, fn_800B1724(*Controller_GetActor(self)));
        dir.z = 0.0f;
        if (Vector_NormalizeLen(&dir) > 0.0f && turn && motion != 0x7D && motion != 0x7E)
            gameThing_FaceDir(*Controller_GetActor(self), &dir);
    }
    if (!Controller_GetActor(self)->v1D0(0.15f)) {
        switch ((Motion)motion) {
        case 0x6F:
        case 0x70:
        case 0x71:
            motion = 0x7C;
            break;
        case 0x65:
        case 0x69:
        case 0x6A:
        case 0x6B:
        case 0x6C:
        case 0x6D:
        case 0x6E:
            motion = 0x7B;
            break;
        default:
            break;
        }
    }
    if (Controller_IsDown(*self) && !force) {
        switch (motion) {
        case 0x7D:
        case 0x7E:
        case 0x7F:
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
            break;
            break;
        case 0x6F:
        case 0x70:
        case 0x71:
            motion = 0x7E;
            break;
        default:
            motion = 0x7D;
            break;
        }
    }
    fn_8019C514(fn_8009AF80(*Controller_GetActor(self)), 0, 0);
    if (set)
        handle = fn_80097CE8(*Controller_GetActor(self), motion, 0, speed * 30.0f, set, 7.5f, -1.0f);
    else
        handle = fn_80097CE8(*Controller_GetActor(self), motion, 0, speed * 30.0f, 0, 7.5f, -1.0f);
    if (handle < 0)
        return 0;
    switch (motion) {
    case 0x7F:
    case 0x80:
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        self->v30(0xD);
        break;
    case 0x75:
    case 0x76:
        fn_80097CE8(*Controller_GetActor(self), 0xD, 1, 30.0f, 0, 7.5f, -1.0f);
        self->v30(0xC);
        break;
    default:
        self->v30(0xC);
        break;
    }
    self->f18 &= ~0xC;
    fn_800D99AC(Controller_GetActor(self), motion);
    Controller_StartTimer(self, handle);
    self->fD0 = id;
    if (other) {
        self->f10 &= ~0x70;
        if (gameThing_IsActor(other))
            self->f10 |= 0x10;
        else
            self->f10 |= 0x20;
    }
    return 1;
}

void fn_800EB3DC(register ActorController *self)
{
    int motion = fn_8009B04C(*Controller_GetActor(self));
    Vector v20 = Vector(0.0f, 0.0f, 1.0f, 1.0f);
    if (self->f10 & 2) {
        fn_800BE228(self);
        Physics_ZeroVelocity(*Controller_GetActor(self));
    } else {
        fn_800BDFFC(self);
    }
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    int canBlock = 0;
    int canCounter = 0;
    switch (motion) {
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        if (!(self->f10 & 8))
            canCounter = 1;
        break;
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6B:
    case 0x6C:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x73:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
        canBlock = 1;
        break;
    }
    if (Controller_CanCancel(self) && !fn_80085EEC(Controller_GetActor(self))) {
        if (fn_8008618C(Controller_GetActor(self))
            && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE)) {
        } else if (motion == 0x72 || motion == 0x7B || motion == 0x7C) {
            if (fn_8008606C(Controller_GetActor(self)) && fn_800CC148(self, 9) && fn_800CC148(self, 7)
                && Clock_GetGameMs(lbl_80593BE8) - self->fC > 500
                && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1E))
                && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x24))) {
                self->v30(0x1E);
                return;
            }
            if (fn_800CBF20(self) && fn_800CC148(self, 9) && fn_800CC148(self, 7) && fn_800D2CF8(self)) {
                int handle = fn_80097CE8(*Controller_GetActor(self), 0x98, 0, 30.0f, 0, 7.5f, -1.0f);
                self->f10 |= 1;
                Controller_DenyCancel(*self);
                fn_8003ECF0(1);
                if (handle > 0)
                    Controller_StartTimer(self, handle);
                return;
            }
        } else if (motion == 0x98) {
            if (fn_800CB7A0(self)) {
                Controller_DenyCancel(*self);
                return;
            }
        } else if (motion > 0x64 && motion <= 0x71) {
            if (fn_800CC148(self, 0) && Controller_GetActor(self)->v1D0(0.15f) && !(self->f18 & 0x20000)) {
                self->fC4 = Clock_GetGameMs(lbl_80593BE8);
                self->v30(0x15);
                return;
            }
        } else {
            if (fn_800CC148(self, 0) && Controller_GetActor(self)->v1D0(0.15f) && !(self->f18 & 0x20000)) {
                self->v30(0x15);
                return;
            }
            Vector dir;
            if (fn_800CC1D4(self, 0, &dir) > 0.1f && !(self->f18 & 0x20000)) {
                Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                Physics_ZeroVelocity(*Controller_GetActor(self));
                fn_8009AEC8(*Controller_GetActor(self), 0);
                self->v30(2);
                return;
            }
            if (fn_800CC0BC(self, 2) && Controller_StartAttack(self, 0, 0))
                return;
        }
    }
    if (self->f18 & 0x20000 && fn_800CC0BC(self, 0))
        self->f18 &= ~0x20000;
    if (canBlock) {
        if (!(self->f18 & 0x20000) && fn_800CC148(self, 0))
            Controller_SetBlocking(self, 1);
        else
            Controller_SetBlocking(self, 0);
    }
    if (canCounter && fn_8008618C(Controller_GetActor(self))
        && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
        canCounter = 0;
    if (canCounter) {
        if (self->f18 & 0x400000 || Clock_GetGameMs(lbl_80593BE8) - self->fCC > fn_800B18EC(*Controller_GetActor(self), 0x4F)) {
            Actor *by = (Actor *)gameThing_FromHandleA(self->fD0);
            if (by && gameThing_IsActor(by) && Actor_GetController(by) && Actor_GetController(by)->f418 != 0.0f) {
                float rage = Actor_GetController(by)->f418;
                fn_80086A2C(by, rage);
                fn_80086A2C(Controller_GetActor(self), -rage * fn_800B1884(*Controller_GetActor(self), 0xC2));
                Actor_GetController(by)->f418 = 0.0f;
            }
        } else if (fn_800CC0BC(self, 0x12)) {
            fn_800ECA34(self);
            return;
        }
    }
    if (Controller_IsTimerActive(self)) {
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x7B:
        case 0x7C:
        case 0x98:
        case 0xAF:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB6:
        case 0xB7:
        case 0xB8:
        case 0xB9:
            self->f18 |= 0x80000000;
            if (!Controller_HasSkippedToImpact(self) && fn_800C4D70(self, 1, 0.0f, 0)) {
                if (!(self->f10 & 1)) {
                    if (fn_80086614(Controller_GetActor(self)) < 10.0f) {
                        self->v30(0xF);
                        fn_80097CE8(*Controller_GetActor(self), 0xD, 0, 30.0f, 0, 7.5f, -1.0f);
                    }
                    fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, 10.0f, 0, 0, 0x20, 1, 0.0f, 0,
                                fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
                    self->f10 |= 1;
                    if (fn_80085EEC(Controller_GetActor(self)))
                        return;
                }
                if (!Controller_SkipToImpact(self) && fn_8009B04C(*Controller_GetActor(self)) != 0x98) {
                    Physics_ZeroVelocity(*Controller_GetActor(self));
                    fn_8009AEC8(*Controller_GetActor(self), 0);
                    self->v30(0xF);
                    fn_80097CE8(*Controller_GetActor(self), 0xD, 0, 30.0f, 0, 7.5f, -1.0f);
                }
            }
            break;
        case 0x72:
            self->f18 |= 0x80000000;
        case 0x75:
        case 0x76:
            if (Clock_GetGameMs(lbl_80593BE8) - self->fCC > 500 && fn_800C4D70(self, 1, 0.0f, 0)) {
                if (!(self->f10 & 1)) {
                    fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, 10.0f, 0, 0, 0, 1, 0.0f, 0,
                                fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
                    self->f10 |= 1;
                }
                Physics_ZeroVelocity(*Controller_GetActor(self));
                fn_8009AEC8(*Controller_GetActor(self), 0);
                if (!fn_80085EEC(Controller_GetActor(self)))
                    self->v30(0xF);
                fn_80097CE8(*Controller_GetActor(self), 0xD, 0, 30.0f, 0, 7.5f, -1.0f);
                if (fn_80086614(Controller_GetActor(self)) < 1.0f)
                    fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
            }
            break;
        case 0xA6:
        case 0xA7:
        case 0xA8:
        case 0xA9:
        case 0xAA:
        case 0xAB:
            self->f18 |= 0x80000000;
            break;
        default:
            if (!(self->f10 & 4) && !Controller_GetActor(self)->v1D8(0.7f, &v20, 0.4f)) {
                self->v30(6);
                return;
            }
        }
        return;
    }
    switch (motion) {
    case 0xBD:
    case 0xBE:
    case 0xBF:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        fn_80030930(Controller_GetActor(self), Controller_GetTarget(self), 1, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        break;
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xA9:
    case 0xAA:
    case 0xAB:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(0xF);
        if (fn_80086614(Controller_GetActor(self)) < 1.0f)
            fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        break;
    case 0x75:
    case 0x76:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(0xF);
        break;
    case 0x72:
    case 0x7B:
    case 0x7C:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        if (Controller_GetActor(self)->v1D0(0.15f))
            self->v30(0xF);
        else
            self->v30(6);
        break;
    case 0xAF:
    case 0xB0:
    case 0xB1:
    case 0xB6:
    case 0xB7:
    case 0xB8:
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        if (Controller_GetActor(self)->v1D0(0.15f))
            self->v30(0xF);
        else
            self->v30(6);
        if (fn_80086614(Controller_GetActor(self)) < 1.0f)
            fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        break;
    case 0x7D:
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        self->v30(0xF);
        fn_8009AEC8(*Controller_GetActor(self), 0);
        break;
    case 0x7E:
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        self->v30(0xF);
        Controller_StartTimer2(self, 1000);
        fn_8009AEC8(*Controller_GetActor(self), 0);
        break;
    case 0x98:
        self->v30(0x17);
        break;
    default:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        self->v30(2);
        break;
    }
}

void fn_800ECA34(register ActorController *self)
{
    ActorSub &held = gameThing_FromHandleR(self->fD0);
    Vector v10;
    int f20 = 0;
    fn_803A0760(lbl_8064AA80, Controller_GetActor(self));
    if (&held && gameThing_IsActor(&held) && fn_80085928(&held)) {
        if (Actor_GetController(&held)->f10 & 0x2000)
            f20 = 1;
        Controller_SetUninterruptible(*Actor_GetController(&held), 0);
        Controller_SetInvulnerable(*Actor_GetController(&held), 0);
        if (f20)
            Actor_GetController(&held)->v130(0x5F, 0, 0, 1.0f, 0, 0, 0, 1);
        else
            Actor_GetController(&held)->v130(0x5E, 0, 0, 1.0f, 0, 0, 0, 1);
        fn_800CC540(*Actor_GetController(&held));
    }
    fn_80086818(Controller_GetActor(self), fn_80433D20(lbl_8066C6C8, 6, 0));
    fn_800CC3A4(self);
    fn_800CC540(*self);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    if (f20)
        Controller_StartAttack(self, 0x50, 0);
    else
        Controller_StartAttack(self, 0x4F, 0);
    Vector_AddScaled(&v10, fn_800B1724(*Controller_GetActor(self)), fn_800B1750(*Controller_GetActor(self)), -1.0f);
    Controller_StartTimedMove(*self, &v10, 0.2f);
    Controller_SetTarget(self, &held, 1);
    fn_800CBE1C(self, &held);
}

int fn_800ECD1C(register ActorController *self, int next)
{
    Controller_SetBlocking(self, 0);
    Controller_SetUninterruptible(*self, 0);
    Controller_SetDown(self, 0);
    self->f18 &= ~0x80080000;
    if (fn_80086614(Controller_GetActor(self)) < 1.0f && next != 0x23) {
        fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        return 1;
    }
    self->fCC = 0;
    return 1;
}

int fn_800ECE1C(register ActorController *self, Ent *other, Contact *c, int a, int b)
{
    if ((c->f18 < 0.0f ? -c->f18 : c->f18) < 1.0f)
        return 0;
    float dmg = 0.0f;
    switch (fn_8009B04C(*Controller_GetActor(self))) {
    case 0x98:
        Controller_DenyCancel(*self);
        self->v30(2);
        return 0;
        break;
    case 0xA6:
    case 0xA7:
    case 0xA8:
    case 0xAF:
    case 0xB0:
    case 0xB1:
        dmg = 10.0f;
        break;
    case 0xA9:
    case 0xAA:
    case 0xAB:
    case 0xB6:
    case 0xB7:
    case 0xB8:
        dmg = 20.0f;
        break;
    case 0xB2:
        if (fn_8008582C(Controller_GetActor(self)) && fn_800861EC(Controller_GetActor(self))) {
            fn_8002FD50(Controller_GetActor(self), 0, 7, 0, 999.0f, 0, 0, 0, 1, 0.0f, 0, 0, 0xFF, 0xFF);
            return 1;
        }
        break;
    default:
        dmg = 0.0f;
    }
    if (dmg == 0.0f)
        return 0;
    if (!(self->f10 & 1)) {
        fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, dmg, 0, 0, 0x20, 1, 0.0f, 0,
                    fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
        self->f10 |= 1;
    }
    if (other && gameThing_IsProp(other) && !self->f4E8 && fn_800A4054(gameThing_AsProp(other)) > 0.0f) {
        Vector pos;
        Vector dir;
        fn_80434BA4(&pos, fn_80436684(c->p10));
        Contact_GetNormal(&dir, c, a, 0);
        fn_800A2F94(gameThing_AsProp(other), Controller_GetActor(self), 7, 0, 30.0f, &pos, &dir, 0.0f, 0);
        self->f4E8 = 1;
    }
    if (other && gameThing_IsActor(other) && gameThing_AsActor(other) && Actor_GetController(gameThing_AsActor(other))
        && Actor_GetController(gameThing_AsActor(other))->f4E4 != gameThing_GetHandle(*Controller_GetActor(self))) {
        Vector pos;
        Vector dir;
        fn_80434BA4(&pos, fn_80436684(c->p10));
        Contact_GetNormal(&dir, c, a, 0);
        fn_8002FD50(gameThing_AsActor(other), Controller_GetActor(self), 7, 0, 30.0f, &pos, &dir, 0, 1, 0.0f, 0, 0, 0xFF, 0xFF);
        if (Actor_GetController(gameThing_AsActor(other))->vF0())
            Actor_GetController(gameThing_AsActor(other))->v130(0x6C, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0);
    }
    return 0;
}

int fn_800ED448(register ActorController *self, int prev)
{
    self->f18 &= ~0x4000;
    self->f18 &= ~0x2000000;
    self->f18 &= ~0x4000000;
    self->b5 = 2;
    fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
    self->f10 &= 0x70;
    self->f3F8 = fn_800B1884(*Controller_GetActor(self), 0x19);
    self->f4E8 = 0;
    if (Controller_GetActor(self)->v1D0(0.15f) && Controller_GetState(*self) != 0xD) {
        Query q;
        fn_8004E9C8(&q);
        fn_80434C88(&q);
        fn_80434CDC(&q, 0);
        fn_80434CDC(&q, 7);
        fn_80434CDC(&q, 2);
        fn_80434CB0(&q);
        fn_80447490(&q);
        fn_804474BC(&q, 1);
        fn_80434D18(&q, Controller_GetActor(self));
        fn_8004E4B4(&q, fn_800B1724(*Controller_GetActor(self)), fn_80433D20(lbl_8066C6C8, 0x34, 0), fn_800B1CC8(*Controller_GetActor(self)));
        unsigned int i;
        for (i = 0; i < q.count; i++) {
            Vector v;
            void *cand = fn_80434C2CV(fn_8004E334(&q));
            if (!cand)
                continue;
            if (gameThing_IsProp(cand) && !fn_800B1258A(*gameThing_AsPropA(cand)))
                continue;
            Vector_Sub(&v, fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*(Ent *)cand));
            Vector_Normalize(&v);
            if (Vector_Dot(&v, fn_800B1750(*Controller_GetActor(self))) < fn_80433D20(lbl_8066C6C8, 0x3C, 0))
                continue;
            fn_80433FFC(&v);
            fn_8005AB90A(*Controller_GetActor(self), &v);
            break;
        }
        goto done;
    done:;
    }
    Physics_SetGravity(*Controller_GetActor(self), 0, 0);
    fn_8007DE08(Controller_GetActor(self));
    return 1;
}

void fn_800ED808(register ActorController *self)
{
    int motion = fn_8009B04C(*Controller_GetActor(self));
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    if (Controller_IsTimerActive(self)) {
        Vector vel;
        fn_800BDFFC(self);
        Physics_GetVelocity(*Controller_GetActor(self), &vel);
        if (Controller_CanCancel(self))
            fn_800CB7A0(self);
        switch (motion) {
        case 0x96:
        case 0x9C:
        case 0x9D:
        case 0x9E:
            self->f18 |= 0x80000000;
            if (fn_800C4D70(self, 1, 0.0f, 0)) {
                Physics_ZeroVelocity(*Controller_GetActor(self));
                Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                self->v30(0xF);
                fn_80097CE8(*Controller_GetActor(self), 0xD, 0, 30.0f, 0, 7.5f, -1.0f);
                if (fn_80086614(Controller_GetActor(self)) < 1.0f)
                    fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
            }
            break;
        case 0x94:
        case 0x99:
        case 0x9A:
        case 0x9B:
            if (!fn_800C388C(self, 0, 0, 0.7f, 0))
                self->v30(6);
            break;
        case 0x95:
            if (!fn_800C388C(self, 0, 0, 0.7f, 0))
                self->v30(5);
            break;
        default:
            self->f18 |= 0x80000000;
        }
        return;
    }
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    switch (motion) {
    case 0x86:
    case 0x88:
    case 0x8A:
    case 0x8C:
    case 0x8E:
    case 0x90:
    case 0x92:
        if (vel.z < 0.1f)
            fn_80097CE8(*Controller_GetActor(self), motion + 1, 0, 30.0f, 0, 2.0f, -1.0f);
        if (fn_80440EDC(&vel) < 1.0f) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(6);
        }
        break;
    case 0x87:
    case 0x89:
    case 0x8B:
    case 0x8D:
    case 0x8F:
    case 0x91:
    case 0x93:
        if (fn_80440EDC(&vel) < 1.0f) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            self->v30(6);
        }
        if (Controller_GetActor(self)->v1D0(0.15f)) {
            if (!fn_8008529C(Controller_GetActor(self)))
                fn_800EE970(self);
            return;
        }
        break;
    case 0:
        self->v30(6);
        break;
    }
    vel.z -= Clock_GetGameDelta(lbl_80593BE8) * 20.0f * fn_800B1884(*Controller_GetActor(self), 0x80);
    fn_80065CB0A(*Controller_GetActor(self), &vel);
    if (!fn_80085EEC(Controller_GetActor(self)) && fn_8008606C(Controller_GetActor(self)) && fn_800CC148(self, 9) && fn_800CC148(self, 7)
        && Clock_GetGameMs(lbl_80593BE8) - self->fC > 500
        && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x24))) {
        self->v30(0x1E);
        return;
    }
    if (!fn_80085EEC(Controller_GetActor(self)) && fn_800CBF20(self) && fn_800CC148(self, 9) && fn_800CC148(self, 7)
        && Clock_GetGameMs(lbl_80593BE8) - self->fC > 500 && fn_800D2CF8(self)) {
        int handle = 0;
        switch (motion) {
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8A:
        case 0x8B:
        case 0x8C:
        case 0x8D:
        case 0x8E:
        case 0x8F:
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
            handle = fn_80097CE8(*Controller_GetActor(self), 0x98, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_8003ECF0(1);
            break;
        default:
            break;
        }
        if (handle > 0)
            Controller_StartTimer(self, handle);
        return;
    }
}

int fn_800EE060(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x14: {
        Vector vel;
        fn_80199FC8(fn_804355C0(ch), fn_80447434(ch), &vel);
        fn_80435754(&vel, fn_800B1668(*Controller_GetActor(self)));
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x7F:
            fn_80097CE8(*Controller_GetActor(self), 0x86, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x80:
            fn_80097CE8(*Controller_GetActor(self), 0x88, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x81:
            fn_80097CE8(*Controller_GetActor(self), 0x8A, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x82:
            fn_80097CE8(*Controller_GetActor(self), 0x8C, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x83:
            fn_80097CE8(*Controller_GetActor(self), 0x8E, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x84:
            fn_80097CE8(*Controller_GetActor(self), 0x90, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x85:
            fn_80097CE8(*Controller_GetActor(self), 0x92, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_80065CB0A(*Controller_GetActor(self), &vel);
            fn_800CC3A4(self);
            break;
        case 0x94:
        case 0x99:
        case 0x9A:
        case 0x9B:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            self->v30(0xF);
            break;
        case 0x95:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            if (fn_80085EEC(Controller_GetActor(self)))
                self->v30(1);
            else
                self->v30(2);
            break;
        case 0x97:
            if (fn_80085EEC(Controller_GetActor(self)))
                self->v30(1);
            else if (fn_800D01A4(self))
                self->v30(8);
            else
                self->v30(5);
            break;
        case 0x98:
            if (fn_80085EEC(Controller_GetActor(self))) {
                self->v30(1);
                break;
            }
            fn_8009AEC8(*Controller_GetActor(self), 0);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            if (fn_800861EC(Controller_GetActor(self)))
                self->v30(0x25);
            else
                self->v30(0x17);
            break;
        case 0x96:
        case 0x9C:
        case 0x9D:
        case 0x9E:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            self->v30(6);
            break;
        }
        return 1;
    }
    case 0x12:
        switch (fn_8009B04C(*Controller_GetActor(self))) {
        case 0x94:
        case 0x99:
        case 0x9A:
        case 0x9B:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            Physics_ZeroVelocity(*Controller_GetActor(self));
            self->v30(0xF);
            break;
        case 0x95:
        case 0x97:
        case 0x98:
            Controller_AllowCancel(self);
            break;
        }
        return 1;
    }
    return 0;
}
void fn_800EE970(register ActorController *self)
{
    int motion = fn_8009B04C(*Controller_GetActor(self));
    int handle = -1;
    float dmg = 0.0f;
    Vector unused;
    self->f18 &= ~0x4000000;
    if (!fn_80085EEC(Controller_GetActor(self)) && fn_800CC148(self, 8) && fn_800CC148(self, 7)
        && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x22))) {
        fn_800BEAC0(self, 0);
        fn_800C05BC(self);
        if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
            goto ground;
        switch (motion) {
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8A:
        case 0x8B:
        case 0x8C:
        case 0x8D:
        case 0x8E:
        case 0x8F:
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
            handle = fn_80097CE8(*Controller_GetActor(self), 0x95, 0, 30.0f, 0, 7.5f, -1.0f);
            fn_8003ECF0(1);
            break;
        default:
            break;
        }
        if (handle < 0)
            goto ground;
    } else {
    ground:
        switch (motion) {
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            handle = fn_80097CE8(*Controller_GetActor(self), 0x94, 0, 30.0f, 0, 7.5f, -1.0f);
            Controller_SetDown(self, 1);
            dmg = 10.0f;
            break;
        case 0x8E:
        case 0x8F:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            handle = fn_80097CE8(*Controller_GetActor(self), 0x9B, 0, 30.0f, 0, 7.5f, -1.0f);
            Controller_SetDown(self, 1);
            dmg = 10.0f;
            break;
        case 0x8C:
        case 0x8D:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            handle = fn_80097CE8(*Controller_GetActor(self), 0x9A, 0, 30.0f, 0, 7.5f, -1.0f);
            Controller_SetDown(self, 1);
            dmg = 10.0f;
            break;
        case 0x8A:
        case 0x8B:
            Physics_SetGravity(*Controller_GetActor(self), 1, 0);
            handle = fn_80097CE8(*Controller_GetActor(self), 0x99, 0, 30.0f, 0, 7.5f, -1.0f);
            Controller_SetDown(self, 1);
            dmg = 10.0f;
            break;
        default:
            break;
        }
        if (dmg != 0.0f && !(self->f10 & 1)) {
            fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, dmg, 0, 0, 0x20, 1, 0.0f, 0,
                        fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
            self->f10 |= 1;
        }
    }
}

int fn_800EEE48(register ActorController *self, Ent *other, Contact *c, int a, int b)
{
    int motion = fn_8009B04C(*Controller_GetActor(self));
    int handle = -1;
    float dmg = 0.0f;
    Vector normal;
    if (!other || fn_800B2054(other)) {
        if (fn_8008582C(Controller_GetActor(self)) && fn_800861EC(Controller_GetActor(self))) {
            fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
            return 1;
        }
        self->f18 |= 0x2000000;
        switch (motion) {
        case 0x7F:
        case 0x80:
        case 0x81:
        case 0x82:
        case 0x83:
        case 0x84:
        case 0x85:
        case 0x86:
        case 0x87:
        case 0x88:
        case 0x89:
        case 0x8A:
        case 0x8B:
        case 0x8C:
        case 0x8D:
        case 0x8E:
        case 0x8F:
        case 0x90:
        case 0x91:
        case 0x92:
        case 0x93:
            break;
        default:
            return 0;
        }
        fn_80434BA4(&normal, fn_804366AC(c->p10));
        if (*fn_804352C8(fn_804366AC(c->p10), 2) < 0.7f)
            b = 0;
        else
            b = 1;
        if (b) {
            self->f18 &= ~0x4000000;
            if (!fn_80085EEC(Controller_GetActor(self)) && fn_800CC148(self, 8) && fn_800CC148(self, 7)
                && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x22))) {
                fn_800BEAC0(self, 0);
                fn_800C05BC(self);
                if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
                    goto ground;
                switch (motion) {
                case 0x86:
                case 0x87:
                case 0x88:
                case 0x89:
                case 0x8A:
                case 0x8B:
                case 0x8C:
                case 0x8D:
                case 0x8E:
                case 0x8F:
                case 0x90:
                case 0x91:
                case 0x92:
                case 0x93:
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x95, 0, 30.0f, 0, 7.5f, -1.0f);
                    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                    fn_8003ECF0(1);
                    break;
                default:
                    break;
                }
                if (handle < 0)
                    goto ground;
            } else {
            ground:
                switch (motion) {
                case 0x86:
                case 0x87:
                case 0x88:
                case 0x89:
                case 0x90:
                case 0x91:
                case 0x92:
                case 0x93:
                    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x94, 0, 30.0f, 0, 7.5f, -1.0f);
                    Controller_SetDown(self, 1);
                    dmg = 10.0f;
                    break;
                case 0x8E:
                case 0x8F:
                    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x9B, 0, 30.0f, 0, 7.5f, -1.0f);
                    Controller_SetDown(self, 1);
                    dmg = 10.0f;
                    break;
                case 0x8C:
                case 0x8D:
                    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x9A, 0, 30.0f, 0, 7.5f, -1.0f);
                    Controller_SetDown(self, 1);
                    dmg = 10.0f;
                    break;
                case 0x8A:
                case 0x8B:
                    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x99, 0, 30.0f, 0, 7.5f, -1.0f);
                    Controller_SetDown(self, 1);
                    dmg = 10.0f;
                    break;
                default:
                    break;
                }
                if (dmg != 0.0f && !(self->f10 & 1)) {
                    fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 7, 0, dmg, 0, 0, 0x20, 1, 0.0f, 0,
                                fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
                    self->f10 |= 1;
                }
                unsigned short material = 0;
                Vector pos;
                if (!other) {
                    void *body = a ? c->p4 : c->p0;
                    HkShape *shape = fn_80435340(fn_80436754(body));
                    if (shape->v18() == 0x18)
                        fn_8008A624(fn_80434ED0(shape), fn_8043D82C(body), &material);
                    else
                        material = 0;
                } else if (gameThing_HasModel(other)) {
                    material = fn_8009ABC0A(gameThing_AsModel(other));
                }
                fn_80434BA4(&pos, fn_80436684(c->p10));
                fn_80444F20(lbl_8064AA80, 1, 5, &pos, 2.0f, fn_800B1CC8(*Controller_GetActor(self)), other, &normal, material, 2);
            }
        } else {
            self->f18 |= 0x4000000;
            if (!fn_80085EEC(Controller_GetActor(self)) && fn_800CC148(self, 8) && fn_800CC148(self, 7)
                && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x22))) {
                int anim;
                if (fn_8008582C(Controller_GetActor(self)) && !fn_80085D3C(Controller_GetActor(self)))
                    goto wall;
                if (fn_8008618C(Controller_GetActor(self))
                    && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
                    goto wall;
                fn_800BEAC0(self, 0);
                fn_800C05BC(self);
                switch (motion) {
                case 0x86:
                case 0x87:
                case 0x88:
                case 0x89:
                case 0x8A:
                case 0x8B:
                case 0x8C:
                case 0x8D:
                case 0x8E:
                case 0x8F:
                case 0x90:
                case 0x92:
                    anim = 0x97;
                    break;
                default:
                    return 0;
                }
                Vector dir;
                Vector ahead;
                Contact_GetNormal(&dir, c, a, 1);
                Vector from;
                Vector_Copy(&ahead, &dir);
                fn_80433FFC(&ahead);
                Vector_Copy(&from, fn_800B1724(*Controller_GetActor(self)));
                from.z += gameThing_GetHeight(*Controller_GetActor(self)) * 0.85f;
                Placement hit;
                VectorTriple ray(&from, &ahead, fn_800B2670(*Controller_GetActor(self)) + 0.6f);
                int found = fn_8004A8A4(&ray, 0x448000, &hit, fn_800B24AC(*Controller_GetActor(self)),
                                        fn_800B1CC8(*Controller_GetActor(self)), 0, 0);
                if (!found)
                    goto wall;
                if (fn_8008603C(Controller_GetActor(self))) {
                    fn_8005AB90A(*Controller_GetActor(self), &dir);
                    handle = fn_80097CE8(*Controller_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f);
                    fn_8003ECF0(1);
                } else {
                    gameThing_FaceDir(*Controller_GetActor(self), &dir);
                    if (Controller_TryJump(self, anim))
                        return 1;
                }
            } else {
            wall:
                if (other && gameThing_IsProp(other) && !self->f4E8 && fn_800A4054(gameThing_AsProp(other)) > 0.0f) {
                    Vector pos;
                    Vector dir;
                    fn_80434BA4(&pos, fn_80436684(c->p10));
                    Contact_GetNormal(&dir, c, a, 0);
                    fn_800A2F94(gameThing_AsProp(other), Controller_GetActor(self), 7, 0, 30.0f, &pos, &dir, 0.0f, 0);
                    self->f4E8 = 1;
                }
                switch (motion) {
                case 0x86:
                case 0x87:
                case 0x88:
                case 0x89:
                case 0x90:
                case 0x92:
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x96, 0, 30.0f, 0, 7.5f, -1.0f);
                    dmg = 20.0f;
                    break;
                case 0x8A:
                case 0x8B:
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x9C, 0, 30.0f, 0, 7.5f, -1.0f);
                    dmg = 20.0f;
                    break;
                case 0x8C:
                case 0x8D:
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x9D, 0, 30.0f, 0, 7.5f, -1.0f);
                    dmg = 20.0f;
                    break;
                case 0x8E:
                case 0x8F:
                    handle = fn_80097CE8(*Controller_GetActor(self), 0x9E, 0, 30.0f, 0, 7.5f, -1.0f);
                    dmg = 20.0f;
                    break;
                default:
                    break;
                }
                if (dmg != 0.0f && !(self->f10 & 1)) {
                    fn_8002FD50(Controller_GetActor(self), Controller_GetActor(self), 1, 0, dmg, 0, 0, 0, 1, 0.0f, 0,
                                fn_800B1750(*Controller_GetActor(self)), 0xFF, 0xFF);
                    self->f10 |= 1;
                }
                unsigned short material = 0;
                Vector pos;
                if (!other) {
                    if (a)
                        fn_8008A624(fn_80434ED0(fn_80435340(fn_80436754(c->p4))), fn_8043D82C(c->p4), &material);
                    else
                        fn_8008A624(fn_80434ED0(fn_80435340(fn_80436754(c->p0))), fn_8043D82C(c->p0), &material);
                } else if (gameThing_HasModel(other)) {
                    material = fn_8009ABC0A(gameThing_AsModel(other));
                }
                fn_80434BA4(&pos, fn_80436684(c->p10));
                fn_80444F20(lbl_8064AA80, 1, 5, &pos, 2.0f, fn_800B1CC8(*Controller_GetActor(self)), other, &normal, material, 2);
            }
        }
        if (handle > 0)
            Controller_StartTimer(self, handle);
        return 1;
    } else {
        if (other && gameThing_IsProp(other) && !self->f4E8 && fn_800A4054(gameThing_AsProp(other)) > 0.0f) {
            Vector pos;
            Vector dir;
            fn_80434BA4(&pos, fn_80436684(c->p10));
            Contact_GetNormal(&dir, c, a, 0);
            fn_800A2F94(gameThing_AsProp(other), Controller_GetActor(self), 7, 0, 30.0f, &pos, &dir, 0.0f, 0);
            self->f4E8 = 1;
        }
        if (other && gameThing_IsActor(other) && gameThing_AsActor(other) && !fn_80085D3C(gameThing_AsActor(other))
            && !gameThing_IsPlayerCharA(*gameThing_AsActorP(other)) && Actor_GetController(gameThing_AsActor(other))
            && fn_800CE1B0(Actor_GetController(gameThing_AsActor(other))) != gameThing_GetHandle(*Controller_GetActor(self))) {
            Vector pos;
            Vector dir;
            fn_80434BA4(&pos, fn_80436684(c->p10));
            Contact_GetNormal(&dir, c, a, 0);
            fn_8002FD50(gameThing_AsActor(other), Controller_GetActor(self), 7, 0, 30.0f, &pos, &dir, 0, 1, 0.0f, 0, 0, 0xFF, 0xFF);
            if (Actor_GetController(gameThing_AsActor(other))->vF0())
                Actor_GetController(gameThing_AsActor(other))->v130(0x6C, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0);
        }
    }
    return 0;
}

int fn_800F02E8(register ActorController *self, int next)
{
    self->f18 &= 0x7FFFFFFF;
    return 1;
}
int fn_800F0328(register ActorController *self)
{
    int handle = -1;
    int anim = 0x60;
    float speed = 0.0f;
    Vector v18;
    int zero = 0;
    unsigned int cnt;
    Ent *node = Controller_GetTarget(self);

    if (fn_80085D3C(Controller_GetActor(self))) {
        if (!Controller_IsPowered(self))
            return 0;
        if (!fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x20)))
            return 0;
    }
    Vector v38;
    Vector v48;
    float f58 = fn_800CC1D4(self, 0, &v38);
    if (f58 > 0.2f && !Controller_IsAI(self))
        Vector_Copy(&v48, &v38);
    else
        Vector_Copy(&v48, fn_800B1750(*Controller_GetActor(self)));
    register float a = fn_800B1884(*Controller_GetActor(self), 10);
    register float b = fn_800B1884(*Controller_GetActor(self), 9);
    node = Controller_FindRangedTarget(self, a, b, fn_800B1884(*Controller_GetActor(self), 0x14), 0, &v48);
    cnt = (unsigned int)fn_800B1884(*Controller_GetActor(self), 0x10);
    cnt = cnt;
    anim = 0x61;
    self->f414 = fn_800B1884(*Controller_GetActor(self), 0x20);
    if (node) {
        gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*node));
        if (gameThing_IsActor(node) && fn_80085928(gameThing_AsActor(node))) {
            fn_800B9CE8(fn_80085928(gameThing_AsActor(node)), 1, 0, Controller_GetActor(self));
        }
    }
    handle = fn_80097CE8(*Controller_GetActor(self), anim, 0, 30.0f, 0, 7.5f, -1.0f);
    if (handle < 0)
        return 0;
    Controller_SetTarget(self, node, 1);
    self->b40A = 0;
    self->b409 = 0;
    self->b40B = 1;
    self->b40C = 0x15;
    self->f410 = 0xCA;
    self->v30(0x18);
    fn_800D9538(Controller_GetActor(self), anim, 0.0f, self->f3F4, 0);
    Controller_StartTimer(self, handle);
    return 1;
}

int fn_800F0780(register ActorController *self, int prev)
{
    self->f18 &= ~0x4000;
    Vector vel;
    Physics_GetVelocity(*Controller_GetActor(self), &vel);
    self->fDC = vel.z;
    self->fD8 = fn_800B1724(*Controller_GetActor(self))->z;
    if (self->state != 5 && self->state != 7 && self->state != 0x17)
        Physics_ZeroVelocity(*Controller_GetActor(self));
    self->f10 = 0;
    Actor *actor = Controller_GetActor(self);
    Ent *target = Controller_GetTarget(self);
    if ((fn_80095608(*actor) || fn_80085D3C(actor)) && target && gameThing_IsActor(target)) {
        void *other = gameThing_AsActor(target);
        if (other && (fn_80085D3C(other) || fn_80095608(*(Ent *)other)))
            fn_8003EE24(gameThing_GetHandle(*Controller_GetActor(self)), gameThing_GetHandle(*target), 0, 0);
    }
    return 1;
}

void fn_800F095C(register ActorController *self)
{
    if (Controller_IsTimerActive(self)) {
        if (Controller_CanCancel(self) && fn_800CB7A0(self))
            return;
        if (Controller_IsRooted(self))
            Physics_ZeroVelocity(*Controller_GetActor(self));
        else
            fn_800BDF20(self);
        return;
    }
    self->v30(2);
}

int fn_800F0A3C(register ActorController *self, int next)
{
    fn_80041E80(gameThing_GetHandle(*Controller_GetActor(self)));
    return 1;
}

void fn_800F0AA0(register ActorController *self, Vector *dir, Ent *target, Vector *out)
{
    float dist = Vector_Distance(fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*target));
    float spread = 0.0f;
    float lo = fn_800B1884(*Controller_GetActor(self), 7);
    float hi = fn_800B1884(*Controller_GetActor(self), 8);
    if (dist > hi)
        dist = hi;
    if (dist > lo) {
        spread = fn_80171F8C() * 4.656613e-10f - 0.5f;
        spread = spread * ((dist - lo) / hi);
        Vector v;
        ((ActorBase *)target)->v30(&v, 0);
        v.z += spread;
        Vector_Sub(out, &v, dir);
        Vector_Normalize(out);
    }
}

int fn_800F0C70(register ActorController *self, int retarget, int noTarget, int face, Vector *at)
{
    void *f18 = 0;
    Vector v20;
    Vector v30;
    Vector v40;
    Ent *f50;
    int f54 = 0;
    Vector_Copy(&v40, fn_800B1750(*Controller_GetActor(self)));
    switch (self->b409) {
    case 4:
    case 5:
        f18 = fn_800FD5FC(fn_800ACD20(*Controller_GetActor(self), self->b409 + 0xD6), 0);
        break;
    default:
        f18 = fn_800FD5FC(fn_800ACD20(*Controller_GetActor(self), self->b409 + 0x5A), 0);
        break;
    }
    if (retarget && Controller_GetTarget(self) && !gameThing_IsProp(Controller_GetTarget(self))) {
        f50 = Controller_GetTarget(self);
    } else {
        Mgr *f58 = fn_800531AC();
        if (fn_80426AB0(&lbl_80552110) && fn_8008582C(Controller_GetActor(self)) && f58 && f58->f78)
            f50 = (Ent *)fn_80432924(&lbl_80552110);
        else
            f50 = Controller_FindRangedTarget(self, fn_800B1884(*Controller_GetActor(self), 0xA), fn_800B1884(*Controller_GetActor(self), 9),
                              fn_800B1884(*Controller_GetActor(self), 0x14), noTarget, 0);
    }
    fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), self->b40A + 0x5E), self->b40C, self->b40B);
    if (Controller_IsAI(self) && fn_80134870(fn_80085980(Controller_GetActor(self)))
        && gameThing_IsActor(fn_80134870(fn_80085980(Controller_GetActor(self)))))
        f50 = fn_80134870(fn_80085980(Controller_GetActor(self)));
    if (!f18)
        return 0;
    if (!Controller_IsReplaying(self) && !(self->f10 & 0x1000) && self->f414 != 0.0f) {
        fn_80084A60(Controller_GetActor(self), self->f414);
        self->f10 |= 0x1000;
    }
    if (!fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), self->b40C, self->b40B, &v20, fn_800B1668A(*Controller_GetActor(self)))) {
        if (fn_800B1318(*Controller_GetActor(self)) == 1)
            Vector_Copy(&v20, fn_800B1724(*Controller_GetActor(self)));
        else
            Vector_AddScaled(&v20, fn_800B1724(*Controller_GetActor(self)), &lbl_80593DE0, gameThing_GetHeight(*Controller_GetActor(self)) * 0.9f);
    }
    if (at)
        Vector_Copy(&v20, at);
    if (f50) {
        Vector v60;
        ((ActorBase *)f50)->v30(&v60, 0);
        if (gameThing_IsActor(f50)
            && (Controller_IsDown(*fn_80085928(gameThing_AsActor(f50))) || Controller_GetState(*fn_80085928(gameThing_AsActor(f50))) == 0xD))
            v60.z += 0.2f;
        Vector_Sub(&v30, &v60, &v20);
        Vector_Normalize(&v30);
        if (!fn_800CD064(self) && !Controller_IsSuspended(self))
            gameThing_FaceDir(*Controller_GetActor(self), &v30);
        if (Controller_IsAI(self))
            fn_800F0AA0(self, &v20, f50, &v30);
    } else if (noTarget) {
        Vector_Negate(&v30, fn_800B1750(*Controller_GetActor(self)));
        gameThing_FaceDir(*Controller_GetActor(self), &v30);
    } else {
        Vector_Copy(&v30, fn_800B1750(*Controller_GetActor(self)));
        gameThing_FaceDir(*Controller_GetActor(self), &v30);
    }
    Matrix m;
    if (!fn_800862DC(Controller_GetActor(self)) && Controller_GetActor(self)->v1D0(0.15f))
        Matrix_FromForward(&m, fn_800B1750(*Controller_GetActor(self)));
    else
        Matrix_FromForward(&m, &v30);
    Vector_Copy((Vector *)((char *)&m + 0x30), &v20);
    void *f58 = fn_800503B8(f18, &m, Controller_GetActor(self), gameThing_GetHandle(*Controller_GetActor(self)), 0, 0, 0, 1);
    if (f58) {
        fn_800A1100(f58, f50, 0);
        if (f50 && gameThing_IsActor(f50) && fn_80085928(gameThing_AsActor(f50)))
            fn_800B9CE8(fn_80085928(gameThing_AsActor(f50)), 6, f58, Controller_GetActor(self));
        if (fn_800B24AC(*(Ent *)f58))
            Physics_DisableCollision(*Controller_GetActor(self), f58);
        f54 = fn_8009ABECA(f58);
    }
    if (f54)
        fn_8010D050(Controller_GetActor(self), 0xC, f54, 500, 0, 0, 0);
    if (face)
        gameThing_FaceDir(*Controller_GetActor(self), &v40);
    return 1;
}

int fn_800F1644(register ActorController *self)
{
    void *tpl = 0;
    Vector a;
    Vector b;
    int voice;
    Ent *tgt;
    switch (self->b409) {
    case 4:
    case 5:
        tpl = fn_800FD5FC(fn_800ACD20(*Controller_GetActor(self), self->b409 + 0xD6), 0);
        break;
    default:
        tpl = fn_800FD5FC(fn_800ACD20(*Controller_GetActor(self), self->b409 + 0x5A), 0);
        break;
    }
    if (!tpl)
        return 0;
    tgt = Controller_FindRangedTarget(self, fn_800B1884(*Controller_GetActor(self), 10), fn_800B1884(*Controller_GetActor(self), 9),
                      fn_800B1884(*Controller_GetActor(self), 0x15), 0, 0);
    if (Controller_IsAI(self) && fn_80134870(fn_80085980(Controller_GetActor(self)))
        && gameThing_IsActor(fn_80134870(fn_80085980(Controller_GetActor(self)))))
        tgt = fn_80134870(fn_80085980(Controller_GetActor(self)));
    fn_80393D0C(*Controller_GetActor(self), fn_800ACD20(*Controller_GetActor(self), self->b40A + 0x5E), self->b40C,
                self->b40B);
    if (!fn_801A5104(fn_8009AD80(*Controller_GetActor(self)), self->b40C, self->b40B, &b,
                     fn_800B1668A(*Controller_GetActor(self)))) {
        if (fn_800B1318(*Controller_GetActor(self)) == 1)
            Vector_Copy(&b, fn_800B1724(*Controller_GetActor(self)));
        else
            Vector_AddScaled(&b, fn_800B1724(*Controller_GetActor(self)), &lbl_80593DE0,
                        gameThing_GetHeight(*Controller_GetActor(self)) * 0.9f);
    }
    if (tgt) {
        Vector tv;
        float len;
        ((ActorBase *)tgt)->v30(&tv, 0);
        Vector_Sub(&a, &tv, &b);
        len = Vector_NormalizeLen(&a);
        if (gameThing_IsActor(tgt)
            && (Controller_IsDown(*fn_80085928(gameThing_AsActor(tgt))) || Controller_GetState(*fn_80085928(gameThing_AsActor(tgt))) == 0xD))
            a.z += 0.1f;
        if (fn_8008582C(Controller_GetActor(self)) && !fn_80085D3C(Controller_GetActor(self))) {
            Vector_Copy(&a, fn_800B1750(*Controller_GetActor(self)));
            a.z -= 0.6f;
            Vector_Normalize(&a);
            tgt = 0;
        }
    } else {
        Vector_Copy(&a, fn_800B1750(*Controller_GetActor(self)));
        a.z -= 0.6f;
        Vector_Normalize(&a);
    }
    Matrix m;
    Matrix_FromForward(&m, &a);
    Vector_Copy((Vector *)((char *)&m + 0x30), &b);
    void *proj = fn_800503B8(tpl, &m, Controller_GetActor(self), gameThing_GetHandle(*Controller_GetActor(self)), 0, 0, 0, 1);
    if (proj) {
        fn_800A1100(proj, tgt, 0);
        if (tgt && gameThing_IsActor(tgt) && fn_80085928(gameThing_AsActor(tgt)))
            fn_800B9CE8(fn_80085928(gameThing_AsActor(tgt)), 6, proj, Controller_GetActor(self));
        if (fn_800B24AC(*(Ent *)proj))
            Physics_DisableCollision(*Controller_GetActor(self), proj);
        voice = fn_8009ABECA(proj);
    } else {
        voice = 0;
    }
    if (voice)
        fn_8010D050(Controller_GetActor(self), 0xC, voice, 500, 0, 0, 0);
    return 1;
}

int fn_800F1D8C(register ActorController *self, int prev)
{
    Vector dir;
    float push = fn_800CC1D4(self, 0, &dir);
    Ent *target = Controller_GetTarget(self);
    if (!target)
        target = fn_80134870(fn_80085980(Controller_GetActor(self)));
    if (!target)
        return 0;
    gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
    float dist = Vector_Distance(fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*target));
    int motion;
    float ahead = Vector_Dot(&dir, fn_800B1750(*Controller_GetActor(self)));
    if (ahead > -0.5f && ahead < 0.5f) {
        Vector side;
        Vector_Cross(&side, &lbl_80593DE0, &dir);
        if (Vector_Dot(&side, fn_800B1750(*Controller_GetActor(self))) > 0.0)
            motion = 0x17;
        else
            motion = 0x16;
    } else if (ahead < 0.0f) {
        motion = 0x18;
    } else {
        motion = 1;
    }
    if (dist < fn_800B1884(*Controller_GetActor(self), 0xD3) && motion == 1) {
        if (fn_80435904() & 1)
            motion = 0x16;
        else
            motion = 0x17;
    }
    if (dist < fn_800B1884(*Controller_GetActor(self), 0xD2))
        motion = 0x18;
    if (motion == 0x17 || motion == 0x16) {
        Vector side;
        int hit;
        if (motion == 0x17)
            Vector_Copy(&side, fn_800B17A8(*Controller_GetActor(self)));
        else
            Vector_Negate(&side, fn_800B17A8(*Controller_GetActor(self)));
        if (fn_8015E2FC(fn_80085980(Controller_GetActor(self)), &side, 2.0f, &hit, 0.0f)) {
            if (motion == 0x17)
                motion = 0x16;
            else
                motion = 0x17;
        }
    }
    fn_8009AEC8(*Controller_GetActor(self), 0);
    unsigned int handle = fn_80097CE8(*Controller_GetActor(self), motion, 1, 30.0f, 0, 7.5f, -1.0f);
    Controller_StartTimer(self, handle);
    return 1;
}

int fn_800F218C(register ActorController *self, int next)
{
    return 1;
}

void fn_800F21C0(register ActorController *self)
{
    if (Controller_IsTimerActive(self)) {
        Vector vel;
        if (fn_800CC0BC(self, 5) && Controller_TryJump(self, 0))
            return;
        if (!Controller_GetActor(self)->v1D0(0.15f)) {
            self->v30(5);
            return;
        }
        Ent *target = Controller_GetTarget(self);
        if (fn_8008582C(Controller_GetActor(self)))
            target = fn_80134870(fn_80085980(Controller_GetActor(self)));
        if (target) {
            Vector dir;
            int side;
            Vector_Sub(&dir, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
            Vector_Normalize(&dir);
            gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
            switch (*(int *)(fn_8009AF80(*Controller_GetActor(self)) + 0x18)) {
            case 0x16:
                Vector_Negate(&vel, fn_800B17A8(*Controller_GetActor(self)));
                side = 0;
                break;
            case 0x17:
                Vector_Copy(&vel, fn_800B17A8(*Controller_GetActor(self)));
                side = 2;
                break;
            case 0x18:
                Vector_Negate(&vel, fn_800B1750(*Controller_GetActor(self)));
                side = 3;
                break;
            case 1:
                Vector_Copy(&vel, fn_800B1750(*Controller_GetActor(self)));
                side = 1;
                break;
            default:
                break;
            }
            fn_80435530(&vel, 2.0f);
            if (fn_801600DC(fn_80085980(Controller_GetActor(self)), side, 2.5f))
                fn_80065CB0A(*Controller_GetActor(self), &vel);
            else
                self->v30(2);
        }
        return;
    }
    self->v30(2);
}

int fn_800F257C(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x1E:
        break;
    default:
        return 0;
    }
    return 1;
}
int fn_800F25D8(register ActorController *self, int prev)
{
    if (fn_80085EEC(Controller_GetActor(self))) {
        self->v30(1);
        return 0;
    }
    Controller_DenyCancel(*self);
    self->f18 &= ~0x80000;
    self->f10 &= 0x70;
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    Physics_SetFriction(*Controller_GetActor(self), 100.0f);
    int handle = fn_80097CE8(*Controller_GetActor(self), 0x19, 1, 30.0f, 0, 7.5f, -1.0f);
    if (handle < 0) {
        self->v30(2);
        return 0;
    }
    Controller_SetDown(self, 1);
    Controller_SetMoving(self, 0);
    Controller_StartTimer(self, 0);
    Controller_StartTimer2(self, 0);
    return 1;
}

void fn_800F2780(register ActorController *self)
{
    fn_800BEAC0(self, 0);
    if (!(self->f10 & 1) && !fn_800C388C(self, 0, 0, 0.7f, 0)) {
        self->v30(6);
        return;
    }
    if (fn_80086614(Controller_GetActor(self)) < 1.0f) {
        fn_80030930(Controller_GetActor(self), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        return;
    }
    if (Controller_IsTimerActive(self)) {
        fn_800BDF20(self);
        if (self->f10 & 1) {
            if (fn_800CC148(self, 0))
                Controller_SetBlocking(self, 1);
            else
                Controller_SetBlocking(self, 0);
        }
        if (Controller_CanCancel(self)) {
            Vector unused;
            if (fn_800CC0BC(self, 2) || fn_800CC0BC(self, 5) || fn_800CC0BC(self, 0xA) || fn_800CC0BC(self, 4) || fn_800CC0BC(self, 0)) {
                fn_800CC3A4(self);
                goto ready;
            }
            if (self->f10 & 1) {
                Vector dir;
                float push = fn_800CC1D4(self, 0, &dir);
                if (push > 0.5f) {
                    fn_800CC3A4(self);
                    goto ready;
                }
            }
        }
        return;
    }
ready:
    if (self->f10 & 1) {
        self->f10 &= ~1;
        fn_8019A8C0(fn_8009AF80(*Controller_GetActor(self)), 0);
        self->v30(2);
        fn_800CB7A0(self);
        return;
    }
    Physics_ZeroVelocity(*Controller_GetActor(self));
    Vector stick;
    float push = fn_800CC1D4(self, 0, &stick);
    if (fn_800CC0BC(self, 2)) {
        if (fn_8008618C(Controller_GetActor(self)) && fn_80086730(Controller_GetActor(self)) < fn_800B1884(*Controller_GetActor(self), 0xDE))
            return;
        Vector dir;
        if (push > 0.5f)
            Vector_Copy(&dir, &stick);
        else
            Vector_Copy(&dir, fn_800B1750(*Controller_GetActor(self)));
        Ent *target = Controller_FindTarget(self, fn_800B1884(*Controller_GetActor(self), 0xDF), fn_800B1884(*Controller_GetActor(self), 0), 0, &dir, 0);
        fn_8009AEC8(*Controller_GetActor(self), 0);
        if (target) {
            Vector to;
            Vector_Sub(&to, fn_800B1724(*target), fn_800B1724(*Controller_GetActor(self)));
            fn_8042FB28(&to)->z = 0.0f;
            float dist = Vector_NormalizeLen(&to);
            if (dist < fn_800B1884(*Controller_GetActor(self), 0xA3))
                gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
        } else {
            gameThing_FaceDir(*Controller_GetActor(self), &dir);
        }
        if (Controller_IsPowered(self) && fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
            Controller_StartAttack(self, 0x36, 0);
        else
            Controller_StartAttack(self, 0x2E, 0);
        return;
    }
    if (fn_800CC0BC(self, 0) && Controller_IsPowered(self) && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x26))) {
        Controller_SetDown(self, 0);
        if (fn_80084A60(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x26) * 0.5f)) {
            self->v30(0x16);
            self->f18 &= ~0x80000;
            Controller_DenyCancel(*self);
            int handle = fn_80097CE8(*Controller_GetActor(self), 0x1A, 0, 30.0f, 0, 7.5f, -1.0f);
            if (handle > 0)
                Controller_StartTimer(self, handle);
            return;
        }
    }
    if (fn_800CC0BC(self, 5) || fn_800CC0BC(self, 0xA) || fn_800CC0BC(self, 4) || fn_800CC0BC(self, 0)) {
        if (push > 0.5f)
            gameThing_FaceDir(*Controller_GetActor(self), &stick);
        fn_800F2F80(self);
    }
}

void fn_800F2F80(register ActorController *self)
{
    Physics_SetFriction(*Controller_GetActor(self), 0.0f);
    fn_8009AEC8(*Controller_GetActor(self), 0);
    fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
    int handle = fn_80097CE8(*Controller_GetActor(self), 0x1A, 0, 30.0f, 0, 7.5f, -1.0f);
    Controller_SetDown(self, 0);
    if (handle > 0) {
        Controller_StartTimer(self, handle);
        self->f10 |= 1;
        Controller_SetDown(self, 0);
        self->f18 &= ~0x80000;
        Controller_DenyCancel(*self);
    } else {
        self->v30(2);
    }
}

int fn_800F30E8(register ActorController *self, int prev)
{
    Controller_SetDown(self, 0);
    Controller_DenyCancel(*self);
    self->f18 &= 0xFFD5FFFF;
    if (fn_800862AC(Controller_GetActor(self)))
        fn_80446784(fn_8009AD80(*Controller_GetActor(self)));
    Physics_SetFriction(*Controller_GetActor(self), 4.0f);
    Controller_SetBlocking(self, 0);
    return 1;
}

int fn_800F31BC(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x12:
        Controller_AllowCancel(self);
        break;
    case 0x14:
        fn_8009AEC8(*Controller_GetActor(self), 0);
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_800F3254(register ActorController *self, int prev)
{
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Ent *target = Controller_GetTarget(self);
    if (target && gameThing_IsProp(target))
        Controller_SetTarget(self, 0, 1);
    else if (target && gameThing_IsActor(target) && fn_80085928(gameThing_AsActor(target)))
        fn_800B9CE8(fn_80085928(gameThing_AsActor(target)), 0xA, 0, Controller_GetActor(self));
    self->f18 &= ~0x4000;
    self->f10 &= 0x70;
    return 1;
}

void fn_800F3384(register ActorController *self)
{
    fn_800BDF20(self);
    if (Controller_IsTimedMove(self))
        Controller_StepTimedMove(self);
    if (!(self->f10 & 0x10) && !Controller_GetActor(self)->v1D0(0.15f)) {
        self->v30(5);
        return;
    }
    if (fn_800CC0BC(self, 2))
        self->f10 |= 1;
    if (fn_800CC0BC(self, 5))
        self->f10 |= 8;
    if (fn_8008609C(Controller_GetActor(self)) && !(self->f10 & 2)) {
        Vector stick;
        float push = fn_800CC1D4(self, 0, &stick);
        if ((self->f10 & 4) || fn_800CC148(self, 0x16)) {
            float ahead = Vector_Dot(&stick, fn_800B1750(*Controller_GetActor(self)));
            switch (fn_8009AFC8(*Controller_GetActor(self))) {
            case 0x56:
            case 0x57:
                if (push > 0.5f && ahead > 0.5f)
                    self->f10 |= 2;
                break;
            case 0x5A:
            case 0x5B:
                if (push > 0.5f && ahead < -0.5f)
                    self->f10 |= 2;
                break;
            }
        } else if (push < 0.2f) {
            self->f10 |= 4;
        }
    }
    if (Controller_CanCancel(self)) {
        if (self->f10 & 1) {
            int motion = 0x5C;
            fn_800BEAC0(self, 0);
            if (Controller_IsPowered(self) && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
                motion = 0x5D;
            if (Controller_StartAttack(self, motion, 0)) {
                fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
                return;
            }
        }
        if (Controller_GetActor(self)->v1D0(0.15f)) {
            if (fn_800CC0BC(self, 5) || (self->f10 & 8)) {
                if (Controller_TryJump(self, 0))
                    return;
            }
            if (!fn_800CC148(self, 0)) {
                Vector stick;
                float push = fn_800CC1D4(self, 0, &stick);
                if (push > 0.1f) {
                    Controller_StartTimer(self, 0);
                    fn_8009AEC8(*Controller_GetActor(self), 0);
                    self->v30(4);
                }
            }
        }
    }
    if (Controller_IsTimerActive(self)) {
        if (Controller_GetTarget(self) && gameThing_IsPlayerChar(Controller_GetTarget(self))) {
            Vector to;
            Vector_Sub(&to, fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*Controller_GetTarget(self)));
            if ((to.z < 0.0f ? -to.z : to.z) <= 0.2f) {
                gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*Controller_GetTarget(self)));
                float dist = fn_804341BC(fn_800B1724(*Controller_GetActor(self)), fn_800B1724(*Controller_GetTarget(self)));
                if (dist < 2.5f) {
                    Vector vel;
                    Physics_GetVelocity(*Controller_GetActor(self), &vel);
                    if (dist < 1.5)
                        fn_80447378(&vel, 0.3f);
                    else
                        fn_80447378(&vel, 0.5f);
                    fn_80065CB0A(*Controller_GetActor(self), &vel);
                }
            }
        }
        return;
    }
    if (fn_800CC148(self, 0)) {
        self->v30(0x15);
        return;
    }
    self->v30(2);
}

int fn_800F3AE0(register ActorController *self, int unused)
{
    register unsigned int now = Clock_GetGameMs(lbl_80593BE8);
    self->fD4 = now + fn_800B18EC(*Controller_GetActor(self), 60);
    self->f18 &= 0xFFD7FFFF;
    Controller_GetActor(self)->f30 &= ~2;
    Physics_SetGravity(*Controller_GetActor(self), 1, 0);
    Controller_SetBlocking(self, 0);
    if (Controller_IsAI(self) && fn_80085980(Controller_GetActor(self))) {
        fn_80136214(fn_80085980(Controller_GetActor(self)), 0x19);
        AI_DisableBehavior(fn_80085980(Controller_GetActor(self)), 0x19);
    }
    return 1;
}

int fn_800F3C2C(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x12:
        self->f18 |= 0x4000;
        break;
    case 0x2C:
        self->f10 &= ~6;
        break;
    case 0x2E:
        if (self->f10 & 2) {
            int motion = fn_8009AFC8(*Controller_GetActor(self));
            fn_8009AF28(*Controller_GetActor(self));
            if (motion == 0x5A || motion == 0x5B)
                Controller_StartTimer(self, fn_80097CE8(*Controller_GetActor(self), 0x5B, 1, 30.0f, 0, 7.5f, -1.0f));
            else
                Controller_StartTimer(self, fn_80097CE8(*Controller_GetActor(self), 0x57, 1, 30.0f, 0, 7.5f, -1.0f));
            self->f10 &= ~6;
        } else if (self->f10 & 1) {
            int motion = 0x5C;
            fn_800BEAC0(self, 0);
            if (Controller_IsPowered(self) && fn_80084B68(Controller_GetActor(self), fn_800B1884(*Controller_GetActor(self), 0x1F)))
                motion = 0x5D;
            if (Controller_StartAttack(self, motion, 0))
                fn_80097CE8(*Controller_GetActor(self), 4, 1, 30.0f, 0, 7.5f, -1.0f);
        } else if (self->f10 & 8) {
            if (Controller_TryJump(self, 0))
                return 1;
        }
        break;
    case 0x16:
        if (!Controller_GetActor(self)->v1D0(0.15f)) {
            fn_8009AEC8(*Controller_GetActor(self), 0);
            Controller_StartTimer(self, 0);
            self->v30(5);
        }
        break;
    case 4:
        fn_800F0C70(self, 1, 0, 0, 0);
        break;
    case 0x28:
        self->f10 |= 0x10;
        Physics_SetGravity(*Controller_GetActor(self), 0, 0);
        break;
    case 0x5A:
        self->f10 &= ~0x10;
        Physics_SetGravity(*Controller_GetActor(self), 1, 0);
        break;
    default:
        return 0;
    }
    return 1;
}

int fn_800F4030(register ActorController *self, int prev)
{
    if (Controller_IsHolding(self))
        return 0;
    fn_8009AEC8(*Controller_GetActor(self), 0);
    Controller_DenyCancel(*self);
    self->f10 = 0;
    int handle = fn_80097CE8(*Controller_GetActor(self), 0x14A, 0, 30.0f, 0, 7.5f, -1.0f);
    Controller_StartTimer(self, handle);
    Controller_StartTimer2(self, 0);
    return 1;
}

void fn_800F4110(register ActorController *self)
{
    if (!fn_800C388C(self, 0, 0, 0.7f, 0)) {
        self->v30(5);
        return;
    }
    if (Controller_IsTimerActive(self)) {
        fn_800BDF20(self);
        Ent *target = Controller_GetTarget(self);
        if (!target)
            target = fn_80134870(fn_80085980(Controller_GetActor(self)));
        if (target)
            gameThing_FacePoint(*Controller_GetActor(self), fn_800B1724(*target));
        if (Controller_CanCancel(self)) {
            Vector stick;
            if (fn_800CC0BC(self, 2) || fn_800CC0BC(self, 5) || fn_800CC0BC(self, 0xA) || fn_800CC0BC(self, 4) || fn_800CC0BC(self, 0)
                || fn_800CC1D4(self, 0, &stick) > 0.5f) {
                fn_800CC3A4(self);
                goto done;
            }
        }
        return;
    }
done:
    self->v30(2);
}

int fn_800F4338(register ActorController *self, int next)
{
    return 1;
}

int fn_800F436C(register ActorController *self, Channel *ch, int type, int value, int extra)
{
    switch (type) {
    case 0x48:
        break;
    case 0x49:
        break;
    default:
        return 0;
    }
    return 1;
}
void AttackVolume_Init(register Volume *self, ActorController *owner, int number)
{
    self->owner = owner;
    self->number = number;
    switch (self->number) {
    case 1:
        self->fromKind = 3;
        self->fromIndex = 1;
        self->toKind = 5;
        self->toIndex = 1;
        break;
    case 2:
        self->fromKind = 3;
        self->fromIndex = 2;
        self->toKind = 5;
        self->toIndex = 2;
        break;
    case 3:
        self->fromKind = 0x15;
        self->fromIndex = 2;
        self->toKind = 0x17;
        self->toIndex = 2;
        break;
    case 4:
        self->fromKind = 0x15;
        self->fromIndex = 1;
        self->toKind = 0x17;
        self->toIndex = 1;
        break;
    case 5:
        self->fromKind = 0x28;
        self->fromIndex = 1;
        self->toKind = 0x2A;
        self->toIndex = 1;
        break;
    case 6:
        self->fromKind = 0x28;
        self->fromIndex = 2;
        self->toKind = 0x2A;
        self->toIndex = 2;
        break;
    case 7:
        self->fromKind = 0x2B;
        self->fromIndex = 0;
        self->toKind = 0x2C;
        self->toIndex = 0;
        break;
    default:
        break;
    }
}

int fn_800F4560(register Volume *self, int target)
{
    unsigned int i;
    for (i = 0; i < self->hitCount; i++) {
        if (self->hits[i] == target)
            return 1;
    }
    return 0;
}

int fn_800F45EC(register Volume *self, int target)
{
    if (self->hitCount > 0xB)
        return 0;
    self->hits[self->hitCount++] = target;
    return 1;
}

void fn_800F4664(register Volume *self, Vector *from, Vector *to)
{
    Vector_Copy(&self->lastFrom, from);
    Vector_Copy(&self->lastTo, to);
    self->started = Clock_GetGameMs(lbl_80593BE8);
}

int fn_800F46D8(register Volume *self)
{
    Actor *actor = Controller_GetActor(self->owner);
    Vector from;
    Vector to;
    unsigned char tier = fn_800CE554(self->owner);
    if (Controller_IsHolding(self->owner) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self->owner)))) {
        void *held = gameThing_AsProp(Controller_GetHeld(self->owner));
        if (!fn_801A5104(fn_8009AD80(*(Ent *)held), self->fromKind, fn_8009AB64(held), &from, 0))
            return 0;
        if (!fn_801A5104(fn_8009AD80(*(Ent *)held), self->toKind, fn_8009AB64(held), &to, 0))
            return 0;
    } else {
        if (!fn_801A5104(fn_8009AD80(*actor), self->fromKind, self->fromIndex, &from, 0))
            return 0;
        if (!fn_801A5104(fn_8009AD80(*actor), self->toKind, self->toIndex, &to, 0))
            return 0;
    }
    Vector dir;
    Vector_Sub(&dir, &to, &from);
    float len = Vector_NormalizeLen(&dir);
    Vector mid;
    Vector_AddScaled(&mid, &from, &dir, len * 0.5f);
    Query q;
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434CDC(&q, 8);
    fn_80434CDC(&q, 2);
    fn_80434D18(&q, actor);
    fn_80434CB0(&q);
    int world = fn_8004DCA0(fn_800B1CC8(*actor), &mid);
    if (!world)
        return 0;
    fn_8004E4B4(&q, &mid, 2.0f * len, fn_800B1CC8(*actor));
    int hit = 0;
    if (q.count) {
        unsigned int i;
        for (i = 0; i < q.count; i++) {
            Ent *target = fn_80434C2C(&q.slot[i]);
            if (!target)
                continue;
            if (fn_800F4560(self, gameThing_GetHandle(*target)))
                continue;
            Controller_LandHit(self->owner, target, &mid, &dir, tier, 0, 1, self->fromKind, self->fromIndex, 0);
            fn_800F45EC(self, gameThing_GetHandle(*target));
            hit = 1;
            continue;
        }
    }
    return hit;
}

int AttackVolume_Test(register Volume *self)
{
    Actor *actor = Controller_GetActor(self->owner);
    void *held = 0;
    int tier = fn_800CE554(self->owner);
    if (tier > 4)
        tier = 0;
    Vector from;
    Vector to;
    if (Controller_IsHolding(self->owner) && Controller_GetHeld(self->owner) && fn_800A4130(gameThing_AsProp(Controller_GetHeld(self->owner)))) {
        held = gameThing_AsProp(Controller_GetHeld(self->owner));
        if (!fn_801A5104(fn_8009AD80(*(Ent *)held), self->fromKind, fn_8009AB64(held), &from, 0))
            return 0;
        if (!fn_801A5104(fn_8009AD80(*(Ent *)held), self->toKind, fn_8009AB64(held), &to, 0))
            return 0;
    } else {
        if (!fn_801A5104(fn_8009AD80(*actor), self->fromKind, self->fromIndex, &from, 0))
            return 0;
        if (!fn_801A5104(fn_8009AD80(*actor), self->toKind, self->toIndex, &to, 0))
            return 0;
    }
    Vector dir;
    Vector_Sub(&dir, &to, &from);
    float len = Vector_NormalizeLen(&dir);
    Vector mid;
    Vector_AddScaled(&mid, &from, &dir, len * 0.5f);
    Query q;
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434CDC(&q, 8);
    fn_80434CDC(&q, 2);
    fn_80434D18(&q, actor);
    fn_80434CB0(&q);
    int world = fn_8004DCA0(fn_800B1CC8(*actor), &mid);
    if (!world)
        return 0;
    fn_8004E4B4(&q, &mid, len, fn_800B1CC8(*actor));
    int hit = 0;
    Placement best;
    if (q.count || fn_80095BC4(&lbl_80552110)) {
        Body *body = 0;
        Segment seg;
        ObjEx res;
        Vector a;
        Vector b;
        Vector c;
        float t;
        unsigned int count = q.count;
        if (!count && fn_80095BC4(&lbl_80552110))
            count = 1;
        unsigned int i;
        for (i = 0; i < count; i++) {
            Ent *target = 0;
            if (q.count) {
                target = fn_80434C2C(&q.slot[i]);
                if (!target)
                    continue;
            }
            if (target) {
                if (fn_800F4560(self, gameThing_GetHandle(*target)))
                    continue;
                body = HitRegions_Find(target);
                if (!body && !fn_800B24AC(*target))
                    continue;
            }
            fn_80438928(&seg, &from, &dir, len);
            fn_80447504(&res, &seg);
            if (fn_804373A4(&res)) {
            } else {
            }
            if (body && !lbl_8066BA84) {
                body->v20(&res, 0x100000, 0);
            } else if (target) {
                fn_80437B60(fn_800B24AC(*target), &res, 0);
            }
            if (target && fn_804373A4(&res)) {
                int data = 0;
                if (gameThing_HasModel(target))
                    data = fn_8009ABC0A(gameThing_AsModel(target));
                if (gameThing_IsActor(target) && Controller_IsDown(*fn_80085928(gameThing_AsActor(target)))) {
                    Vector normal(0.0f, 0.0f, 1.0f, 1.0f);
                    Vector offset(0.0f, 0.0f, fn_800B2670(*target), 1.0f);
                    Vector pos;
                    Vector_Copy(&pos, fn_800B1724(*target));
                    Vector_AddTo(&pos, &offset);
                    Controller_LandHit(self->owner, target, &pos, &normal, tier, 0, 1, self->fromKind, self->fromIndex, data);
                } else {
                    Controller_LandHit(self->owner, target, fn_804471A8(fn_804374E8(&res)), fn_80437168(fn_804374E8(&res)), tier, 0, 1, self->fromKind, self->fromIndex, data);
                }
                fn_800F45EC(self, gameThing_GetHandle(*target));
                hit = 1;
                best = *fn_804374E8(&res);
                continue;
            }
            if (!fn_80447724(self)) {
                Vector_Sub(&c, &self->lastTo, &self->lastFrom);
                Vector_Normalize(&c);
                for (t = len; t > 0.0f; t -= 0.3f) {
                    Vector_AddScaled(&a, &self->lastFrom, &c, t);
                    Vector_AddScaled(&b, &from, &dir, t);
                    fn_80447670(&seg, &a, &b);
                    fn_80447504(&res, &seg);
                    if (body && !lbl_8066BA84) {
                        body->v20(&res, 0x100000, 0);
                    } else if (target) {
                        fn_80437B60(fn_800B24AC(*target), &res, 0);
                    }
                    if (fn_804373A4(&res)) {
                    } else {
                    }
                    if (target && fn_804373A4(&res)) {
                        int data = 0;
                        if (gameThing_HasModel(target))
                            data = fn_8009ABC0A(gameThing_AsModel(target));
                        if (gameThing_IsActor(target) && Controller_IsDown(*fn_80085928(gameThing_AsActor(target)))) {
                            Vector normal(0.0f, 0.0f, 1.0f, 1.0f);
                            Vector offset(0.0f, 0.0f, fn_800B2670(*target), 1.0f);
                            Vector pos;
                            Vector_Copy(&pos, fn_800B1724(*target));
                            Vector_AddTo(&pos, &offset);
                            Controller_LandHit(self->owner, target, &pos, &normal, tier, 0, fn_80437194(fn_804374E8(&res)), self->fromKind, self->fromIndex, data);
                        } else {
                            Controller_LandHit(self->owner, target, fn_804471A8(fn_804374E8(&res)), fn_80437168(fn_804374E8(&res)), tier, 0, fn_80437194(fn_804374E8(&res)), self->fromKind, self->fromIndex, data);
                        }
                        fn_800F45EC(self, gameThing_GetHandle(*target));
                        hit = 1;
                        best = *fn_804374E8(&res);
                        break;
                    }
                }
            }
        }
    }
    if (self->cooldown > 0.0f) {
        self->cooldown = self->cooldown - Clock_GetGameDelta(lbl_80593BE8);
    } else if (!hit && self->cooldown <= 0.0f) {
        Placement p;
        Vector unused0;
        Vector unused1;
        Vector start;
        fn_800B16D8(actor, &start);
        start.z = mid.z;
        Vector ray;
        Vector_Sub(&ray, &mid, &start);
        ray.z = 0.0f;
        float r = Vector_NormalizeLen(&ray) + 0.2f;
        int found = fn_8004A758(&start, &ray, r, 1, &p, fn_800B24AC(*actor), 0, 0, 10);
        if (found) {
            Ent *target = fn_80048A74(&p);
            unsigned short value = 0;
            if (fn_804471D4(&p)->v18() == 0x18) {
                fn_8008A624(fn_80434ED0(fn_804471D4(&p)), *fn_80434E7C(&p), &value);
            } else {
                value = 0;
            }
            Controller_LandHit(self->owner, target, fn_804471A8(&p), fn_80437168(&p), tier, self->worldHits, 1, self->fromKind, self->fromIndex, value);
            hit = 1;
            best = p;
            self->cooldown = 0.05f;
            self->worldHits++;
        }
    }
    if (hit && held) {
        fn_800A2F94(held, actor, 7, tier, fn_800CE584(self->owner), fn_804471A8(&best), fn_80437168(&best), 0.0f, 0);
        if (gameThing_IsRemoved(held))
            Controller_DropHeld(self->owner, gameThing_AsActorK(held), 1, 0);
    }
    fn_800F4664(self, &from, &to);
    return hit;
}

void fn_800F5BDC(int init, int priority)
{
    if (priority == 0xFFFF && init) {
        Float4_InitA(lbl_80552BE0, 0.0f, 0.0f, 0.0f, 1.0f);
        Float4_InitA(lbl_80552BF0, 0.0f, 0.0f, 0.0f, 1.0f);
    } else {
    }
}

void fn_800F5C8C(void)
{
    fn_800F5BDC(1, 65535);
}
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800F5C8C;

// .rodata 0x8048DE54-0x8048DED8: only fn_80447670.c and fn_80447830.cpp read it
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000\n"
        "\t.size unused_rodata,0x18\n"
        "\t.globl lbl_8048DE6C\n\t.type lbl_8048DE6C,@object\nlbl_8048DE6C:\n"
        "\t.4byte 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F99999A\n"
        "\t.4byte 0x3F4CCCCD, 0x40000000, 0x3F000000, 0x3F4CCCCD, 0x3F4CCCCD\n"
        "\t.4byte 0x3F800000, 0x3FA00000, 0x3F400000, 0x000007D0, 0x00000000\n"
        "\t.size lbl_8048DE6C,0x3C\n"
        "\t.globl lbl_8048DEA8\n\t.type lbl_8048DEA8,@object\nlbl_8048DEA8:\n"
        "\t.4byte 0x43300000, 0x80000000\n\t.size lbl_8048DEA8,8\n"
        "\t.globl lbl_8048DEB0\n\t.type lbl_8048DEB0,@object\nlbl_8048DEB0:\n"
        "\t.4byte 0x43300000, 0x00000000, 0x00000000, 0xBF800000, 0x3F800000\n"
        "\t.4byte 0x00000000, 0x3F800000, 0x3C8EFA35, 0x3F000000, 0x3FC00000\n"
        "\t.size lbl_8048DEB0,0x28\n\t.text");
