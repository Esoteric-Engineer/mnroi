// The physics core: the Havok worlds, their stepping and the actor's body (docs/physics.md rows 6-12).

inline int sn_return_decl(int a) { return a; }
template <class T> inline T sn_return_template(T a) { return a; }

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
    Vec4() __asm__("fn_80434988");
    Vec4(const void *v) __asm__("fn_804362D4");
    Vec4(const Vec4 &v) __asm__("fn_80436370");
    Vec4(float x, float y, float z, float w);
} __attribute__((aligned(8)));

struct Vec4Pair {
    Vec4 a;
    Vec4 b;
    Vec4Pair() __asm__("fn_8043E8A0");
};

struct Row {
    float x, y, z, w;
};

class Matrix
{
public:
    Row r[4];
    Matrix() __asm__("fn_8042D7B0");
} __attribute__((aligned(8)));

class Mat3
{
public:
    float m[12];
    Mat3() __asm__("fn_8043B9AC");
    void Set(const Vec4 &a, const Vec4 &b, const Vec4 &c) __asm__("fn_8043BAD8");
} __attribute__((aligned(8)));

class Quat
{
public:
    float x, y, z, w;
    Quat(const Mat3 &m) __asm__("fn_8043BBF8");
} __attribute__((aligned(8)));

struct HkBool {
    char v;
};

class Bounds
{
public:
    float min[4];
    float max[4];
    Bounds() __asm__("fn_8043BF2C");
} __attribute__((aligned(8)));

// A shape's mass properties
class Extent
{
public:
    float f0;
    float mass;
    char pad8[8];
    char center[0x10];  // +0x10
    char inertia[0x30]; // +0x20
    Extent();
} __attribute__((aligned(8)));

class Shape
{
public:
    char base[0x10];
    static void *operator new(unsigned size) __asm__("fn_802E7644");
};

class SphereShape : public Shape
{
public:
    SphereShape(float radius) __asm__("fn_802EFCD0");
};

class MultiSphereShape : public Shape
{
public:
    char d[0xC];
    MultiSphereShape(Vec4Pair *spheres, int count, float radius) __asm__("fn_802EEFC4");
};

class CapsuleShape : public Shape
{
public:
    char d[0x20];
    CapsuleShape(const Vec4 &a, const Vec4 &b, float radius) __asm__("fn_802E96EC");
};

class ListShape : public Shape
{
public:
    char d[0xC];
    ListShape(Shape **shapes, int count) __asm__("fn_802EDA7C");
};

class BoxShape : public Shape
{
public:
    char d[0x10];
    BoxShape(const Vec4 &half, float radius) __asm__("fn_802E7A1C");
};

struct VertexView {
    float *verts;
    int count;
    int stride;
};

class HullGeometry
{
public:
    char d[0x18];
    HullGeometry() __asm__("fn_8043E804");
} __attribute__((aligned(8)));

class PlaneArray
{
public:
    char d[0xC];
    PlaneArray() __asm__("fn_8043EEE8");
};

class ConvexShape : public Shape
{
public:
    char d[0x40];
    ConvexShape(const VertexView &view, const PlaneArray &planes, float radius) __asm__("fn_802EC4B0");
};

class MeshShape
{
public:
    char d[0x60];
    static void *operator new(unsigned size) __asm__("fn_8008A450");
    MeshShape() __asm__("fn_8008A540");
};

class MoppBuilder
{
public:
    char d[0x30];
    MoppBuilder() __asm__("fn_802EECEC");
} __attribute__((aligned(8)));

class MoppShape : public Shape
{
public:
    char d[4];
    MoppShape(MeshShape *mesh, void *code) __asm__("fn_802EEAA8");
};

template <class T> class Array
{
public:
    T *data;
    int size;
    int capacity;
};

class BodyInfo
{
public:
    int f0;
    Shape *shape;
    char pad8[8];
    float pos[4];       // +0x10
    char rot[0x10];     // +0x20
    char pad30[0x20];
    char inertia[0x30]; // +0x50
    char center[0x10];  // +0x80
    float mass;         // +0x90
    float velDrag;
    float rotDrag;
    float friction;
    float elasticity;
    char padA4[0xC];
    char motion;        // +0xB0
    char fB1;
    char fB2;
    char fB3;
    char padB4[0xC];
    BodyInfo() __asm__("fn_80319314");
} __attribute__((aligned(8)));

struct BodyBase {
    char d[0xC4];
};

class Body : public BodyBase
{
public:
    static void *operator new(unsigned size) __asm__("fn_803178E8");
    Body(BodyInfo &info) __asm__("fn_8031844C");
};

class Phantom
{
public:
    char d[0x130];
    static void *operator new(unsigned size) __asm__("fn_80321FE0");
    Phantom(Shape *shape, const void *transform, int filter) __asm__("fn_80322F78");
};

class CharacterBodyBase
{
public:
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual ~CharacterBodyBase(); // +0x28
};

class CharacterBody : public CharacterBodyBase
{
public:
    char d[0x20];
    virtual ~CharacterBody();
    CharacterBody(Body *body) __asm__("fn_8006CFE8");
};

// Cancels gravity on a body
class GravityAction
{
public:
    char d[0x30];
    static void *operator new(unsigned size) __asm__("fn_8043DD6C");
    GravityAction(Body *body, const Vec4 &force) __asm__("fn_8043E03C");
};

struct PhysicsPart {
    unsigned int flags;
    unsigned int stateFlags;
    Body *body;
    float mass;
    float offset;
    GravityAction *antiGravity;
    CharacterBody *character;
};

class ComponentBase;

struct Ent {
    unsigned char kind;
    unsigned char moveType;
    char pad2[0x2C - 2];
    unsigned int flags;  // +0x2C
    char pad30[0x40 - 0x30];
    int collideType;     // +0x40
    char pad44[0x50 - 0x44];
    Vector box[2];       // +0x50
    int f70;
    int f74;
    Row mtx[4];          // +0x78
    char padB8[4];
    char name[0x20];     // +0xBC
    char padDC[0x158 - 0xDC];
    ComponentBase *components; // +0x158
    char pad15C[0x178 - 0x15C];
    PhysicsPart physics; // +0x178
    char pad194[4];
    virtual void v08();
    virtual void v10();
    virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60();
    virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80(); virtual void v88();
    virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
    virtual Body *vB0();                       // +0xB0
    virtual void vB8(void *event, int second); // +0xB8
    virtual void vC0(void *event, int second); // +0xC0
};

struct Rig;

struct Capsule { // what an entity holds from +0x40 on
    int type;
    float radius;
    float proxRadius;
    float height;
};

struct Actor : Ent {
};

struct Prop : Ent {
    char pad1A0[0x2F0 - 0x1A0];
    Prop() __asm__("fn_800A1170");
};

struct Model : Ent {
    char pad1A0[0x1BC - 0x1A0];
    Rig *rig;         // +0x1BC
    char pad1C0[0x234 - 0x1C0];
    Rig *physicsRig;  // +0x234, a guess
};

struct Skeleton;

struct SkelPart { // 0x5C bytes
    void *def;
    Skeleton *skel;
    unsigned int firstVert;
    char padC[8];
    unsigned short stripCount; // +0x14
    unsigned short indexCount;
    int vertCount;
    char pad1C[0x40 - 0x1C];
    unsigned char region; // +0x40
    char pad41[7];
    unsigned char bone;   // +0x48
    char pad49[0x5C - 0x49];
};

struct Hull { // 0x18 bytes
    char pad0[0x10];
    unsigned int count; // +0x10
    int f14;
};

struct Skeleton {
    unsigned int flags;
    unsigned char partCount;
    unsigned char hullCount;
    char pad6[0x18 - 6];
    SkelPart *parts; // +0x18
    Hull hulls[4];   // +0x1C, the real length is unknown
    char pad7C[0x8C - 0x7C];
    char name[0x20]; // +0x8C
};

struct Rig {
    Skeleton *skel;
    char pad4[0x20 - 4];
    Vector box[2]; // +0x20
};

struct Scene {
    char pad0[0x120];
    int f120;
};

struct Chunk { // 0x1C0 bytes
    char pad0[0x118];
    Body *body; // +0x118
    char pad11C[0x1C0 - 0x11C];
};

struct ChunkOwner {
    char pad0[0xC];
    unsigned int count;
    char pad10[0x12C - 0x10];
    Chunk *chunks; // +0x12C
};

// A queued change to a body
struct PhysEvent {
    int type;
    Body *body;
    int handle;
    void *entry;
    int part;
    char pad14[0x20 - 0x14];
    float pos[4]; // +0x20
    float rot[4]; // +0x30
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    float value;  // +0x54
    int f58;
    char pad5C[4];
    PhysEvent() __asm__("fn_8043E204");
};

class Placement // a ray's hit record
{
public:
    int d[0x10];
    Placement();
} __attribute__((aligned(8)));

class ComponentBase
{
public:
    Ent *ent;
    ComponentBase *next;
    short f8;
    int type;
    virtual ~ComponentBase();
    virtual void Update();                                             // +0x10
    virtual void Event(int event);                                     // +0x18
    virtual void HitTest(void *query, int mask, int *out);             // +0x20
    virtual int Blast(void *center, void *a, float f, void *b);        // +0x28
    virtual void Impulse(void *v, int scale, void *at);                // +0x30
    virtual void v38(void *a, float b, float c);                       // +0x38
};

class Ragdoll : public ComponentBase
{
};

class CollideComponent : public ComponentBase
{
public:
    Body *body;         // +0x14
    unsigned char bone; // +0x18
    CollideComponent(SkelPart *part, Ent *e, int i) __asm__("fn_80067850");
};

class PlatformComponent : public ComponentBase
{
public:
    Body *body;         // +0x14
    unsigned char bone; // +0x18
    Prop *prop;         // +0x1C
    PlatformComponent(SkelPart *part, Ent *e, int i) __asm__("fn_80067CEC");
};

class HitRegions : public ComponentBase
{
public:
    Body *body;       // +0x14
    Skeleton *skel;
    unsigned int off; // +0x1C, a bit per region
    int material;     // +0x20, -1 for each part's own
    int frame;
    HitRegions(Skeleton *skel, Ent *e) __asm__("fn_80068150");
};

class ConstraintComponent : public ComponentBase
{
public:
    char d[0x300 - 0x14];
    ConstraintComponent(Skeleton *skel, Ent *e) __asm__("fn_8005AE38");
};

// PHYSICS_* property
struct Property {
    unsigned int id;
    union {
        int i;
        float f;
        float v[3];
    };
};

class Frame
{
public:
    char d[0x40];
    Frame();
} __attribute__((aligned(8)));

class VectorTriple // a ray
{
public:
    char d[0x40];
    VectorTriple(void *from, void *dir, float len);
} __attribute__((aligned(8)));

class ShapeDataPair
{
public:
    char a[0x10];
    char b[0x10];
    char pad20[0x10];
    ShapeDataPair();
} __attribute__((aligned(8)));

class ShapeData
{
public:
    char d[0x14];
    float fraction; // +0x14
    char pad18[8];
    ShapeData();
} __attribute__((aligned(8)));

class TransformShape : public Shape
{
public:
    char d[0x50];
    static void *operator new(unsigned size) __asm__("fn_802F0D2C");
    TransformShape(Shape *shape, const void *transform) __asm__("fn_802EFEF4");
};

struct ContactSet {
    char d[0x1E0];
};

class Controller
{
public:
    char pad0[8];
    unsigned char state;
    char pad9[0xE4 - 9];
    Ent *actor;          // +0xE4
    char padE8[0x190 - 0xE8];
    Body *body;          // +0x190
    Phantom *phantom;
    char pad198[0x1B0 - 0x198];
    ContactSet contacts; // +0x1B0
    char pad390[0x3AC - 0x390];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98();
    virtual void ContactAdded(void *event, int side, Ent *other); // +0xA0
    virtual void ContactRemoved(void *event, int side);           // +0xA8
    virtual void vB0(); virtual void vB8(); virtual void vC0(); virtual void vC8(); virtual void vD0();
    virtual void vD8(); virtual void vE0(); virtual void vE8(); virtual void vF0(); virtual void vF8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118(); virtual void v120();
    virtual void v128();
    virtual void v130(int kind, void *a, int b, float f, int c, int d, int e, int g);
};

typedef int (Controller::*ContactFn)(Ent *other, void *event, int side, int onShape);

struct StateEntry { // 0x54 bytes
    char pad0[0x28];
    ContactFn contact;
    char pad30[0x24];
};

class HkObject
{
public:
    virtual void s0();
    virtual void s1();
    virtual int GetType(); // +0x18
};

class Motion : public HkObject
{
};

class CollisionShape
{
public:
    virtual void v08();
    virtual void v10();
    virtual int GetType();
    virtual void GetBounds(const void *transform, float tolerance, Bounds &out); // +0x20
    virtual void v28();
    virtual HkBool CastRay(const ShapeDataPair &ray, ShapeData &hit);            // +0x30
    virtual void v38();
    virtual int GetCount();                                                      // +0x40
};

class ShapeListView : public CollisionShape
{
};

class ShapeChild : public CollisionShape
{
};

class RayQuery
{
public:
    char d[0x88];
    virtual void AddHit(Placement *hit); // +0x8
};

class HkReferenced
{
public:
    virtual ~HkReferenced();
};

struct ContactPoint {
    unsigned short id;
    char pad2[0x14 - 2];
    int f14;
};

struct Contact { // 0x30 bytes
    char pad0[0x10];
    Vector normal; // +0x10
    Body *body; // +0x20
    int f24;
    char pad28[8];
};

struct World;

class Collidable;

struct FilterPairs { // 0x28 bytes
    char d[0x28];
};

struct Filter {
    char pad0[0x18];
    char named[0x28];     // +0x18, a guess
    char layers[0x9C];    // +0x40, a guess
    FilterPairs off;      // +0xDC
    FilterPairs always;   // +0x104
};

class Flag
{
public:
    char v;
    Flag(int v);
};

// A value kept on a Havok object under a type
class PropertyValue
{
public:
    int d[2];
    PropertyValue(int v) __asm__("fn_8043D8A0");
    PropertyValue(void *p) __asm__("fn_8043D8E8");
};

struct ContactAddedEvent {
    void *collidable;
    int f4;
    int type;
    Body *body;
    void *point; // +0x10
};

struct ContactRemovedEvent {
    unsigned short id;
    char pad2[8 - 2];
    Body *first;
    int fC;
    Body *body;
};

struct ConstraintInstance;
struct ConstraintOwner;

class MemorySystem
{
public:
    int f0;
    MemorySystem() __asm__("fn_8043DEE4");
};

class Memory
{
public:
    char d[0x340];
    Memory() __asm__("fn_80076568");
};

class ThreadMemory
{
public:
    char d[0x3C];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void SetStack(char *stack, int size); // +0x38
};

extern char lbl_8052F060[];
extern float lbl_8066CC14 __attribute__((section(".sdata"))); // a convex shape's default radius
extern char lbl_804F40C8[]; // vtables
extern char lbl_804F4110[];
extern char lbl_804F4158[];
extern int lbl_8066C7D8 __attribute__((section(".sdata"))); // frame counter
extern Vector lbl_80544F00; // PHYSICS_VELOCITY and PHYSICS_ROTVEL
extern Vector lbl_80544F10;
extern Vector lbl_80547F30[]; // a hull's points, at most 0x200
extern float lbl_8066D5E8 __attribute__((section(".sbss"))); // PHYSICS_MASS, FRICTION, ELASTICITY, VELDRAG, ROTDRAG
extern float lbl_8066D5EC __attribute__((section(".sbss")));
extern float lbl_8066D5F0 __attribute__((section(".sbss")));
extern float lbl_8066D5F4 __attribute__((section(".sbss")));
extern float lbl_8066D5F8 __attribute__((section(".sbss")));
extern char lbl_80593BE8[]; // the game clock
extern int lbl_8066C660 __attribute__((section(".sbss")));
extern int lbl_8066D568 __attribute__((section(".sbss")));
extern float lbl_8066B830 __attribute__((section(".sdata")));
extern World *lbl_8066B834 __attribute__((section(".sdata")));
extern MemorySystem *lbl_8066B838 __attribute__((section(".sdata")));
extern Filter *lbl_8066B83C __attribute__((section(".sdata")));
extern World *lbl_8066B840 __attribute__((section(".sdata")));
extern Filter *lbl_8066B844 __attribute__((section(".sdata")));
extern float lbl_8066B848 __attribute__((section(".sdata")));
extern float lbl_8066B84C __attribute__((section(".sdata")));
extern StateEntry lbl_8066A160[38];
extern Vector lbl_80593DE0; // up
extern PhysEvent lbl_80544F20[0x80]; // the queue
extern unsigned int lbl_8066B850 __attribute__((section(".sdata")));
extern int lbl_8066B854 __attribute__((section(".sdata")));
extern int lbl_8066B858 __attribute__((section(".sdata")));
extern int lbl_8066B85C __attribute__((section(".sdata")));
extern int lbl_8066B860 __attribute__((section(".sdata")));
extern int lbl_8066B864 __attribute__((section(".sdata")));
extern char *lbl_8066B868 __attribute__((section(".sdata")));
extern int lbl_8066B86C __attribute__((section(".sdata")));

extern "C" {
typedef void ErrorCallback(const char *msg, void *arg);

char *strncpy(char *dst, const char *src, unsigned long n);
void *Mem_AllocVM(int size, const char *name, int line);
float Clock_GetGameDelta(void *clock);
float Clock_GetRealDelta(void *clock);
float Vector_Dot(void *a, void *b);
Controller *Actor_GetController(Ent *e);
int Controller_IsHolding(Controller *c);
int fn_800CE67C(Controller *c, float height, void *dir);
Body *fn_800B24AC(Ent &e);
void *fn_800B1750(Ent *e);

int fn_8003FD60(int a, int b);
int fn_8004B940(Ent *e, void *dir, float *height, float a, float b, float c, float d);
void fn_8006C4C4();
int fn_8006E100();
int fn_8006E250();
int fn_8006E334(World *world, Filter **filter);
void fn_800764BC();
void fn_80077380();
void fn_800773CC();
void fn_802E152C(Memory *memory, ErrorCallback *f, void *arg);
void fn_802E1708();
ThreadMemory *fn_802E29A8();
void *fn_80318EB4(Body *b);
void fn_80327EC4(World *world, float dt);
int fn_80433EE0(int *flag);
void fn_80434BA4(void *dst, void *src);
void fn_8043B878(void *object);

Actor *Controller_GetActor(Controller *c);
int Controller_IsAI(Controller *c);
Ent *gameThing_AsActor(Ent *e);
Ent *gameThing_AsModel(Ent *e);
int gameThing_HasModel(Ent *e);
int gameThing_IsActor(Ent *e);
int gameThing_IsProp(Ent *e);
float gameThing_GetHeight(Ent &e);
float Vector_NormalizeLen(Vector *v);
void Vector_Normalize(Vector *v);
void Vector_Cross(Vector *out, Vector *a, Vector *b);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void Vector_AddScaledTo(Vector *v, Vector *dir, float s);
double __ieee754_sqrt(double x);

void fn_80064428(Ent *e);
void fn_80064580(Ent &e, int a);
int fn_80064E64(Ent &e, Shape *shape, Extent *extent, int useProps, int fixed, Row *mtx, int still);
void fn_80065120(Ent &e);
void fn_800654E4(Ent &e);
void fn_80065AF8(Ent &e, int on, int force);
void fn_80065CB0(Ent &e, Vector *v);
void fn_80065D60(Ent &e, Vector *v);
void fn_80065E54(Ent &e, void *pos);
void fn_8006645C(Ent &e, int on);
void fn_80066794(Ent &e, int on);
int fn_80067050(Ent &e, Vector *v);

void *memset(void *dst, int c, unsigned long n);
void Controller_SetHeld(Controller *self, int handle, int b, int notify);
void Matrix_Identity(Matrix *m);
void Vector_AddTo(Vector *v, Vector *a);
void Vector_Set(Vector *v, float x, float y, float z);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
void Vector_SubFrom(Vector *v, Vector *a);
Ent *gameThing_AsPlayerChar(Ent *e);
void *gameThing_AsProjectile(Ent *e);
Prop *gameThing_AsProp(Ent *e);
int gameThing_GetHandle(Ent &e);
int gameThing_IsPlayerChar(Ent *e);
int gameThing_IsProjectile(Ent *e);
int gameThing_IsSensor(Ent *e);
Ent *gameThing_SpawnAt(void *tmpl, void *world, void *sector, Row *mtx, int owner);

void fn_8003FE44(Ent &e, int a, int b);
void fn_8004125C(int on, Ent *a, Ent *b);
void fn_80041528(int handle);
int fn_800419AC();
int fn_80041F00(int handle);
void fn_80069394(Ent &e, void *v, int scale, void *at);
Shape *fn_800698C4(Vector *box, Vector *rigBox, float *offset);
Shape *fn_80069B10(Capsule *collide);
Shape *fn_8006A240(Rig *rig);
Shape *fn_8006A470(Skeleton *skel, int fixed, int a);
int fn_8006B7DC(Body *b);
void fn_8006B8D8(Body *b);
void fn_8006B960(GravityAction *a);
void fn_8006B9D8(GravityAction *a);
void fn_8006BE88(Body *b, int a, int c);
int fn_8006C240(Body *b);
void fn_8006C304(PhysEvent *ev);
void fn_8006D388(CharacterBody *c, float friction);
void fn_8006FE10(Filter *filter, Body *a, Body *b);
void fn_8006FE5C(Filter *filter, Body *a, Body *b);
int fn_8006FEA8(Filter *filter, Body *a, Body *b);
Ragdoll *fn_800707CC(Ent *e);
void fn_8007608C(Ent *e);
int fn_80085D0C(Ent *e);
int fn_80085EBC(Ent *e);
void fn_80089C38(void *p);
int fn_8009AAC8(Ent *model);
void fn_8009ADAC(Ent *model, void *instance);
void *fn_8009B108(Ent *model);
int fn_800A0D74(void *projectile);
int fn_800A0DA4(void *projectile);
int fn_800A3FD4(Prop *p);
int fn_800A4100(Prop *p);
int fn_800A4438(Prop *p);
void fn_800A4714(Prop *p, int handle);
int fn_800B0DDC(Ent *e);
int fn_800B1018(Ent &e);
int fn_800B1344(Ent &e);
Prop *fn_800B1540(Ent *e);
Row *fn_800B1668(Ent &e);
void *fn_800B1A98(Ent &e);
void *fn_800B1CC8(Ent &e);
int fn_800B1D78(Ent &e);
int fn_800B1DB4(Ent &e);
void fn_800B1F80(Ent &e);
int fn_800B2054(Ent &e);
int fn_800B20E4(Ent &e);
int fn_800B2174(Ent &e);
int fn_800B2204(Ent &e);
int fn_800B2264(Ent &e);
int fn_800B2294(Ent &e);
int fn_800B2324(Ent &e);
int fn_800B238C(Ent &e);
int fn_800B23BC(Ent &e);
int fn_800B241C(Ent &e);
void *fn_801A1AF8(void *model);
void fn_801A5E3C(Rig *rig, int a);
void fn_801A6788(Rig *rig, int a, int b);
void fn_802EA5E0(Shape *shape, float margin);
void *fn_80317958(BodyBase &b);
HkBool fn_80317960(BodyBase &b);
void fn_80317C60(BodyBase &b);
void fn_80317CEC(BodyBase &b);
Vec4 &fn_80318E90(Body *b);
void *fn_80318EA8(Body *b);
void *fn_80318EC0(Body *b);
void fn_80318ECC(Body *b, const Vec4 &v);
void fn_80318F1C(Body *b, const Vec4 &v, const Vec4 &at);
void fn_80318F74(Body *b, const Vec4 &v);
int fn_8031903C(Body *b);
void fn_80319074(Body *b, const Vec4 &v);
void fn_803190C4(Body *b, const Vec4 &v);
void fn_80319120(Body *b, int type, int a, int c);
Motion *fn_80319184(Body *b);
void fn_80319204(Body *b, const Vec4 &v);
void fn_80319250(Body *b, const Quat &q);
void fn_8037BA8C(void *q, const Mat3 &m);
HkBool fn_8037BCEC(const Quat &q);
Scene *fn_80430050(void *p);
int fn_80432B20(int scene);
void *fn_80434ED0(void *shape);
CollisionShape *fn_80435340(void *collidable);
bool fn_80436294(const HkBool &b);
void fn_804363F0(void *dst, const Vec4 &v);
void fn_80436454(Vec4 *v, float s);
void fn_804364BC(void *v, float s, const Vec4 &dir);
void fn_80436878(void *dst, void *src);
int fn_80436964();
void fn_8043B284(Rig *rig, int a);
Vec4 &fn_8043B4A4();
void fn_8043BB40(void *dst, void *src);
const Vec4 &fn_8043BEB8(void *transform, int axis);
int fn_8043C074(Body *b);
int fn_8043C1EC(Body *b);
void fn_8043CEE4(void *out, void *v);
void fn_8043D424(void *dst, const Quat &q);
float fn_8043D570(void *found);
int fn_8043D59C(PhysicsPart *p);
int fn_8043D5CC(PhysicsPart *p);
int fn_8043D5FC(PhysicsPart *p);
int fn_8043D62C(PhysicsPart *p);
void fn_8043D65C(Skeleton *skel);
void fn_8043D750(Rig *rig, int a);
void fn_8043D780(Rig *rig, int a, int b);
int fn_8043D858(void *collidable);
float fn_8043D930(void *material);
void fn_8043D988(void *material, float friction);
void fn_8043E4D4(Body *b);
int fn_8043E664(SkelPart *part);
int fn_8043E690(SkelPart *part);
float *fn_8043EB4C(SkelPart *part, unsigned int i);
void *fn_8006A05C(Vector *points, unsigned short count);
Shape *fn_8006B738(void *e, int a);
void fn_8006D494(ContactSet *set, void *event, int side, int onShape);
void fn_8006D648(ContactSet *set, unsigned short id, int a);
void *fn_8007766C(char *name, int create, int flag, unsigned short cap);
void fn_800774FC(Shape *shape, char *name, const char *part, int a, unsigned short b, int c, float f, Extent *extent, int cap);
void *fn_80077BC0(void *entry, const char *part, int a, unsigned short b);
void fn_80078068(void *found, Extent *extent, float mass);
int fn_8008582C(Ent *actor);
Controller *fn_80085928(Ent *e);
void fn_80099F7C(void *model, int a, int b);
Rig *fn_8009AD80(Ent &e);
void *fn_800B1724(Ent &e);
int fn_800B2024(Ent *e);
int fn_800B2144(Ent &e);
float fn_800B24D8(Ent &e);
float fn_800B2670(Ent &e);
int fn_800C4D70(Controller *self, int a, float f, int b);
unsigned int fn_800CC6AC(Controller *self);
Collidable *fn_8032A228(BodyBase &b);
void fn_80383F14(Shape *shape, float mass, Extent *extent);
void fn_80385F34(float mass, Extent *extent);
float *fn_8042FB28(Vector *v);
void fn_80433FFC(Vector *v);
void fn_80435300(Vec4 *v, float x, float y, float z, float w);
void fn_80435530(Vector *v, float s);
void fn_8043632C(void *dst, const Vec4 &src);
void fn_804363B8(void *v);
float fn_804365A0(void *v);
Ent *fn_80436900(void *body);
float *fn_80438360(float *v, int i);
const void *fn_8043BF04();
void fn_8043BF78(void *p, int v);
void fn_8043C0C8(Body *b);
void fn_8043C18C(Body *b, int second);
void fn_8043C5F4(void *motion, int type);
void fn_8043D2EC(void *m, float x, float y, float z);
Shape *fn_8043D544(void *found);
char *fn_8043D700(void *rig);
int fn_8043E148(ContactSet *set, unsigned short i);
Contact *fn_8043E190(ContactSet *set, unsigned short i);
void fn_8043E254(Body *b, Ent *e);
HkObject *fn_8043E34C(void *event, int side);
Ent *fn_8043E3EC(void *event, int side);
Ent *fn_8043E450(void *event, int side);
void fn_8043EC70(void *p, int v);
void fn_8043EC9C(void *p, int v);
void fn_8043ECC8(void *p, int v);
void fn_8043ECF4(Array<Shape *> *a, int inChrg);
void fn_8043ED44(Array<Shape *> *a);
void fn_8043ED84(Array<Shape *> *a, int count);
void fn_8043EE0C(Array<Shape *> *a, Shape *const &shape);
Shape **fn_8043EE90(Array<Shape *> *a);
int fn_8043EEBC(Array<Shape *> *a);

char *strlwr(char *s);
char *strstr(const char *s, const char *sub);
int strcmp(const char *a, const char *b);
void fn_8004D224(Body *b);
int fn_8005B1B0(ComponentBase *self);
unsigned char fn_8006883C(register HitRegions *self, SkelPart *part);
void fn_800685F0(register HitRegions *self);
int fn_80068B9C(register HitRegions *self, void *from, void *dir, float len, Placement *out);
Shape *fn_8006A294(Skeleton *skel, Vector *scale);
Shape *fn_8006AF90(SkelPart *part, int center, Vector *scale);
Shape *fn_8006B278(Skeleton *skel, int named, Vector *scale, int thin, unsigned char kind);
Skeleton *fn_8006B4DC(register Model &m);
void fn_8006B5AC(register Model &m, Skeleton *skel, int all);
void fn_8006CF6C(Filter *filter, Body *from, Body *to);
int fn_8006E758(unsigned short *tri, Row *verts);
void fn_80089D28(MeshShape *mesh, Row *verts, int vertCount, unsigned short *indices, int indexCount);
int fn_800B244C(Ent &e);
void fn_800B2548(Ent &e, int on);
Skeleton *fn_801A0814(const char *name, unsigned int flags);
Skeleton *fn_801A0F54(const char *name);
void fn_801A15C0(Skeleton *skel);
void fn_801A16BC(Skeleton *skel);
void fn_801A34E4(Skeleton *skel);
void fn_801A646C(Rig *rig, int a);
void fn_80222B64(Skeleton *skel);
int fn_80236184(void *def);
int fn_802365D8(void *def);
void fn_802EED58(MoppBuilder *self, float tolerance);
void *fn_802EEDA4(MeshShape *mesh, MoppBuilder *builder);
float fn_80319024(Body *b);
float fn_80319030(Body *b);
void fn_8036D68C(VertexView *points, HullGeometry *out, PlaneArray *planes, int a);
int fn_80385DC4(HullGeometry *hull, float mass, Extent *extent);
int fn_804329E0(void *level);
int fn_8043C3C0(SkelPart *part);
void fn_8043CE8C(Row *out, Row *a, Vector *b);
int fn_8043D694(Skeleton *skel);
Skeleton *fn_8043D6CC(Rig *rig);
float fn_8043D95C(void *material);
int fn_8043E604(SkelPart *part);
unsigned short *fn_8043E6C0(SkelPart *part);
unsigned short *fn_8043E700(SkelPart *part);
int fn_8043E740(SkelPart *part);
int fn_8043E770(SkelPart *part);
void fn_8043E7A0(HullGeometry *self, int inChrg);
void fn_8043E850(PlaneArray *self, int inChrg);
void fn_8043E8EC(MoppBuilder *self, int inChrg);
void *fn_8043EBB4(Hull *hull, Skeleton *skel, int i);
float *fn_8043EF28(HullGeometry *self, int i);
int fn_8043EF64(HullGeometry *self);
int fn_8043EF90(Row *key, Row *verts, unsigned int count);
Shape **fn_8043F058(Array<Shape *> *a, int i);
void *Mem_Alloc(int size, const char *name, int line, int flags);
void *Mem_AllocEx(int size, const char *name, int line, int flags, int align, int a);
void Mem_Free(void *p);
void *Mem_Realloc(void *p, unsigned int size, const char *name, int flags);
void Path_SetExt(char *path, const char *ext);
void Vector_Copy(void *dst, void *src);
void Vector_ToPoint4(Row *out, void *in);
void fn_8006E990(Array<Shape *> *a, int count);
void fn_8006EBFC(Body *b, void *m, float f, float dt);
int fn_8006FF78(HitRegions *self, int region);
void fn_8006FFB8(HitRegions *self);
void fn_800725D4(ComponentBase *self, void *v, int a);
Shape *fn_80077704(char *name, char *part, unsigned char kind, unsigned short sub, float *out, Extent *extent, float f);
void fn_80077A2C(void *entry, Shape *shape, char *name, unsigned char kind, unsigned short sub, float f, Extent *extent);
Shape *fn_80077ADC(void *entry, char *name, unsigned char kind, unsigned short sub, float *out, Extent *extent, float f);
int fn_800B1198(Ent *e);
int fn_800B2114(Ent *e);
void fn_801A479C(Rig *rig, Row *world, int force);
void fn_801A4B08(Rig *rig, int bone, Row *out);
char *fn_8023670C(void *def);
int fn_80236760(void *def);
int fn_80236804(void *def);
unsigned int fn_802E7694(void *shape);
void fn_802E769C(Shape *shape, int data);
CollisionShape *fn_802EDA54(ShapeListView *list, int i);
void fn_802F0D94(ShapeChild *shape, Frame *frame);
void fn_8037E388(void *out, void *transform, const Vec4 &v);
void fn_80433FC0(float *dst, float *src);
void *fn_80434D88(void *ray);
float fn_80434E0C(Placement *hit);
ComponentBase *fn_8043684C(ComponentBase *c);
void *fn_804370E8(void *ray);
float fn_8043713C(void *ray);
void fn_80437210(Placement *hit, void *collidable, VectorTriple *ray, ShapeData *data, int region, int material);
void *fn_80437378(RayQuery *query);
float fn_80438D68(VectorTriple *ray);
float fn_8043B3B0(void *clock);
Row *fn_8043B80C(Rig *rig, int bone);
void fn_8043BFBC(ComponentBase *self);
void fn_8043BFF0(ComponentBase *self, int inChrg);
Ent *fn_8043C048(ComponentBase *self);
void fn_8043D464(Frame *frame, const Vec4 &v);
void fn_8043D4A8(Frame *frame, Mat3 *m);
void fn_8043DFDC(ComponentBase *self, Ent *e);
int fn_8043E010(ComponentBase *self);
void *fn_8043E540(VectorTriple *ray);
void *fn_8043E568(VectorTriple *ray);
int fn_8043E594(Placement *hit);
void fn_8043E5DC(Placement *hit, int region);

void fn_80064540(Body *b);
void fn_8004D290(Body *b);
void fn_8006B99C(GravityAction *a);
Ent *fn_8006BD78(Body *b);
void fn_8006BF30(Body *b, int a, int c);
void fn_8006C2A8(int type, Body *b);
void fn_8006C3F0(int type, Body *b);
void fn_8006CF00(Filter *filter, Body *b);
int fn_80070104(Filter *filter, Ent *a, Ent *b);
void fn_80076194(FilterPairs *pairs, Body *b);
void fn_800762D0(FilterPairs *pairs, Body *from, Body *to);
HkBool fn_8007852C(void *named, void *a, void *b);
void fn_80078710(void *named, Body *b);
void fn_800787C0(void *named, Body *from, Body *to);
int fn_8008A624(void *mesh, int key, unsigned short *out);
int fn_8009ABC0(Ent *model);
void fn_800A22CC(Prop *p, unsigned char part, int a, int b, int c, int d);
Ent *gameThing_FromHandle(int handle);
void gameThing_Disable(Ent *e, int on);
ConstraintOwner *fn_80310908(ConstraintInstance *c);
World *fn_80323F28(ConstraintOwner *owner);
HkBool fn_80317970(BodyBase &b);
void fn_80324D5C(World *world, int a, int b);
void fn_803256E4(World *world, Body *b, int a, int c);
HkBool fn_8032667C(World *world, Body *b);
void fn_80326E10(World *world, GravityAction *a);
HkBool fn_80329A2C(World *world, ConstraintInstance *c);
void fn_80329AA0(World *world, GravityAction *a);
World *fn_8032A0F8(Body *b);
PropertyValue fn_8032A24C(Body *b, int type);
HkBool fn_8032A2B8(Body *b, int type);
void fn_8032A318(Body *b, int type, PropertyValue v);
HkBool fn_803803E0(void *layers, void *a, void *b);
HkBool fn_80380E38(FilterPairs *pairs, void *a, void *b);
void *fn_804366AC(void *point);
void *fn_80436754(void *collidable);
void *fn_804367A8(void *collidable);
int fn_804367D8(void *collidable);
int fn_80436820(const PropertyValue &v);
int fn_8043D82C(void *collidable);
int fn_8043DDF8(GravityAction *a);
void *fn_8043E3AC(void *event, int side);

int fn_80062EF8(register Controller *self, void *event, int side, Ent *other);
int fn_80062F34(register Controller *self, void *event, int side, Ent *other);

int fn_80061678()
{
    if (lbl_8066B860)
        return 0;
    lbl_8066B860 = 1;
    fn_80077380();
    lbl_8066B838 = new MemorySystem;
    lbl_8066B868 = (char *)Mem_AllocVM(0x40000, "Havok:Stack", 0x11A);
    return 1;
}

int fn_80061700()
{
    return lbl_8066B864;
}

void fn_80061728(const char *msg, void *arg)
{
    char buf[0x80];
    strncpy(buf, msg, 0x80);
    buf[0x7F] = 0;
}

void fn_80061778()
{
    fn_800764BC();
}

int fn_800617A8()
{
    lbl_8066C660 = 1;
    fn_802E152C(new Memory, fn_80061728, 0);
    lbl_8066C660 = 0;
    fn_802E29A8()->SetStack(lbl_8066B868, 0x40000);
    return 1;
}

int fn_8006185C(int a)
{
    lbl_8066B864 = 1;
    if (fn_80433EE0(&lbl_8066D568))
        return 1;
    if (!fn_8006E100())
        return 0;
    if (!fn_8006E334(lbl_8066B834, &lbl_8066B83C))
        return 0;
    if (!fn_8006E250())
        return 0;
    if (!fn_8006E334(lbl_8066B840, &lbl_8066B844))
        return 0;
    lbl_8066B848 = 0.0f;
    lbl_8066B84C = 0.0f;
    return 1;
}

void fn_80061940()
{
    fn_8006C4C4();
    fn_8043B878(lbl_8066B834);
    lbl_8066B834 = 0;
    fn_8043B878(lbl_8066B83C);
    lbl_8066B83C = 0;
    fn_8043B878(lbl_8066B840);
    lbl_8066B840 = 0;
    fn_8043B878(lbl_8066B844);
    lbl_8066B844 = 0;
    fn_800773CC();
    fn_802E1708();
    lbl_8066B864 = 0;
}

void fn_800619C0()
{
    fn_80327EC4(lbl_8066B834, 0.01f);
    fn_80327EC4(lbl_8066B840, 0.01f);
    fn_8006C4C4();
}

void fn_80061A10()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    fn_8006C4C4();
    lbl_8066B848 += Clock_GetGameDelta(lbl_80593BE8);
    if (fn_8003FD60(0, 1))
        lbl_8066B848 = 0.0f;
    do {
        if (lbl_8066B848 < 0.004f)
            break;
        lbl_8066B854 = 1;
        float dt = lbl_8066B830 < lbl_8066B848 ? lbl_8066B830 : lbl_8066B848;
        fn_80327EC4(lbl_8066B834, dt);
        lbl_8066B854 = 0;
        fn_8006C4C4();
        lbl_8066B848 -= dt;
    } while (lbl_8066B848 >= lbl_8066B830);
}

void fn_80061B44()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    lbl_8066B854 = 1;
    lbl_8066B84C += Clock_GetRealDelta(lbl_80593BE8);
    do {
        if (lbl_8066B84C < 0.004f)
            break;
        float dt = lbl_8066B830 < lbl_8066B84C ? lbl_8066B830 : lbl_8066B84C;
        fn_80327EC4(lbl_8066B840, dt);
        lbl_8066B84C -= dt;
    } while (lbl_8066B84C >= lbl_8066B830);
    lbl_8066B854 = 0;
}

int fn_80061C48(Ent *e, void *dir)
{
    float height;
    if (!fn_8004B940(e, dir, &height, 1.75f, 1.5f, 0.5f, 0.3f))
        return 0;
    if (!fn_800CE67C(Actor_GetController(e), height, dir))
        return 0;
    return 1;
}

void fn_80061CFC(Ent *e)
{
    Controller *c = Actor_GetController(e);
    if (Controller_IsHolding(c))
        return;
    Body *body = fn_800B24AC(*e);
    if (!body)
        return;
    Vector vel;
    fn_80434BA4(&vel, fn_80318EB4(body));
    if (Vector_Dot(&vel, fn_800B1750(e)) > -2.5f && fn_80061C48(e, fn_800B1750(e)))
        return;
}

void fn_80061DF4(register Controller *self)
{
    Controller_GetActor(self)->physics.mass = 50.0f;
    BodyInfo info;
    fn_8043C5F4(&info.motion, 5);
    info.friction = 0.0f;
    info.elasticity = 0.0f;
    fn_8043632C(info.pos, Vec4(fn_800B1724(*Controller_GetActor(self))));
    *fn_80438360(info.pos, 2) += 0.2f;
    info.mass = fn_800B24D8(*Controller_GetActor(self));
    fn_804363B8(info.center);
    fn_8043D2EC(info.inertia, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
    fn_8043EC70(&info.fB1, 1);
    fn_8043EC9C(&info.fB3, 5);
    fn_8043ECC8(&info.fB2, 2);
    Shape *shape = 0;
    Extent extent;
    void *entry = fn_8007766C(fn_8043D700(fn_8009AD80(*Controller_GetActor(self))), 0, 0, 0x40);
    if (entry) {
        void *found = fn_80077BC0(entry, "", 0, 0);
        if (found) {
            shape = fn_8043D544(found);
            fn_80078068(found, &extent, fn_800B24D8(*Controller_GetActor(self)));
        }
    }
    if (!shape) {
        switch (Controller_GetActor(self)->collideType) {
        case 1: {
            float radius = fn_800B2670(*Controller_GetActor(self));
            shape = new SphereShape(radius);
            break;
        }
        case 7:
            shape = fn_8006B738(Controller_GetActor(self), 0);
            break;
        default: {
            float radius = fn_800B2670(*Controller_GetActor(self));
            float height = gameThing_GetHeight(*Controller_GetActor(self));
            float foot = 0.2f;
            float step = 0.4f;
            float lower = foot + step;
            if (height < lower) {
            }
            float gap = height - lower - radius - radius;
            if (gap < 0.0f)
                height = lower + radius + radius;
            Array<Shape *> shapes;
            fn_8043ED44(&shapes);
            fn_8043ED84(&shapes, 3);
            Vec4Pair spheres[1];
            fn_80435300(&spheres[0].a, 0.0f, 0.0f, foot, 0.0f);
            fn_80435300(&spheres[0].b, 0.0f, 0.0f, -0.05f, 0.0f);
            Shape *ball = new MultiSphereShape(spheres, 1, 0.1f);
            fn_8043EE0C(&shapes, ball);
            Shape *cone = 0;
            {
                const int count = 9;
                Vector points[count];
                float diagonal = (float)__ieee754_sqrt(2.0f * radius * radius) * 0.5f;
                points[0] = Vector(0.0f, 0.0f, foot, 1.0f);
                points[1] = Vector(radius, 0.0f, lower, 1.0f);
                points[5] = Vector(diagonal, diagonal, lower, 1.0f);
                points[3] = Vector(0.0f, radius, lower, 1.0f);
                points[6] = Vector(-diagonal, diagonal, lower, 1.0f);
                points[2] = Vector(-radius, 0.0f, lower, 1.0f);
                points[8] = Vector(-diagonal, -diagonal, lower, 1.0f);
                points[4] = Vector(0.0f, -radius, lower, 1.0f);
                points[7] = Vector(diagonal, -diagonal, lower, 1.0f);
                cone = (Shape *)fn_8006A05C(points, count);
            }
            fn_8043EE0C(&shapes, cone);
            Vec4 top(0.0f, 0.0f, height - radius, 0.0f);
            Vec4 bottom(0.0f, 0.0f, lower + radius, 0.0f);
            Shape *capsule = new CapsuleShape(bottom, top, radius);
            fn_8043EE0C(&shapes, capsule);
            shape = new ListShape(fn_8043EE90(&shapes), fn_8043EEBC(&shapes));
            fn_8043B878(capsule);
            fn_8043B878(ball);
            fn_8043B878(cone);
            fn_8043ECF4(&shapes, 2);
        }
        }
        sizeof(sn_return_template(1));
        fn_80383F14(shape, 1.0f, &extent);
        fn_800774FC(shape, fn_8043D700(fn_8009AD80(*Controller_GetActor(self))), "", 0, 0, 0, 0.0f, &extent, 0x40);
        fn_80385F34(fn_800B24D8(*Controller_GetActor(self)), &extent);
    }
    fn_8043632C(info.center, *(Vec4 *)extent.center);
    info.shape = shape;
    self->body = new Body(info);
    int filter = Controller_IsAI(self) ? 0x404 : 0x84;
    self->phantom = new Phantom(shape, fn_8043BF04(), filter);
    fn_8043BF78(fn_8032A228(*self->body), filter);
    fn_8043C0C8(self->body);
    fn_8043E254(self->body, Controller_GetActor(self));
    Controller_GetActor(self)->physics.character = new CharacterBody(self->body);
    Controller_GetActor(self)->physics.body = self->body;
    if (!(Controller_GetActor(self)->physics.flags & 0x2000))
        fn_8043C18C(self->body, 0);
    fn_800654E4(*Controller_GetActor(self));
    if (!fn_800B2144(*Controller_GetActor(self)))
        fn_80065AF8(*Controller_GetActor(self), 0, 0);
    Controller_GetActor(self)->physics.flags |= 0x80000000;
}

__asm__(".section .rodata\n\t.float -0.11\n\t.float -0.11\n\t.text");

void fn_800629B4(register Controller *self)
{
    return;
}

inline void sn_label_629D8() { clear:; }

void fn_800629D8(register Ent *self, void *event, int side)
{
    if (fn_80085928(self))
        fn_80085928(self)->ContactAdded(event, side, fn_8043E450(event, side));
}

void fn_80062A84(register Ent *self, void *event, int side)
{
    if (fn_80085928(self))
        fn_80085928(self)->ContactRemoved(event, side);
}

int fn_80062B1C(Actor *e, void *event, int side)
{
    HkObject *shape = fn_8043E34C(event, side == 0);
    return shape->GetType() == 9 || shape->GetType() == 0x11;
}

void fn_80062C14(register Controller *self, void *event, int side, Ent *other)
{
    if (other && gameThing_HasModel(other))
        fn_80099F7C(gameThing_AsModel(other), 0, 1);
    int onShape = fn_80062B1C(Controller_GetActor(self), event, side);
    if (lbl_8066A160[self->state].contact) {
        if ((self->*lbl_8066A160[self->state].contact)(other, event, side, onShape))
            return;
    }
    int handled;
    if (onShape)
        handled = fn_80062F34(self, event, side, other);
    else
        handled = fn_80062EF8(self, event, side, other);
    if (!handled)
        fn_8006D494(&self->contacts, event, side, onShape);
}

void fn_80062E44(register Controller *self, ContactPoint *event, int side)
{
    Ent *other = fn_8043E3EC(event, side);
    if (other && gameThing_HasModel(other))
        fn_80099F7C(gameThing_AsModel(other), 1, 1);
    fn_8006D648(&self->contacts, event->id, event->f14);
}

int fn_80062EF8(register Controller *self, void *event, int side, Ent *other)
{
    return 0;
}

int fn_80062F34(register Controller *self, void *event, int side, Ent *other)
{
    switch (fn_800CC6AC(self)) {
    case 5:
    case 7:
        if (other) {
            if (gameThing_IsProp(other)) {
            } else if (gameThing_IsActor(other) && fn_8008582C(gameThing_AsActor(other))) {
                Vector vel;
                fn_80067050(*self->actor, &vel);
                if (fn_8042FB28(&vel)[2] < 0.0f)
                    Actor_GetController(gameThing_AsActor(other))->v130(0x69, fn_800B1724(*Controller_GetActor(self)), 1, 1.0f, 0, 0, 0, 0);
            }
        }
        if (!other || fn_800B2024(other))
            return fn_800C4D70(self, 0, 0.0f, 0);
        break;
    case 3:
    case 4:
        break;
    default:
        return 0;
    }
    return 0;
}

int fn_80063128(register Controller *self, Contact *contact)
{
    Ent &e = *fn_80436900(contact->body);
    if (&e && gameThing_IsProp(&e)) {
    }
    if ((fn_800CC6AC(self) == 3 || fn_800CC6AC(self) == 4) && !contact->f24) {
        Vector vel;
        fn_80067050(*Controller_GetActor(self), &vel);
        float speed = Vector_NormalizeLen(&vel);
        float into = -Vector_Dot(&vel, &contact->normal);
        if (into >= 0.0f) {
            Vector side;
            Vector_Cross(&side, &contact->normal, &lbl_80593DE0);
            if (Vector_Dot(&vel, &side) < 0.0f)
                fn_80433FFC(&side);
            Vector dir;
            Vector_AddScaled(&dir, &vel, &contact->normal, into);
            Vector_AddScaledTo(&dir, &side, into);
            Vector_Normalize(&dir);
            if (into > 0.95f)
                speed *= 1.0f - (into - 0.95f) / (1.0f - 0.95f);
            fn_80435530(&dir, speed);
            fn_80065CB0(*Controller_GetActor(self), &dir);
        }
    }
    return 0;
}

void fn_8006337C(register Controller *self)
{
    if (fn_804365A0(fn_80318EB4(fn_800B24AC(*Controller_GetActor(self)))) < 0.3f)
        return;
    Contact *contact;
    for (unsigned short i = 0; i < 10; i++) {
        if (!fn_8043E148(&self->contacts, i))
            continue;
        contact = fn_8043E190(&self->contacts, i);
        if (fn_80063128(self, contact))
            break;
    }
}

__asm__(".section .rodata\n\t.float -0.11\n\t.text");

int fn_8006348C(register Controller *self, int a)
{
    return 1;
}

PhysicsPart *fn_800634C0(register PhysicsPart *self)
{
    self->flags = 0;
    self->stateFlags = 0;
    memset(&lbl_80544F00, 0, 0x10);
    memset(&lbl_80544F10, 0, 0x10);
    lbl_8066D5E8 = 0.0f;
    self->mass = 0.0f;
    self->offset = 0.0f;
    lbl_8066D5F0 = 0.2f;
    lbl_8066D5EC = 0.5f;
    lbl_8066D5F4 = 0.0f;
    lbl_8066D5F8 = 0.0f;
    self->antiGravity = 0;
    self->character = 0;
    self->body = 0;
    return self;
}

void fn_8006359C(Ent *e, Shape *shape, float offset, Extent *extent, int fixed)
{
    if (gameThing_IsActor(e))
        lbl_8066D5EC = 0.0f;
    BodyInfo info;
    info.shape = shape;
    if (fixed) {
        fn_8043C5F4(&info.motion, 7);
    } else {
        if (fn_800B1DB4(*e)) {
            fn_8043C5F4(&info.motion, 6);
        } else {
            if (fn_800B2294(*e))
                fn_8043C5F4(&info.motion, 5);
            else
                fn_8043C5F4(&info.motion, 4);
            info.mass = extent->mass;
            fn_8043632C(info.center, *(Vec4 *)extent->center);
            if (fn_800B2174(*e) || e->collideType == 6)
                fn_8043D2EC(info.inertia, 3.4028235e38f, 3.4028235e38f, 3.4028235e38f);
            else
                fn_8043BB40(info.inertia, extent->inertia);
            info.velDrag = lbl_8066D5F4;
            info.rotDrag = lbl_8066D5F8;
        }
        info.friction = lbl_8066D5EC;
        info.elasticity = lbl_8066D5F0 > 0.0f ? lbl_8066D5F0 : 0.0f;
    }
    fn_8043632C(info.pos, Vec4(fn_800B1724(*e)));
    if (gameThing_HasModel(e) && fn_8009AAC8(gameThing_AsModel(e)))
        fn_804363F0(info.pos, Vec4(fn_8009B108(gameThing_AsModel(e))));
    Mat3 rot;
    rot.Set(Vec4(&e->mtx[0]), Vec4(&e->mtx[1]), Vec4(&e->mtx[2]));
    fn_8037BA8C(info.rot, rot);
    if (offset != 0.0f) {
        Vec4 axis(&e->mtx[2]);
        fn_804364BC(info.pos, offset, axis);
    }
    e->physics.body = new Body(info);
    e->physics.offset = -offset;
    if (e->collideType == 7) {
        Vector *box = e->box;
        Bounds bounds;
        fn_80435340(fn_8032A228(*fn_800B24AC(*e)))->GetBounds(fn_8043BF04(), 0.0f, bounds);
        fn_80434BA4(&box[0], bounds.min);
        fn_80434BA4(&box[1], bounds.max);
        Vector margin;
        Vector_Set(&margin, 0.05f, 0.05f, 0.05f);
        Vector_AddTo(&box[0], &margin);
        Vector_SubFrom(&box[1], &margin);
    }
}

void fn_80063A5C(Ent *e, int inactive, int fixed, int still)
{
    Body *body = fn_800B24AC(*e);
    fn_8043E254(body, e);
    if (fn_800B1DB4(*e))
        fn_8007608C(e);
    fn_80065120(*e);
    if (!inactive) {
        fn_80064580(*e, still);
        if (!fixed && fn_8031903C(body) != 6 && !(e->physics.flags & 1))
            fn_80065AF8(*e, 0, 0);
    }
    if (!fixed && fn_8031903C(body) != 6) {
        if (lbl_80544F00.x != 0.0f || lbl_80544F00.y != 0.0f || lbl_80544F00.z != 0.0f) {
            fn_80065CB0(*e, &lbl_80544F00);
            fn_80065D60(*e, &lbl_80544F10);
        }
    }
}

void fn_80063BCC(register Ent &e, int inactive)
{
    int perScene;
    float offset = 0.0f;
    Extent extent;
    fn_800654E4(e);
    if (gameThing_IsProjectile(&e) && fn_800A0D74(gameThing_AsProjectile(&e)))
        return;
    if (e.physics.body || !e.collideType || fn_800B1344(e))
        return;
    Shape *shape = 0;
    void *entry = 0;
    const int fixed = fn_800B1D78(e) || lbl_8066D5E8 == 0.0f;
    int id = 0;
    lbl_8066C660 = 1;
    perScene = gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e))
        && (fn_8009AD80(*gameThing_AsModel(&e))->skel->flags & 2);
    if (perScene) {
        int scene = fn_80430050(lbl_8052F060)->f120;
        if (e.f70 != scene && scene)
            id = fn_80432B20(scene);
    }
    entry = fn_8007766C(e.name, 0, 0, 0x40);
    if (entry) {
        void *found;
        if (perScene)
            found = fn_80077BC0(entry, 0, 0, e.f74 + id);
        else if (gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e)))
            found = fn_80077BC0(entry, fn_8043D700(fn_8009AD80(*gameThing_AsModel(&e))), 0, 0);
        else
            found = fn_80077BC0(entry, 0, 0, 0);
        if (found) {
            shape = fn_8043D544(found);
            offset = fn_8043D570(found);
            fn_80078068(found, &extent, lbl_8066D5E8);
        }
    }
    if (!shape) {
        switch (e.collideType) {
        case 1:
        case 2:
            shape = new SphereShape(fn_800B2670(e));
            if (gameThing_IsActor(&e) && !fn_800B238C(e))
                offset = fn_800B2670(e);
            if (fn_800B241C(e))
                fn_802EA5E0(shape, 0.0f);
            break;
        case 3:
            if (gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e)))
                shape = fn_800698C4(e.box, fn_8009AD80(*gameThing_AsModel(&e))->box, &offset);
            else
                shape = fn_800698C4(e.box, 0, &offset);
            if (fn_800B241C(e))
                fn_802EA5E0(shape, 0.0f);
            break;
        case 4:
            if (gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e)))
                shape = fn_8006A240(fn_8009AD80(*gameThing_AsModel(&e)));
            if (fn_800B241C(e))
                fn_802EA5E0(shape, 0.0f);
            break;
        case 5:
            if (gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e))) {
                if (fixed) {
                    shape = fn_8006A470(fn_8009AD80(*gameThing_AsModel(&e))->skel, fixed, 1);
                } else {
                    shape = fn_8006A240(fn_8009AD80(*gameThing_AsModel(&e)));
                    if (fn_800B241C(e))
                        fn_802EA5E0(shape, 0.0f);
                }
            }
            break;
        case 6:
            shape = fn_80069B10((Capsule *)&e.collideType);
            if (fn_800B241C(e))
                fn_802EA5E0(shape, 0.0f);
            break;
        case 7:
            shape = fn_8006B738(gameThing_AsModel(&e), fn_800B241C(e));
            break;
        default:
            lbl_8066C660 = 0;
            return;
        }
        if (!shape) {
            e.collideType = 0;
            lbl_8066C660 = 0;
            return;
        }
        if (!fixed && !fn_800B1DB4(e))
            fn_80383F14(shape, 1.0f, &extent);
        if (perScene)
            fn_800774FC(shape, e.name, 0, 0, e.f74 + id, fn_800B2324(e), offset, &extent, 0x10);
        else if (gameThing_HasModel(&e) && fn_8009AD80(*gameThing_AsModel(&e)))
            fn_800774FC(shape, e.name, fn_8043D700(fn_8009AD80(*gameThing_AsModel(&e))), 0, 0, fn_800B2324(e), offset, &extent, 0x40);
        else
            fn_800774FC(shape, e.name, 0, 0, 0, fn_800B2324(e), offset, &extent, 0x40);
        if (!fixed && !fn_800B1DB4(e))
            fn_80385F34(lbl_8066D5E8, &extent);
    }
    fn_8006359C(&e, shape, offset, &extent, fixed);
    fn_80063A5C(&e, inactive, fixed, 0);
    lbl_8066C660 = 0;
}

void fn_80064428(Ent *e)
{
    if (gameThing_IsProjectile(e))
        fn_8043C0C8(fn_800B24AC(*e));
    if (gameThing_IsSensor(e))
        fn_8043C0C8(fn_800B24AC(*e));
    if (gameThing_IsProp(e) && fn_800A3FD4(gameThing_AsProp(e)))
        fn_8043C0C8(fn_800B24AC(*e));
    if (fn_800B0DDC(e) && fn_800A3FD4(fn_800B1540(e)))
        fn_8043C0C8(fn_800B24AC(*e));
}

void fn_80064540(Body *b)
{
    fn_8043E4D4(b);
}

void fn_80064580(register Ent &e, int still)
{
    if (!lbl_8066B864)
        return;
    if (fn_800B20E4(e))
        return;
    if (!(e.physics.flags & 0x2000))
        fn_8043C18C(fn_800B24AC(e), 0);
    if (fn_8043D59C(&e.physics))
        fn_80066794(e, 0);
    if (!still && fn_800B23BC(e))
        fn_8006645C(e, 1);
    fn_80064428(&e);
    e.physics.flags |= 0x80000000;
}

void *fn_80064670(Skeleton *skel, unsigned char id, int shrink)
{
    if (!skel)
        return 0;
    unsigned short i;
    unsigned short count = 0;
    Vector *out = lbl_80547F30;
    SkelPart *part;
    unsigned int j;
    Vector center(0.0f, 0.0f, 0.0f, 1.0f);
    for (i = 0; i < skel->partCount; i++) {
        part = &skel->parts[i];
        if (fn_8043E690(part) != id)
            continue;
        for (j = 0; j < fn_8043E664(part); j++, out++) {
            float *v = fn_8043EB4C(part, j);
            Vector_Set(out, v[0], v[1], v[2]);
            Vector_AddTo(&center, out);
            count++;
            if (count >= 0x200)
                break;
        }
        if (count >= 0x200)
            break;
    }
    if (count < 4)
        return 0;
    if (shrink) {
        fn_80435530(&center, 1.0f / (unsigned int)count);
        Vector dir;
        for (i = 0; i < count; i++) {
            Vector_Sub(&dir, &center, &lbl_80547F30[i]);
            float len = Vector_NormalizeLen(&dir);
            len = len - 0.05f < 0.0f ? 0.0f : len - 0.05f;
            Vector_AddScaledTo(&lbl_80547F30[i], &dir, len > 0.1f ? 0.1f : len);
        }
    }
    return fn_8006A05C(lbl_80547F30, count);
}

Shape *fn_800649F4(void *a, unsigned char b)
{
    float radius = 1.0f;
    return new SphereShape(radius);
}

Model *fn_80064A68(void *tmpl, Ent *e, void *mesh, unsigned char part, Shape *shape, Row *mtx, Extent *extent, int still,
                 int fixed, unsigned short kind, int setMass)
{
    Model *m = (Model *)gameThing_SpawnAt(tmpl, fn_800B1A98(*e), fn_800B1CC8(*e), fn_800B1668(*e), gameThing_GetHandle(*e));
    if (!m)
        return 0;
    if (gameThing_IsProp(m))
        fn_800A4714(gameThing_AsProp(m), gameThing_GetHandle(*e));
    if (fn_800B1D78(*m))
        fixed = 1;
    fn_8009ADAC(m, fn_801A1AF8(mesh));
    fn_801A5E3C(fn_8009AD80(*m), 0);
    fn_8043D65C(fn_8009AD80(*m)->skel);
    switch (kind) {
    case 0:
        fn_8043D750(fn_8009AD80(*m), part);
        break;
    case 1:
        fn_8043D780(fn_8009AD80(*m), 1, part);
        break;
    case 2:
        fn_801A6788(fn_8009AD80(*m), 1, part);
        break;
    default:
        break;
    }
    m->collideType = 4;
    if (fixed) {
        fn_800B1F80(*m);
        m->moveType = 0;
        fn_8043B284(fn_8009AD80(*m), 8);
        if (!fn_800B2204(*m))
            m->physics.flags |= 0x400;
    }
    if (setMass)
        fn_80385F34(lbl_8066D5E8, extent);
    if (!fn_80064E64(*m, shape, extent, 1, fixed, mtx, still)) {
        m->v10();
        return 0;
    }
    Bounds bounds;
    fn_80435340(fn_8032A228(*fn_800B24AC(*m)))->GetBounds(fn_8043BF04(), 0.01f, bounds);
    fn_80434BA4(&m->box[0], bounds.min);
    fn_80434BA4(&m->box[1], bounds.max);
    if (fn_800B23BC(*m))
        fn_8006645C(*m, 1);
    fn_80064428(m);
    m->physics.flags |= 0x80000000;
    if (fn_800419AC())
        fn_80041528(gameThing_GetHandle(*m));
    return m;
}

int fn_80064E64(register Ent &e, Shape *shape, Extent *extent, int useProps, int fixed, Row *mtx, int still)
{
    BodyInfo info;
    if (fixed)
        fn_8043C5F4(&info.motion, 7);
    else if (fn_800B2294(e))
        fn_8043C5F4(&info.motion, 5);
    else
        fn_8043C5F4(&info.motion, 4);
    info.shape = shape;
    info.mass = extent->mass;
    fn_8043632C(info.center, *(Vec4 *)extent->center);
    fn_8043BB40(info.inertia, extent->inertia);
    if (useProps) {
        info.friction = lbl_8066D5EC;
        info.elasticity = lbl_8066D5F0;
        info.velDrag = lbl_8066D5F4;
        info.rotDrag = lbl_8066D5F8;
    } else {
        info.friction = 0.8f;
        info.elasticity = 0.0f;
        info.velDrag = 0.25f;
        info.rotDrag = 0.25f;
    }
    Row *m = mtx ? mtx : fn_800B1668(e);
    fn_8043632C(info.pos, Vec4(&m[3]));
    Mat3 rot;
    rot.Set(Vec4(&m[0]), Vec4(&m[1]), Vec4(&m[2]));
    fn_8037BA8C(info.rot, rot);
    e.physics.body = new Body(info);
    if (!e.physics.body)
        return 0;
    fn_8043E254(e.physics.body, &e);
    fn_80065120(e);
    fn_800654E4(e);
    if (still)
        fn_8043C18C(e.physics.body, 0);
    return 1;
}

void fn_80065120(register Ent &e)
{
    if (!fn_800B24AC(e))
        return;
    if (fn_800B1DB4(e))
        return;
    if (fn_800B2054(e)) {
        fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 1);
        return;
    }
    if (fn_800B2204(e)) {
        fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 8);
        return;
    }
    if (gameThing_IsProjectile(&e)) {
        if (fn_800A0DA4(gameThing_AsProjectile(&e)))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 8);
        else
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x10);
    }
    if (gameThing_IsActor(&e)) {
        if (fn_80085D0C(gameThing_AsActor(&e)))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x40);
        else if (!fn_8008582C(gameThing_AsActor(&e)))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x84);
        else
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x404);
    }
    if (gameThing_IsProp(&e) || fn_800B0DDC(&e)) {
        if (fn_800A4438(gameThing_AsProp(&e)))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x1020);
        else
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x20);
    }
    if (fn_8043D62C(&e.physics) && fn_8043D5CC(&e.physics)) {
        fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x900);
    } else {
        if (fn_8043D5CC(&e.physics))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x100);
        if (fn_8043D62C(&e.physics))
            fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x800);
    }
    if (fn_8043D5FC(&e.physics))
        fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), 0x200);
}

void fn_800654E4(register Ent &e)
{
    if (fn_800B2264(e))
        return;
    if (e.physics.flags & 0x2000)
        return;
    if (fn_800B2024(&e))
        e.physics.flags |= 0x200000;
    if (fn_8043D5CC(&e.physics)) {
        e.physics.flags |= 0x4000000;
        return;
    }
    e.physics.flags |= 0x40000;
    if (gameThing_IsProp(&e))
        e.physics.flags |= 0x400000;
    if (gameThing_IsProp(&e) && fn_800B1018(*gameThing_AsProp(&e)))
        e.physics.flags |= 0x800000;
    if (gameThing_IsActor(&e))
        e.physics.flags |= 0x1000000;
    if (fn_800B2054(e))
        e.physics.flags |= 0x100000;
}

void fn_80065634(register Ent &e)
{
    if (fn_800B2264(e))
        return;
    if (e.physics.flags & 0x2000)
        return;
    e.physics.flags &= ~0x40000;
    if (fn_800B2024(&e))
        e.physics.flags &= ~0x200000;
    if (gameThing_IsProp(&e) && fn_800A4100(gameThing_AsProp(&e)))
        e.physics.flags &= ~0x400000;
    if (gameThing_IsProp(&e) && fn_800B1018(*gameThing_AsProp(&e)))
        e.physics.flags &= ~0x800000;
    if (gameThing_IsActor(&e))
        e.physics.flags &= ~0x1000000;
    if (fn_800B2054(e))
        e.physics.flags &= ~0x100000;
}

void fn_8006577C(Body *body, int keep)
{
    if (!body)
        return;
    if (keep)
        fn_8006B7DC(body);
    else
        fn_8006B8D8(body);
}

void fn_800657E0(register Ent &e, int keep)
{
    fn_80065634(e);
    if (e.physics.antiGravity)
        fn_80065AF8(e, 1, 0);
    if (e.physics.character) {
        delete e.physics.character;
        e.physics.character = 0;
    }
    if (gameThing_IsPlayerChar(&e) && fn_80085928(gameThing_AsPlayerChar(&e)))
        fn_80085928(gameThing_AsPlayerChar(&e))->v98();
    fn_8006577C(e.physics.body, keep);
    if (!keep)
        e.physics.body = 0;
    e.physics.flags &= ~0x80000000;
}

void fn_8006593C(register ChunkOwner *self)
{
    void *owner;
    Chunk *chunk;
    for (unsigned int i = 0; i < self->count; i++) {
        chunk = &self->chunks[i];
        if (chunk->body) {
            if (fn_8043C074(chunk->body))
                fn_8006B7DC(chunk->body);
            owner = fn_80434ED0(fn_80435340(fn_8032A228(*chunk->body)));
            fn_80089C38(owner);
            fn_8006B8D8(chunk->body);
            chunk->body = 0;
        }
    }
}

void fn_80065A38(register Controller *self)
{
    if (Controller_GetActor(self)->physics.antiGravity)
        fn_80065AF8(*Controller_GetActor(self), 1, 1);
    Controller_SetHeld(self, 0, 0, 1);
    if (self->phantom) {
        fn_8043B878(self->phantom);
        self->phantom = 0;
    }
    fn_8006577C(self->body, 0);
    self->body = 0;
    Controller_GetActor(self)->physics.body = 0;
}

void fn_80065AF8(register Ent &e, int on, int force)
{
    if (!force) {
        if ((on != 0) != ((e.physics.flags >> 1) & 1))
            return;
    }
    Body *body = fn_800B24AC(e);
    if (body) {
        if (fn_80436294(fn_80317960(*body)) || fn_8006C240(body))
            return;
    } else if (!on) {
        return;
    }
    if (on) {
        if (e.physics.antiGravity) {
            fn_8006B9D8(e.physics.antiGravity);
            e.physics.antiGravity = 0;
        }
        e.physics.flags &= ~2;
    } else {
        if (!e.physics.antiGravity) {
            Vec4 up(0.0f, 0.0f, fn_800B24D8(e) * 20.0f, 0.0f);
            e.physics.antiGravity = new GravityAction(body, up);
            fn_8006B960(e.physics.antiGravity);
        }
        e.physics.flags |= 2;
    }
}

void fn_80065CB0(register Ent &e, Vector *v)
{
    if (!fn_800B24AC(e))
        return;
    fn_80319074(fn_800B24AC(e), Vec4(v));
    if (fn_800419AC() && !gameThing_IsActor(&e))
        fn_8003FE44(e, 0, 0);
}

void fn_80065D60(register Ent &e, Vector *v)
{
    if (!fn_800B24AC(e))
        return;
    fn_803190C4(fn_800B24AC(e), Vec4(v));
    if (fn_800419AC() && !gameThing_IsActor(&e))
        fn_8003FE44(e, 0, 0);
}

void fn_80065E10(register Ent &e, void *pos)
{
    fn_80065E54(e, pos);
    return;
}

void fn_80065E54(register Ent &e, void *pos)
{
    if (!fn_800B24AC(e))
        return;
    if (fn_80436964()) {
        PhysEvent ev;
        ev.type = 7;
        ev.body = fn_800B24AC(e);
        fn_80436878(ev.pos, pos);
        fn_8006C304(&ev);
    } else {
        fn_80319204(fn_800B24AC(e), Vec4(pos));
    }
}

__asm__(".section .rodata\n\t.float 0\n\t.text");

void fn_80065F28(register Ent &e, Row *mtx)
{
    if (!fn_800B24AC(e))
        return;
    Mat3 rot;
    rot.Set(Vec4(&mtx[0]), Vec4(&mtx[1]), Vec4(&mtx[2]));
    Quat q(rot);
    if (!fn_80436294(fn_8037BCEC(q))) {
        Matrix m;
        Matrix_Identity(&m);
        fn_8043CEE4(&m.r[0], &mtx[0]);
        fn_8043CEE4(&m.r[1], &mtx[1]);
        fn_8043CEE4(&m.r[2], &mtx[2]);
        rot.Set(Vec4(&m.r[0]), Vec4(&m.r[1]), Vec4(&m.r[2]));
        fn_8037BA8C(&q, rot);
    }
    if (fn_80436964()) {
        PhysEvent ev;
        ev.type = 8;
        ev.body = fn_800B24AC(e);
        fn_80436878(ev.pos, &mtx[3]);
        fn_8043D424(ev.rot, q);
        fn_8006C304(&ev);
    } else {
        fn_80319204(fn_800B24AC(e), Vec4(&mtx[3]));
        fn_80319250(fn_800B24AC(e), q);
    }
}

int fn_800661EC(register Ent &e, Vector *out)
{
    if (!fn_800B24AC(e))
        return 0;
    Vec4 pos(fn_80318E90(fn_800B24AC(e)));
    if (e.physics.offset != 0.0f)
        fn_804364BC(&pos, e.physics.offset, fn_8043BEB8(fn_80318EA8(fn_800B24AC(e)), 2));
    fn_80434BA4(out, &pos);
    return 1;
}

void fn_800662CC(Body *body, int on)
{
    if ((fn_8031903C(body) == 6) == on)
        return;
    if (fn_80436294(fn_80317960(*body)))
        return;
    if (fn_8006C240(body))
        return;
    if (fn_80436964()) {
        PhysEvent ev;
        ev.type = on ? 5 : 6;
        ev.body = body;
        fn_8006C304(&ev);
    } else if (on) {
        fn_80319120(body, 6, 1, 0);
        fn_8006BE88(body, 1, 1);
    } else {
        fn_80319120(body, fn_80319184(body)->GetType(), 1, 0);
        fn_8006BE88(body, 0, 0);
    }
}

void fn_8006645C(register Ent &e, int on)
{
    if (!fn_800B24AC(e))
        return;
    fn_800662CC(fn_800B24AC(e), on);
}

int fn_800664C0(register Ent &e)
{
    if (!fn_800B24AC(e))
        return 0;
    return fn_8031903C(fn_800B24AC(e)) == 6;
}

int fn_80066538(Body *body)
{
    if (!body)
        return 0;
    return fn_8031903C(body) != 6 && fn_8031903C(body) != 7;
}

int fn_800665B4(register Ent &e)
{
    return fn_80066538(fn_800B24AC(e));
}

void fn_80066604(register Ent &e)
{
    if (!fn_800B24AC(e))
        return;
    fn_80319074(fn_800B24AC(e), fn_8043B4A4());
    fn_803190C4(fn_800B24AC(e), fn_8043B4A4());
}

void fn_8006668C(register Ent &e, float friction)
{
    if (!fn_800B24AC(e))
        return;
    if (fn_80436964()) {
        PhysEvent ev;
        ev.type = 11;
        ev.handle = gameThing_GetHandle(e);
        ev.value = friction;
        fn_8006C304(&ev);
    } else {
        if (friction == fn_8043D930(fn_80317958(*fn_800B24AC(e))))
            return;
        fn_8043D988(fn_80317958(*fn_800B24AC(e)), friction);
        if (e.physics.character)
            fn_8006D388(e.physics.character, friction);
    }
}

void fn_80066794(register Ent &e, int on)
{
    if (!fn_800B24AC(e))
        return;
    if (!fn_8043C074(fn_800B24AC(e)))
        return;
    if (on)
        fn_80317C60(*fn_800B24AC(e));
    else
        fn_80317CEC(*fn_800B24AC(e));
}

void fn_8006683C(register Ent &a, Ent *b)
{
    if (!lbl_8066B83C || !a.vB0() || !b->vB0())
        return;
    if (fn_8006FEA8(lbl_8066B83C, a.vB0(), b->vB0()))
        return;
    if (fn_80041F00(gameThing_GetHandle(a)))
        fn_8004125C(0, &a, b);
    fn_8006FE5C(lbl_8066B83C, a.vB0(), b->vB0());
    fn_8006BE88(fn_800B24AC(a), 1, 1);
}

void fn_80066A48(register Ent &a, Ent *b)
{
    if (!lbl_8066B83C || !a.vB0() || !b->vB0())
        return;
    if (!fn_8006FEA8(lbl_8066B83C, a.vB0(), b->vB0()))
        return;
    if (fn_80041F00(gameThing_GetHandle(a)))
        fn_8004125C(1, &a, b);
    fn_8006FE10(lbl_8066B83C, a.vB0(), b->vB0());
    int more = fn_8043C1EC(a.vB0()) || fn_8043C1EC(b->vB0());
    fn_8006BE88(fn_800B24AC(a), 0, !more);
}

void fn_80066D04(register Ent &e, int filter)
{
    if (!fn_800B24AC(e))
        return;
    if (fn_8043D858(fn_8032A228(*fn_800B24AC(e))) == filter)
        return;
    fn_8043BF78(fn_8032A228(*fn_800B24AC(e)), filter);
    fn_8006BE88(fn_800B24AC(e), 0, 0);
}

void fn_80066DC4(register Ent &e, void *impulse, int timesMass, int regions, void *at)
{
    if (regions)
        fn_80069394(e, impulse, timesMass, at);
    if (gameThing_IsActor(&e) && fn_80085EBC(gameThing_AsActor(&e))) {
        if (!regions)
            fn_800707CC(gameThing_AsActor(&e))->Impulse(impulse, timesMass, at);
        return;
    }
    if (!fn_800665B4(e))
        return;
    Vec4 v(impulse);
    if (timesMass)
        fn_80436454(&v, fn_800B24D8(e));
    if (at)
        fn_80318F1C(fn_800B24AC(e), v, Vec4(at));
    else
        fn_80318ECC(fn_800B24AC(e), v);
}

void fn_80066F74(register Ent &e, void *impulse, int timesMass)
{
    if (gameThing_IsActor(&e) && fn_80085EBC(gameThing_AsActor(&e)))
        return;
    if (!fn_800665B4(e))
        return;
    Vec4 v(impulse);
    if (timesMass)
        fn_80436454(&v, fn_800B24D8(e));
    fn_80318F74(fn_800B24AC(e), v);
}

int fn_80067050(register Ent &e, Vector *v)
{
    if (!fn_800B24AC(e))
        return 0;
    fn_80434BA4(v, fn_80318EB4(fn_800B24AC(e)));
    return 1;
}

float fn_800670CC(register Ent &e)
{
    if (!fn_800B24AC(e))
        return 0.0f;
    return fn_804365A0(fn_80318EB4(fn_800B24AC(e)));
}

__asm__(".section .rodata\n\t.float -0.11\n\t.float -0.11\n\t.text");

void fn_80067148(register Ent &e, void *out)
{
    if (!fn_800B24AC(e))
        return;
    fn_80434BA4(out, fn_80318EC0(fn_800B24AC(e)));
}

ComponentBase *fn_800671B8(Ent *e, int type)
{
    ComponentBase *c = e->components;
    while (c) {
        if (fn_8043E010(c) == type)
            return c;
        c = fn_8043684C(c);
    }
    return 0;
}

int fn_80067248(register Ent &e, Property *p, int a)
{
    PhysicsPart *part = &e.physics;
    switch (p->id) {
    case 0x5A:
        part->flags = p->i;
        break;
    case 0x5B:
        part->stateFlags = p->i;
        break;
    case 0x5C:
        fn_80433FC0(fn_8042FB28(&lbl_80544F00), p->v);
        break;
    case 0x5D:
        fn_80433FC0(fn_8042FB28(&lbl_80544F10), p->v);
        break;
    case 0x5E:
        lbl_8066D5EC = p->f > 0.0f ? p->f : 0.0f;
        break;
    case 0x62:
        lbl_8066D5F0 = p->f;
        break;
    case 0x61:
        lbl_8066D5E8 = p->f < 0.0f ? 0.0f : p->f;
        e.physics.mass = lbl_8066D5E8;
        break;
    case 0x5F:
        lbl_8066D5F4 = p->f < 0.0f ? 0.0f : p->f;
        break;
    case 0x60:
        lbl_8066D5F8 = p->f < 0.0f ? 0.0f : p->f;
        break;
    default:
        return 0;
    }
    return 1;
}

void fn_80067478(register Ent &e, Skeleton *skel)
{
    if (!skel)
        return;
    if (fn_800B2114(&e))
        return;
    int hasRegions = 0;
    int hasConstraints = 0;
    unsigned int i;
    SkelPart *part;
    ComponentBase *c;
    e.components = 0;
    for (i = 0; i < skel->partCount; i++) {
        part = &skel->parts[i];
        if (strcmp(fn_8023670C(part->def), "collide") == 0) {
            if ((c = new CollideComponent(part, &e, i)))
                fn_8043DFDC(c, &e);
        } else if (strcmp(fn_8023670C(part->def), "platform") == 0) {
            if ((c = new PlatformComponent(part, &e, i)))
                fn_8043DFDC(c, &e);
        } else if (strstr(fn_8023670C(part->def), "hitRegion_")) {
            hasRegions = 1;
        } else if (fn_80236760(part->def) == 0xF) {
            hasConstraints = 1;
        }
    }
    if (hasRegions) {
        if ((c = new HitRegions(skel, &e))) {
            fn_8043DFDC(c, &e);
            e.physics.flags |= 0x10000;
        }
    }
    if (hasConstraints) {
        if ((c = new ConstraintComponent(skel, &e))) {
            if (fn_8005B1B0(c))
                fn_8043DFDC(c, &e);
            else
                delete c;
        }
    }
    e.physics.flags |= 0x40000000;
}

void fn_80067790(register ComponentBase *self)
{
    ComponentBase *c;
    ComponentBase *prev = 0;
    c = self->ent->components;
    while (c) {
        if (c == self) {
            if (prev)
                prev->next = fn_8043684C(self);
            else
                self->ent->components = fn_8043684C(self);
            return;
        }
        prev = c;
        c = fn_8043684C(c);
    }
}

CollideComponent *fn_80067850(register CollideComponent *self, SkelPart *part, Ent *e, int i)
{
    Shape *shape;
    fn_8043BFBC(self);
    ((void **)self)[4] = lbl_804F4158;
    shape = fn_80077704(e->name, part->skel->name, 6, i, 0, 0, 1.0f);
    if (!shape) {
        shape = fn_8006AF90(part, 0, 0);
        fn_800774FC(shape, e->name, part->skel->name, 6, i, 0, 0.0f, 0, 0x40);
    }
    if (!shape) {
        goto done;
        return self;
    }
    {
        self->type = 0;
        BodyInfo info;
        fn_8043C5F4(&info.motion, 6);
        info.shape = shape;
        info.friction = 0.8f;
        info.elasticity = 0.2f;
        fn_801A479C(fn_8009AD80(*gameThing_AsModel(e)), fn_800B1668(*e), 1);
        Row *m = fn_8043B80C(fn_8009AD80(*gameThing_AsModel(e)), part->bone);
        fn_8043632C(info.pos, Vec4(&m[3]));
        Mat3 rot;
        rot.Set(Vec4(&m[0]), Vec4(&m[1]), Vec4(&m[2]));
        fn_8037BA8C(info.rot, rot);
        self->body = new Body(info);
        fn_8043E254(self->body, e);
        self->f8 = 0;
        self->bone = part->bone;
        fn_8043BF78(fn_8032A228(*self->body), 2);
        fn_8043C18C(self->body, 0);
        fn_8004D224(self->body);
    }
done:
    return self;
}

void fn_80067B5C(register CollideComponent *self, int inChrg)
{
    ((void **)self)[4] = lbl_804F4158;
    if (self->body) {
        fn_8006B8D8(self->body);
        self->body = 0;
    }
    fn_8043BFF0(self, inChrg);
}

void fn_80067BC4(register CollideComponent *self, int event)
{
    switch (event) {
    case 7:
        fn_8043C0C8(self->body);
        break;
    default:
        break;
    }
}

void fn_80067C20(register CollideComponent *self)
{
    if (!gameThing_HasModel(self->ent) || !fn_8009AD80(*gameThing_AsModel(self->ent)))
        return;
    fn_8006EBFC(self->body, fn_8043B80C(fn_8009AD80(*gameThing_AsModel(self->ent)), self->bone), 0.0f,
                fn_8043B3B0(lbl_80593BE8));
}

PlatformComponent *fn_80067CEC(register PlatformComponent *self, SkelPart *part, Ent *e, int i)
{
    Shape *shape;
    fn_8043BFBC(self);
    ((void **)self)[4] = lbl_804F4110;
    shape = fn_80077704(e->name, part->skel->name, 7, i, 0, 0, 1.0f);
    if (!shape) {
        shape = fn_8006AF90(part, 0, 0);
        fn_800774FC(shape, e->name, part->skel->name, 7, i, 0, 0.0f, 0, 0x40);
    }
    if (!shape) {
        goto done;
        return self;
    }
    {
        self->type = 1;
        self->f8 = 0;
        self->bone = part->bone;
        BodyInfo info;
        fn_8043C5F4(&info.motion, 6);
        info.shape = shape;
        info.friction = 0.8f;
        info.elasticity = 0.2f;
        Row *m = fn_8043B80C(fn_8009AD80(*gameThing_AsModel(e)), part->bone);
        fn_8043632C(info.pos, Vec4(&m[3]));
        Mat3 rot;
        rot.Set(Vec4(&m[0]), Vec4(&m[1]), Vec4(&m[2]));
        fn_8037BA8C(info.rot, rot);
        self->body = new Body(info);
        fn_8043BF78(fn_8032A228(*self->body), 2);
        self->prop = new Prop;
        fn_801A4B08(fn_8009AD80(*gameThing_AsModel(e)), self->bone, self->prop->mtx);
        self->prop->physics.flags |= 0x1800;
        self->prop->physics.body = self->body;
        Vector_Set(&self->prop->box[0], 0.0f, -1.0f, 0.0f);
        Vector_Set(&self->prop->box[1], 0.0f, 1.0f, 0.0f);
        fn_8043E254(self->body, self->prop);
        fn_8043C18C(self->body, 0);
    }
done:
    return self;
}

void fn_80068080(register PlatformComponent *self, int inChrg)
{
    ((void **)self)[4] = lbl_804F4110;
    if (self->body) {
        fn_8006B7DC(self->body);
        delete (HkReferenced *)self->body;
        self->body = 0;
    }
    fn_8043BFF0(self, inChrg);
}

void fn_80068130(register PlatformComponent *self)
{
}

HitRegions *fn_80068150(register HitRegions *self, Skeleton *skel, Ent *e)
{
    void *entry;
    SkelPart *part;
    Shape *shape;
    Shape *child;
    fn_8043BFBC(self);
    ((void **)self)[4] = lbl_804F40C8;
    self->type = 2;
    self->ent = e;
    self->skel = skel;
    self->off = 0;
    self->frame = 0;
    self->material = -1;
    entry = fn_8007766C(skel->name, 1, fn_800B2324(*e), 0x40);
    Array<Shape *> shapes;
    fn_8043ED44(&shapes);
    fn_8043ED84(&shapes, skel->partCount);
    unsigned short i;
    for (i = 0; i < skel->partCount; i++) {
        part = &skel->parts[i];
        if (!strstr(fn_8023670C(part->def), "hitRegion_"))
            continue;
        shape = fn_80077ADC(entry, 0, 4, (unsigned char)i, 0, 0, 1.0f);
        if (!shape) {
            shape = fn_8006AF90(part, 0, 0);
            if (!shape)
                continue;
            fn_80077A2C(entry, shape, 0, 4, (unsigned char)i, 0.0f, 0);
        }
        child = new TransformShape(shape, fn_8043BF04());
        if (!child) {
            fn_8043B878(shape);
            continue;
        }
        fn_8043EE0C(&shapes, child);
        part->region = fn_8006883C(self, part);
        fn_802E769C(child, i);
    }
    ListShape *list = new ListShape(fn_8043EE90(&shapes), fn_8043EEBC(&shapes));
    fn_8006E990(&shapes, fn_8043EEBC(&shapes));
    BodyInfo info;
    fn_8043C5F4(&info.motion, 6);
    info.shape = list;
    self->body = new Body(info);
    fn_8043B878(list);
    fn_8043E254(self->body, self->ent);
    self->ent->flags |= 0x80000;
    fn_8043ECF4(&shapes, 2);
    return self;
}

void fn_800684B4(register HitRegions *self, int inChrg)
{
    ((void **)self)[4] = lbl_804F40C8;
    if (self->body) {
        fn_8006B8D8(self->body);
        self->body = 0;
    }
    fn_8043BFF0(self, inChrg);
}

void fn_8006851C(register HitRegions *self, int event)
{
    switch (event) {
    case 2:
        fn_8006FFB8(self);
        break;
    default:
        break;
    }
}

void fn_80068578(register HitRegions *self, int region, int on)
{
    unsigned int bit = 1 << (unsigned short)region;
    if (on)
        self->off &= ~bit;
    else
        self->off |= bit;
}

void fn_800685F0(register HitRegions *self)
{
    const Row *m;
    if (self->frame == lbl_8066C7D8)
        return;
    self->frame = lbl_8066C7D8;
    if (!self->body)
        return;
    Mat3 rot;
    Frame frame;
    SkelPart *part;
    ShapeListView *list = (ShapeListView *)fn_80435340(fn_8032A228(*self->body));
    ShapeChild *child;
    int i;
    for (i = 0; i < list->GetCount(); i++) {
        child = (ShapeChild *)fn_802EDA54(list, i);
        part = &self->skel->parts[fn_802E7694(child)];
        if (fn_8006FF78(self, part->region))
            continue;
        m = fn_8043B80C(fn_8009AD80(*gameThing_AsModel(self->ent)), part->bone);
        rot.Set(Vec4(&m[0]), Vec4(&m[1]), Vec4(&m[2]));
        fn_8043D4A8(&frame, &rot);
        fn_8043D464(&frame, Vec4(&m[3]));
        fn_802F0D94(child, &frame);
    }
}

unsigned char fn_8006883C(register HitRegions *self, SkelPart *part)
{
    char name[0x20];
    strncpy(name, fn_8023670C(part->def), 0x20);
    strlwr(name);
    if (strstr(name, "hitregion_head")) {
        return 2;
    } else if (strstr(name, "hitregion_leftarm")) {
        return 4;
    } else if (strstr(name, "hitregion_rightarm")) {
        return 5;
    } else if (strstr(name, "hitregion_leftleg")) {
        return 6;
    } else if (strstr(name, "hitregion_rightleg")) {
        return 7;
    } else if (strstr(name, "hitregion_gun")) {
        return 8;
    } else if (strstr(name, "hitregion_burrow")) {
        return 3;
    } else if (strstr(name, "hitregion_user0")) {
        return 9;
    } else if (strstr(name, "hitregion_user1")) {
        return 10;
    } else if (strstr(name, "hitregion_user2")) {
        return 11;
    } else if (strstr(name, "hitregion_user3")) {
        return 12;
    } else if (strstr(name, "hitregion_user4")) {
        return 13;
    } else if (strstr(name, "hitregion_user5")) {
        return 14;
    } else if (strstr(name, "hitregion_user6")) {
        return 15;
    } else if (strstr(name, "hitregion_user7")) {
        return 16;
    } else if (strstr(name, "hitregion_user8")) {
        return 17;
    } else if (strstr(name, "hitregion_user9")) {
        return 18;
    } else {
        return 1;
    }
}

int fn_80068B9C(register HitRegions *self, void *from, void *dir, float len, Placement *out)
{
    VectorTriple ray(from, dir, len);
    ShapeDataPair pair;
    fn_8037E388(pair.a, fn_80318EA8(self->body), Vec4(fn_8043E540(&ray)));
    fn_8037E388(pair.b, fn_80318EA8(self->body), Vec4(fn_8043E568(&ray)));
    ShapeData data;
    ShapeListView *list = (ShapeListView *)fn_80435340(fn_8032A228(*self->body));
    CollisionShape *child;
    SkelPart *part;
    Placement best;
    unsigned int id;
    float dist;
    int region;
    int result = 0;
    unsigned short i;
    for (i = 0; i < list->GetCount(); i++) {
        child = fn_802EDA54(list, i);
        id = fn_802E7694(child);
        part = &self->skel->parts[id];
        region = part->region;
        if (fn_8006FF78(self, region))
            continue;
        if (fn_80436294(child->CastRay(pair, data))) {
            dist = fn_80438D68(&ray) * data.fraction;
            if (!fn_8043E594(&best) || fn_80434E0C(&best) > dist) {
                fn_80437210(&best, fn_8032A228(*self->body), &ray, &data, region,
                            self->material > -1 ? self->material : fn_80236804(part->def));
                result = region;
            }
        }
    }
    if (!fn_8043E594(&best))
        return 0;
    if (out)
        *out = best;
    return result;
}

void fn_80068F74(register HitRegions *self, RayQuery *query, int mask, int *out)
{
    if (!(mask & 0x100000))
        return;
    if (!fn_800B1198(fn_8043C048(self)))
        return;
    if (out)
        *out = 0;
    fn_800685F0(self);
    Placement hit;
    int region = fn_80068B9C(self, fn_804370E8(fn_80437378(query)), fn_80434D88(fn_80437378(query)),
                             fn_8043713C(fn_80437378(query)), &hit);
    if (!region)
        return;
    fn_8043E5DC(&hit, region);
    query->AddHit(&hit);
}

HitRegions *fn_800690DC(register Ent *e)
{
    return (HitRegions *)fn_800671B8(e, 2);
}

void fn_80069124(register Ent &e)
{
    ComponentBase *c = e.components;
    while (c) {
        c->Update();
        c = fn_8043684C(c);
    }
}

void fn_800691B4(register Ent &e, int event)
{
    ComponentBase *c = e.components;
    ComponentBase *next;
    while (c) {
        next = fn_8043684C(c);
        c->Event(event);
        c = next;
    }
}

void fn_80069254(register Ent &e, void *center, void *a, float f, void *b, int ragdoll)
{
    ComponentBase *c = e.components;
    ComponentBase *next;
    while (c) {
        next = fn_8043684C(c);
        if (ragdoll && fn_8043E010(c) == 3) {
            if (!c->Blast(center, a, f, b))
                fn_800725D4(c, b, 0);
        } else {
            c->Blast(center, a, f, b);
        }
        c = next;
    }
}

void fn_80069394(register Ent &e, void *v, int scale, void *at)
{
    ComponentBase *c = e.components;
    ComponentBase *next;
    while (c) {
        next = fn_8043684C(c);
        c->Impulse(v, scale, at);
        c = next;
    }
}

void fn_80069444(register Ent &e, void *a, float b, float c2)
{
    ComponentBase *c = e.components;
    ComponentBase *next;
    while (c) {
        next = fn_8043684C(c);
        c->v38(a, b, c2);
        c = next;
    }
}

void fn_800694F4(register Ent &e)
{
    ComponentBase *c = e.components;
    ComponentBase *next;
    while (c) {
        next = fn_8043684C(c);
        delete c;
        c = next;
    }
    e.components = 0;
    e.physics.flags &= ~0x40000000;
}

void fn_800695B4(register Ent &e, void *entry, unsigned char part, const char *name)
{
    void *found = part == 0 ? fn_80077BC0(entry, name, 0, 0) : fn_80077BC0(entry, name, 10, part);
    if (!found)
        return;
    Body *body = fn_800B24AC(e);
    if ((void *)fn_80435340(fn_8032A228(*body)) == (void *)fn_8043D544(found))
        return;
    fn_800B2548(e, 1);
    if (fn_80436964()) {
        PhysEvent ev;
        ev.type = 4;
        ev.body = body;
        ev.handle = gameThing_GetHandle(e);
        ev.entry = entry;
        ev.part = part;
        fn_8006C304(&ev);
        return;
    }
    lbl_8066D5E8 = fn_800B24D8(e);
    lbl_8066D5EC = fn_8043D930(fn_80317958(*body));
    lbl_8066D5F0 = fn_8043D95C(fn_80317958(*body));
    lbl_8066D5F4 = fn_80319024(body);
    lbl_8066D5F8 = fn_80319030(body);
    fn_80434BA4(&lbl_80544F00, fn_80318EB4(body));
    fn_80434BA4(&lbl_80544F10, fn_80318EC0(body));
    fn_800657E0(e, 1);
    e.physics.flags &= ~8;
    const int fixed = fn_800B1D78(e) || lbl_8066D5E8 == 0.0f;
    const int keyframed = fn_8031903C(body) == 6;
    Extent extent;
    fn_80078068(found, &extent, fn_800B24D8(e));
    fn_8006359C(&e, fn_8043D544(found), fn_8043D570(found), &extent, fixed);
    fn_8006CF6C(lbl_8066B83C, body, fn_800B24AC(e));
    fn_8006577C(body, 0);
    fn_80063A5C(&e, 0, fixed, !keyframed);
    fn_800654E4(e);
}

Shape *fn_800698C4(Vector *box, Vector *rigBox, float *offset)
{
    Vec4 half;
    *fn_80438360(&half.x, 0) = (fn_8042FB28(&box[1])[0] - fn_8042FB28(&box[0])[0]) / 2.0f;
    *fn_80438360(&half.x, 1) = (fn_8042FB28(&box[1])[1] - fn_8042FB28(&box[0])[1]) / 2.0f;
    *fn_80438360(&half.x, 2) = (fn_8042FB28(&box[1])[2] - fn_8042FB28(&box[0])[2]) / 2.0f;
    if (rigBox) {
        *fn_80438360(&half.x, 0) *= rigBox->x;
        *fn_80438360(&half.x, 0) *= rigBox->y;
        *fn_80438360(&half.x, 0) *= rigBox->z;
    }
    Shape *shape = new BoxShape(half, lbl_8066CC14);
    if (offset)
        *offset = (fn_8042FB28(&box[0])[2] + fn_8042FB28(&box[1])[2]) / 2.0f;
    return shape;
}

Shape *fn_80069B10(Capsule *collide)
{
    Vector points[18];
    int n = 0;
    float radius = collide->radius;
    float bottom = collide->height - 0.3f < 0.55f ? 0.55f : collide->height - 0.3f;
    float top = 0.5f;
    float diag = radius * 0.70710653f;
    Vector_Set(&points[n++], radius, 0.0f, top);
    Vector_Set(&points[n++], -radius, 0.0f, top);
    Vector_Set(&points[n++], 0.0f, radius, top);
    Vector_Set(&points[n++], 0.0f, -radius, top);
    Vector_Set(&points[n++], diag, -diag, top);
    Vector_Set(&points[n++], -diag, -diag, top);
    Vector_Set(&points[n++], diag, diag, top);
    Vector_Set(&points[n++], -diag, diag, top);
    Vector_Set(&points[n++], radius, 0.0f, bottom);
    Vector_Set(&points[n++], -radius, 0.0f, bottom);
    Vector_Set(&points[n++], 0.0f, radius, bottom);
    Vector_Set(&points[n++], 0.0f, -radius, bottom);
    Vector_Set(&points[n++], diag, -diag, bottom);
    Vector_Set(&points[n++], -diag, -diag, bottom);
    Vector_Set(&points[n++], diag, diag, bottom);
    Vector_Set(&points[n++], -diag, diag, bottom);
    Vector_Set(&points[n++], 0.0f, 0.0f, collide->height);
    Vector_Set(&points[n++], 0.0f, 0.0f, 0.1f);
    return (Shape *)fn_8006A05C(points, 18);
}

void *fn_8006A05C(Vector *points, unsigned short count)
{
    VertexView view;
    view.verts = (float *)points;
    view.count = count;
    view.stride = 0x10;
    HullGeometry hull;
    PlaneArray planes;
    fn_8036D68C(&view, &hull, &planes, 1);
    {
        Extent extent;
        if (fn_80385DC4(&hull, 1.0f, &extent)) {
            fn_8043E850(&planes, 2);
            fn_8043E7A0(&hull, 2);
            return 0;
        }
        if (extent.f0 <= 0.0f) {
            fn_8043E850(&planes, 2);
            fn_8043E7A0(&hull, 2);
            return 0;
        }
    }
    view.verts = fn_80438360(fn_8043EF28(&hull, 0), 0);
    view.count = fn_8043EF64(&hull);
    view.stride = 0x10;
    VertexView copy = view;
    register Shape *shape = new ConvexShape(copy, planes, lbl_8066CC14);
    fn_8043E850(&planes, 2);
    fn_8043E7A0(&hull, 2);
    return shape;
}

Shape *fn_8006A240(Rig *rig)
{
    return fn_8006A294(rig->skel, rig->box);
}

Shape *fn_8006A294(Skeleton *skel, Vector *scale)
{
    int total = 0;
    unsigned int j;
    unsigned int i;
    for (i = 0; i < skel->hullCount; i++)
        total += skel->hulls[i].count;
    if (!total)
        return 0;
    Row *points = (Row *)Mem_AllocEx(total * sizeof(Row), "Physics:Objects", 0xF07, 2, 0x10, 0);
    if (!points)
        return 0;
    Row *out = points;
    for (i = 0; i < skel->hullCount; i++) {
        Hull *hull = &skel->hulls[i];
        for (j = 0; j < hull->count; j++, out++) {
            Row point;
            Vector_ToPoint4(&point, fn_8043EBB4(hull, skel, j));
            fn_8043CE8C(out, &point, scale);
        }
    }
    Shape *shape = (Shape *)fn_8006A05C((Vector *)points, total);
    Mem_Free(points);
    return shape;
}

Shape *fn_8006A470(Skeleton *skel, int fixed, int skipNamed)
{
    MeshShape *mesh;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    int maxVerts = 0;
    int maxIndices = 0;
    int triangles = 0;
    Row *verts;
    unsigned short *indices;
    int vertCount = 0;
    int indexCount = 0;
    if (!skel->partCount)
        return 0;
    for (i = 0; i < skel->partCount; i++) {
        SkelPart *part = &skel->parts[i];
        if (skipNamed && fn_80236184(part->def))
            continue;
        if (fn_8043C3C0(part) && fn_8043C3C0(part) != 3)
            continue;
        maxVerts += part->vertCount;
        maxIndices += part->indexCount + (part->stripCount - 2 >= 0 ? part->stripCount - 2 : 0) * 3;
        triangles += fn_8043E604(part);
    }
    if (!maxVerts || !maxIndices || !triangles)
        return 0;
    verts = (Row *)Mem_AllocEx(maxVerts * sizeof(Row), "Physics:Objects", 0xF54, 2, 0x10, 0);
    indices = (unsigned short *)Mem_Alloc(maxIndices * sizeof(unsigned short), "Physics:Objects", 0xF55, 2);
    vertCount = 0;
    indexCount = 0;
    for (i = 0; i < skel->partCount; i++) {
        SkelPart *part = &skel->parts[i];
        unsigned int first = 0;
        first = part->firstVert;
        if (skipNamed && fn_80236184(part->def))
            continue;
        if (fn_8043C3C0(part))
            continue;
        for (j = 0; j < fn_8043E664(part); j++) {
            float *v = fn_8043EB4C(part, j + first);
            for (k = 0; k < vertCount; k++) {
                if (verts[k].x == v[0] && verts[k].y == v[1] && verts[k].z == v[2])
                    break;
            }
            if (k == vertCount) {
                verts[vertCount].x = v[0];
                verts[vertCount].y = v[1];
                verts[vertCount].z = v[2];
                vertCount++;
            }
        }
        {
            unsigned short *tri = fn_8043E700(part);
            for (j = 0; j < fn_8043E770(part); j += 3) {
                Row a;
                Row b;
                Row c;
                Vector_ToPoint4(&a, fn_8043EB4C(part, tri[j]));
                Vector_ToPoint4(&b, fn_8043EB4C(part, tri[j + 1]));
                Vector_ToPoint4(&c, fn_8043EB4C(part, tri[j + 2]));
                indices[indexCount++] = fn_8043EF90(&a, verts, vertCount);
                indices[indexCount++] = fn_8043EF90(&b, verts, vertCount);
                indices[indexCount++] = fn_8043EF90(&c, verts, vertCount);
                if (fn_8006E758(&indices[indexCount - 3], verts))
                    indexCount -= 3;
            }
        }
        if (fn_8043E740(part)) {
            unsigned short *strip = fn_8043E6C0(part);
            for (j = 2; j < fn_8043E740(part); j++) {
                Row a;
                Row b;
                Row c;
                if ((j & 1) == 0) {
                    Vector_ToPoint4(&a, fn_8043EB4C(part, strip[j - 2]));
                    Vector_ToPoint4(&b, fn_8043EB4C(part, strip[j - 1]));
                    Vector_ToPoint4(&c, fn_8043EB4C(part, strip[j]));
                    indices[indexCount++] = fn_8043EF90(&a, verts, vertCount);
                    indices[indexCount++] = fn_8043EF90(&b, verts, vertCount);
                    indices[indexCount++] = fn_8043EF90(&c, verts, vertCount);
                } else {
                    Vector_ToPoint4(&a, fn_8043EB4C(part, strip[j]));
                    Vector_ToPoint4(&b, fn_8043EB4C(part, strip[j - 1]));
                    Vector_ToPoint4(&c, fn_8043EB4C(part, strip[j - 2]));
                    indices[indexCount++] = fn_8043EF90(&a, verts, vertCount);
                    indices[indexCount++] = fn_8043EF90(&b, verts, vertCount);
                    indices[indexCount++] = fn_8043EF90(&c, verts, vertCount);
                }
                if (fn_8006E758(&indices[indexCount - 3], verts))
                    indexCount -= 3;
            }
        }
    }
    verts = (Row *)Mem_Realloc(verts, vertCount * sizeof(Row), "Physics:Objects", 2);
    indices = (unsigned short *)Mem_Realloc(indices, indexCount * sizeof(unsigned short), "Physics:Objects", 2);
    mesh = new MeshShape;
    fn_80089D28(mesh, verts, vertCount, indices, indexCount);
    Shape *shape;
    if (fixed) {
        MoppBuilder builder;
        fn_802EED58(&builder, 0.1f);
        void *code = fn_802EEDA4(mesh, &builder);
        MoppShape *mopp = new MoppShape(mesh, code);
        fn_8043B878(code);
        fn_8043B878(mesh);
        shape = mopp;
        fn_8043E8EC(&builder, 2);
    } else {
        return 0;
    }
    if (skipNamed)
        fn_801A34E4(skel);
    return shape;
}

__asm__(".section .rodata\n\t.float 0.1\n\t.text");

Shape *fn_8006AF90(SkelPart *part, int center, Vector *scale)
{
    unsigned int count = (unsigned int)fn_8043E664(part) < 0x200 ? fn_8043E664(part) : 0x200;
    if (!count || (fn_8043C3C0(part) && fn_8043C3C0(part) != 3))
        return 0;
    unsigned int first = 0;
    first = part->firstVert;
    Vector mean;
    memset(&mean, 0, sizeof(mean));
    unsigned int i;
    for (i = 0; i < count; i++) {
        Row point;
        Vector_ToPoint4(&point, fn_8043EB4C(part, i + first));
        if (scale) {
            lbl_80547F30[i].x = point.x * scale->x;
            lbl_80547F30[i].y = point.y * scale->y;
            lbl_80547F30[i].z = point.z * scale->z;
        } else {
            Vector_Copy(&lbl_80547F30[i], &point);
        }
        if (center)
            Vector_AddTo(&mean, &lbl_80547F30[i]);
    }
    if (center) {
        fn_80435530(&mean, -1.0f / count);
        for (i = 0; i < count; i++)
            Vector_AddTo(&lbl_80547F30[i], &mean);
    }
    Shape *shape = (Shape *)fn_8006A05C(lbl_80547F30, count);
    return shape;
}

Shape *fn_8006B278(Skeleton *skel, int named, Vector *scale, int thin, unsigned char kind)
{
    Array<Shape *> shapes;
    fn_8043ED44(&shapes);
    fn_8043ED84(&shapes, skel->partCount);
    SkelPart *part;
    Shape *shape;
    unsigned short i;
    for (i = 0; i < skel->partCount; i++) {
        part = &skel->parts[i];
        if (named) {
            if (fn_80236184(part->def))
                continue;
            if (fn_802365D8(part->def) != kind)
                continue;
        }
        shape = fn_8006AF90(part, 0, scale);
        if (!shape)
            continue;
        fn_8043EE0C(&shapes, shape);
        if (thin)
            fn_802EA5E0(shape, 0.0f);
    }
    if (fn_8043EEBC(&shapes) == 0) {
        fn_8043ECF4(&shapes, 2);
        return 0;
    }
    if (fn_8043EEBC(&shapes) == 1) {
        register Shape *only = *fn_8043F058(&shapes, 0);
        fn_8043ECF4(&shapes, 2);
        return only;
    }
    ListShape *list = new ListShape(fn_8043EE90(&shapes), fn_8043EEBC(&shapes));
    fn_8006E990(&shapes, fn_8043EEBC(&shapes));
    register Shape *result = list;
    fn_8043ECF4(&shapes, 2);
    return result;
}

Skeleton *fn_8006B4DC(register Model &m)
{
    if (m.physicsRig) {
        return fn_8043D6CC(m.physicsRig);
    } else if (fn_800B244C(m)) {
        return fn_8043D6CC(m.rig);
    } else {
        char name[0x20];
        strncpy(name, fn_8043D6CC(m.rig)->name, 0x20);
        name[0x1F] = 0;
        Path_SetExt(name, "noc");
        return fn_801A0814(name, 0x12);
    }
}

void fn_8006B5AC(register Model &m, Skeleton *skel, int all)
{
    if (skel && !fn_800B244C(m) && (!m.physicsRig || skel != fn_8043D6CC(m.physicsRig))) {
        fn_801A15C0(skel);
        if (fn_804329E0(lbl_8052F060))
            fn_801A16BC(skel);
    }
    if (all) {
        Skeleton *own;
        if (m.physicsRig) {
            own = fn_8043D6CC(m.physicsRig);
            fn_801A646C(m.physicsRig, 1);
            if (fn_804329E0(lbl_8052F060))
                fn_801A16BC(own);
            m.physicsRig = 0;
        }
        if (m.rig) {
            char name[0x20];
            strncpy(name, fn_8043D6CC(m.rig)->name, 0x20);
            name[0x1F] = 0;
            Path_SetExt(name, "noc");
            own = fn_801A0F54(name);
            if (own && fn_8043D694(own))
                fn_80222B64(own);
        }
    }
}

Shape *fn_8006B738(void *e, int thin)
{
    Skeleton *skel = fn_8006B4DC(*(Model *)e);
    if (!skel)
        return 0;
    Shape *shape = fn_8006B278(skel, 1, fn_8009AD80(*(Ent *)e)->box, thin, 0);
    fn_8006B5AC(*(Model *)e, skel, 0);
    return shape;
}

__asm__(".section .rodata\n\t.float 0.01, 0.2, 1, 0, 90\n\t.long 0x7F7FFFFF\n\t.float 0.4, 0.2, 1, 0, 5000, 0.1, 0.4\n\t.text");

int fn_8006B7DC(Body *b)
{
    if (!fn_8043C074(b))
        return 1;
    if (fn_80436964()) {
        fn_8006C2A8(2, b);
        return 1;
    } else {
        fn_8006C3F0(2, b);
        if (fn_8032A0F8(b) == lbl_8066B834) {
            return fn_80436294(fn_8032667C(lbl_8066B834, b));
        } else {
            return fn_80436294(fn_8032667C(lbl_8066B840, b));
        }
    }
}

void fn_8006B8D8(Body *b)
{
    if (fn_80436964()) {
        fn_8006C2A8(3, b);
    } else {
        fn_80064540(b);
        fn_8006CF00(lbl_8066B83C, b);
        fn_8006B7DC(b);
        fn_8004D290(b);
        fn_8006C3F0(3, b);
        fn_8043B878(b);
    }
}

void fn_8006B960(GravityAction *a)
{
    fn_80326E10(lbl_8066B834, a);
}

void fn_8006B99C(GravityAction *a)
{
    fn_80329AA0(lbl_8066B834, a);
}

void fn_8006B9D8(GravityAction *a)
{
    if (fn_8043DDF8(a))
        fn_8006B99C(a);
    fn_8043B878(a);
}

int fn_8006BA2C(ConstraintInstance *c)
{
    register ConstraintOwner *owner = fn_80310908(c);
    if (fn_80323F28(owner) == lbl_8066B834) {
        return fn_80436294(fn_80329A2C(lbl_8066B834, c));
    } else {
        return fn_80436294(fn_80329A2C(lbl_8066B840, c));
    }
}

int fn_8006BAE4(ConstraintInstance *c)
{
    return fn_80310908(c) != 0;
}

void fn_8006BB38(Body *b, void *p)
{
    PropertyValue value(p);
    fn_8032A318(b, 1, value);
}

void fn_8006BBA0(Body *b, void *p)
{
    PropertyValue value(p);
    fn_8032A318(b, 2, value);
}

int fn_8006BC08(Body *b)
{
    return fn_80436294(fn_8032A2B8(b, 2));
}

void fn_8006BC68(Body *b, Ent *e)
{
    PropertyValue value(gameThing_GetHandle(*e));
    fn_8032A318(b, 3, value);
}

int fn_8006BCDC(Body *b)
{
    if (!fn_80436294(fn_8032A2B8(b, 3)))
        return 0;
    return fn_80436820(fn_8032A24C(b, 3));
}

Ent *fn_8006BD78(Body *b)
{
    if (!fn_80436294(fn_8032A2B8(b, 3)))
        return 0;
    return gameThing_FromHandle(fn_80436820(fn_8032A24C(b, 3)));
}

void fn_8006BE20(Body *b, int v)
{
    PropertyValue value(v);
    fn_8032A318(b, 4, value);
}

void fn_8006BE88(Body *b, int a, int c)
{
    if (fn_8043C074(b)) {
        if (fn_80436964()) {
            PhysEvent ev;
            ev.type = 1;
            ev.body = b;
            ev.f40 = a;
            ev.f44 = c;
            fn_8006C304(&ev);
        } else {
            fn_8006BF30(b, a, c);
        }
    }
}

void fn_8006BF30(Body *b, int a, int c)
{
    if (!fn_8043C074(b))
        return;
    if (!fn_80436294(fn_80317960(*b))) {
        fn_803256E4(lbl_8066B834, b, a != 0, c == 0);
        fn_80317C60(*b);
    } else {
        fn_80324D5C(lbl_8066B834, c != 0, c == 0);
    }
}

void fn_8006C028(Vector *out, ContactAddedEvent *event, int second, int flip)
{
    fn_80434BA4(out, fn_804366AC(event->point));
    if ((second && !flip) || (!second && flip))
        fn_80433FFC(out);
}

int fn_8006C0C0(void *event, int side)
{
    void *collidable = fn_8043E3AC(event, side);
    Body *body = (Body *)fn_804367A8(fn_80436754(collidable));
    HkObject *shape = fn_8043E34C(event, side);
    if (fn_80435340(fn_8032A228(*body))->GetType() == 0x18) {
        unsigned short material;
        if (fn_8008A624(fn_80434ED0(fn_80435340(fn_8032A228(*body))), fn_8043D82C(collidable), &material))
            return material;
    }
    Ent *e = fn_80436900(body);
    if (e && gameThing_HasModel(e))
        return fn_8009ABC0(gameThing_AsModel(e));
    return 0;
}

int fn_8006C240(Body *b)
{
    return fn_8031903C(b) == 6 && !fn_80319184(b);
}

void fn_8006C2A8(int type, Body *b)
{
    PhysEvent ev;
    ev.type = type;
    ev.body = b;
    fn_8006C304(&ev);
}

void fn_8006C304(PhysEvent *ev)
{
    PhysEvent *p;
    unsigned int i;
    for (i = 0; i < lbl_8066B850; i++) {
        p = &lbl_80544F20[i];
        if (p->body == ev->body && p->type == ev->type)
            return;
    }
    if (lbl_8066B850 >= 0x80)
        return;
    p = &lbl_80544F20[lbl_8066B850];
    lbl_8066B850++;
    memcpy(p, ev, sizeof(PhysEvent));
}

void fn_8006C3F0(int type, Body *b)
{
    PhysEvent *p;
    unsigned int i;
    for (i = 0; i < lbl_8066B850; i++) {
        p = &lbl_80544F20[i];
        if (p->body != b)
            continue;
        if (p->type == type) {
            p->type = 0;
            continue;
        }
        if (p->type == 9)
            continue;
        if (type == 3) {
            p->type = 0;
            continue;
        }
    }
}

void fn_8006C4C4()
{
    PhysEvent *p;
    unsigned int i;
    for (i = 0; i < lbl_8066B850; i++) {
        p = &lbl_80544F20[i];
        switch (p->type) {
        case 0:
            break;
        case 1:
            fn_8006BE88(p->body, p->f40, p->f44);
            break;
        case 2:
            fn_8006B7DC(p->body);
            break;
        case 3:
            fn_8006B8D8(p->body);
            break;
        case 4: {
            Prop *prop = (Prop *)gameThing_FromHandle(p->handle);
            if (prop && gameThing_IsProp(prop))
                fn_800695B4(*prop, p->entry, p->part, 0);
            break;
        }
        case 5:
            fn_800662CC(p->body, 1);
            break;
        case 6:
            fn_800662CC(p->body, 0);
            break;
        case 7:
            fn_80319204(p->body, *(Vec4 *)p->pos);
            break;
        case 8:
            fn_80319204(p->body, *(Vec4 *)p->pos);
            fn_80319250(p->body, *(Quat *)p->rot);
            break;
        case 9: {
            Ent *e = gameThing_FromHandle(p->handle);
            if (e)
                gameThing_Disable(e, p->f58);
            break;
        }
        case 10: {
            Prop *prop = (Prop *)gameThing_FromHandle(p->handle);
            if (prop && gameThing_IsProp(prop))
                fn_800A22CC(prop, p->part, p->f48, p->f4C, p->f50, 0);
            break;
        }
        case 11: {
            Ent *e = gameThing_FromHandle(p->handle);
            if (e)
                fn_8006668C(*e, p->value);
            break;
        }
        }
    }
    lbl_8066B850 = 0;
}

int fn_8006C7C0(Ent *e)
{
    PhysEvent *p;
    unsigned int i;
    for (i = 0; i < lbl_8066B850; i++) {
        p = &lbl_80544F20[i];
        if (p->type == 9 && p->handle == gameThing_GetHandle(*e))
            return 1;
    }
    return 0;
}

void fn_8006C878(register void *self, ContactAddedEvent *event)
{
    if (event->type != 1)
        return;
    if (lbl_8066B86C)
        return;
    lbl_8066B858 = 1;
    Ent *e = fn_80436900(event->body);
    if (!e)
        e = fn_8006BD78(event->body);
    if (e && !(e->flags & 0x1000000))
        e->vB8(event, event->body == fn_804367A8(fn_80436754(event->collidable)));
    lbl_8066B858 = 0;
}

void fn_8006C9A8(register void *self, ContactRemovedEvent *event)
{
    if (event->id == 0xFFFF)
        return;
    lbl_8066B858 = 1;
    Ent *e = fn_80436900(event->body);
    if (!e)
        e = fn_8006BD78(event->body);
    if (e && !(e->flags & 0x1000000))
        e->vC0(event, event->body == event->first);
    lbl_8066B858 = 0;
}

Flag fn_8006CAC0(register Filter *self, Collidable &a, Collidable &b)
{
    Ent *entA = fn_80436900(fn_804367A8(&a));
    Ent *entB = fn_80436900(fn_804367A8(&b));
    Body *bodyA = entA ? entA->vB0() : 0;
    Body *bodyB = entB ? entB->vB0() : 0;
    Collidable &rootA = bodyA ? *fn_8032A228(*bodyA) : a;
    Collidable &rootB = bodyB ? *fn_8032A228(*bodyB) : b;
    if (&rootA == &rootB)
        return Flag(0);
    if (!fn_80436294(fn_80380E38(&self->always, &rootA, &rootB)))
        return Flag(1);
    if (fn_804367D8(&rootA) == 1 && fn_804367D8(&rootB) == 1 && fn_80436294(fn_80317970(*(Body *)fn_804367A8(&rootA)))
        && fn_80436294(fn_80317970(*(Body *)fn_804367A8(&rootB))))
        return Flag(0);
    if (!(lbl_8066B85C & 1) && fn_80070104(self, entA, fn_8006BD78((Body *)fn_804367A8(&a))))
        return Flag(0);
    if (fn_80070104(self, entB, fn_8006BD78((Body *)fn_804367A8(&b))))
        return Flag(0);
    if (!fn_80436294(fn_8007852C(self->named, &rootA, &rootB)))
        return Flag(0);
    if (!fn_80436294(fn_80380E38(&self->off, &rootA, &rootB)))
        return Flag(0);
    if (!fn_80436294(fn_803803E0(self->layers, &rootA, &rootB)))
        return Flag(0);
    return Flag(1);
}

void fn_8006CF00(register Filter *self, Body *b)
{
    fn_80078710(self->named, b);
    fn_80076194(&self->off, b);
    fn_80076194(&self->always, b);
}

void fn_8006CF6C(register Filter *self, Body *from, Body *to)
{
    fn_800787C0(self->named, from, to);
    fn_800762D0(&self->off, from, to);
    fn_800762D0(&self->always, from, to);
}
}
