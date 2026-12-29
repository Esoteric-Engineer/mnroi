// Collision queries (docs/collision.md rows 2-10). simCastList maps a lowercased CASTID to an entity.

inline int sn_return_decl(int a) { return a; }

#define MIN(a, b) (!((a) > (b)) ? (a) : (b))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

class Vector4
{
public:
    float v[4];
    Vector4(void *v) __asm__("fn_804362D4"); // (x, y, z, 0)
} __attribute__((aligned(8)));

class Vector
{
public:
    float v[4];
    Vector();
    Vector(const Vector &v) __asm__("fn_80436370");
    void zero() __asm__("fn_804363B8");
    void scale(float s) __asm__("fn_80436454");
    void addScaled(float s, const Vector *v) __asm__("fn_804364BC");
    float dot(const void *v) __asm__("fn_80436548");
    float length() __asm__("fn_804365A0");
    void normalize() __asm__("fn_80436610");
    void set(const void *v) __asm__("fn_80434BA4");
    void add(const Vector *v) __asm__("fn_804363F0");
    void copy(const void *v) __asm__("fn_8043632C");
    void copy3(const void *v) __asm__("fn_80436878");
} __attribute__((aligned(8)));

class Point
{
public:
    float v[4];
    Point() __asm__("fn_80434988");
    void sub(const void *a, const void *b) __asm__("fn_804349B0");
    float length() __asm__("fn_804365A0");
} __attribute__((aligned(8)));

struct Flag { // returned by value
    signed char v;
    bool test() __asm__("fn_80436294");
};

class RayBody;

class Component
{
public:
    char pad0[0x10];
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void castRay(RayBody *ray, unsigned int mask, int *testBody); // +0x20
};

class Matrix
{
public:
    float m[4][4];
    Matrix() __asm__("fn_8042D7B0");
} __attribute__((aligned(8)));

struct Box {
    Vector min;
    Vector max;
    Box() __asm__("__7Segment");
};

class Vec2
{
public:
    float v[2];
    Vec2() __asm__("Vec2_Init");
};

struct SurfaceVertex {
    float pos[3];
    int color; // +0xC
    Vec2 uv;
};

struct Ent {
    char pad0[0x2C];
    unsigned int thingFlags;   // +0x2C
    char pad30[0x44 - 0x30];
    float radius;              // +0x44
    char pad48[4];
    float height;              // +0x4C
    Box bounds;                // +0x50
    char pad70[8];
    Matrix matrix;             // +0x78
    char padB8[0xDC - 0xB8];
    char castId[0x20];         // +0xDC
    char padFC[0x158 - 0xFC];
    Component *components;     // +0x158
    unsigned char *sectorIds;  // +0x15C
    unsigned char sectorCount; // +0x160
    char pad161[0x178 - 0x161];
    unsigned int physicsFlags; // +0x178
};

class Body;

struct Actor : Ent {
};

struct ProjectileBase {
    int pad;
};

struct Projectile : ProjectileBase {
};

struct Controller {
    char pad0[0x418];
    float rage; // +0x418
};

struct ActorController : Controller {
};

struct Sector;

struct QueryResult {
    int kind;
    Ent *object;    // +0x4
    char pad8[0x18];
    float distance; // +0x20
    char pad24[0xC];
    QueryResult() __asm__("__13VectorHolderB");
} __attribute__((aligned(8)));

class Query
{
public:
    Vector center;
    Vector v10;
    float f20;                // +0x20
    float radius;
    unsigned int flags;       // +0x28
    Sector *sector;
    Ent *skip;                // +0x30
    int pad34;
    unsigned int next;        // +0x38
    QueryResult results[128]; // +0x40
    int count;                // +0x1840
    int f1844;
    unsigned int skipKinds;   // +0x1848
    Query();
};

// Query with its constructor called by the name other units use
class SectorQuery : public Query
{
public:
    SectorQuery() __asm__("fn_8004E9C8");
};

struct Plane {
    float normal[3];
    float d;
};

struct Portal {
    char pad0[8];
    Sector *other;     // +0x8
    char padC[4];
    Vector verts[4];   // +0x10
    Vector normal;     // +0x50
    char pad60[0x10];
};

struct SectorModel {
    char pad0[0x12];
    unsigned char vertexSet;    // +0x12
    char pad13[0xD];
    Box bounds;                 // +0x20
    char pad40[0xC];
    int firstIndex;             // +0x4C
    int firstVertex;
    int pad54;
    unsigned short stripCount;  // +0x58, in indices
    unsigned short listCount;
    char pad5C[0x14];
};

struct Sector {
    char pad0[4];
    unsigned int flags;        // +0x4
    char pad8[0x14 - 0x8];
    unsigned short modelCount; // +0x14
    unsigned char portalCount; // +0x16
    unsigned char planeCount;  // +0x17
    SectorModel *models;       // +0x18
    Portal *portals;           // +0x1C
    Plane *planes;             // +0x20
    Ent *entities;             // +0x24
    char pad28[0x54 - 0x28];
    unsigned short *indices;   // +0x54
    char pad58[0xD8 - 0x58];
    int stamp;                 // +0xD8
    int walkStamp;             // +0xDC
    int seenFrame;             // +0xE0
    char padE4[0x1C0 - 0xE4];
};

struct SharedBody {
    char pad0[0x60];
    int stamp;  // +0x60
    char pad64[4];
    Body *body; // +0x68
};

struct World {
    char pad0[0xC];
    unsigned int sectorCount; // +0xC
    char pad10[0x12C - 0x10];
    Sector *sectors;     // +0x12C
    Ent *lists[3];       // +0x130
    char pad13C[0x14C - 0x13C];
    SharedBody **shared; // +0x14C
};

struct CastEntry {
    char *name;
    int handle;
};

struct Placement {
    char pad0[0x30];
    void *object;       // +0x30
    int triangle;       // +0x34
    char pad38[4];
    unsigned int sound; // +0x3C
    Placement();
};

class Segment
{
public:
    char d[0x40];
    Segment(void *from, void *dir, float length) __asm__("__12VectorTriplePvT1f");
} __attribute__((aligned(8)));

class RayBody
{
public:
    char d[0x88];
    virtual int addHit(Placement *hit);
    virtual int hitHandle(); // +0x10
};

class NearestRay : public RayBody
{
public:
    char pad8C[0xD0 - 0x8C];
    NearestRay(void *segment) __asm__("__5BodyBPv");
} __attribute__((aligned(8)));

class FirstRay : public RayBody
{
public:
    char pad8C[0xD0 - 0x8C];
    FirstRay(void *segment) __asm__("__5BodyAPv");
} __attribute__((aligned(8)));

class CallbackRay : public RayBody
{
public:
    char pad8C[0xF0 - 0x8C];
    CallbackRay(void *segment, int callback, int context, bool stop) __asm__("__5BodyCPviii");
} __attribute__((aligned(8)));

struct MeshCollector {
    float fraction;
    const void *vptr;
    RayBody *ray;  // +0x8
    int padC;
    Placement hit; // +0x10
    int part;      // +0x50
};

struct NearMiss {
    int handle;
    char pad4[0xC];
    Vector pos; // +0x10
};

class PropertyValue
{
public:
    int type;
    int value;
};

class ShapeDataPair
{
public:
    Vector from;
    Vector to;
    char pad20[0x10];
    ShapeDataPair();
};

class ShapeData
{
public:
    char pad0[0x10];
    int key;        // +0x10
    float fraction; // +0x14
    char pad18[8];
    ShapeData();
};

class CollisionShape
{
public:
    virtual void v08();
    virtual void v10();
    virtual int GetType(); // +0x18
    virtual void v20();
    virtual void v28();
    virtual Flag castRay(ShapeDataPair *ends, ShapeData *result); // +0x30
};

class ShapeContainer
{
public:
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
    virtual CollisionShape *getChild(int key, void *buffer); // +0x58
};

class ContainerShape
{
public:
    ShapeContainer *container() __asm__("fn_802E85B4");
};

class MeshShape : public ContainerShape
{
public:
    int pad;
};

class Shape;

class HkReferenced
{
public:
    virtual ~HkReferenced();
};

class Phantom : public HkReferenced
{
public:
    char d[0x12C];
    static void *operator new(unsigned size) __asm__("fn_80321FE0");
    Phantom(CollisionShape *shape, const void *transform, int filter) __asm__("fn_80322F78");
    virtual ~Phantom();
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
    virtual void Query(Shape *collector); // +0x70
    Flag flag() __asm__("fn_8032A230");
};

class BodyBase
{
public:
    PropertyValue GetProperty(int type) __asm__("fn_8032A24C");
};

class Body : public BodyBase
{
public:
    Flag flag() __asm__("fn_80317960");
};

struct Constraint;

struct BoneBody {
    Body *body;
    char pad4[0x20];
};

struct RagdollBody : BoneBody {
    float blend;
};

struct ConstraintComponent {
    char pad0[0x60];
    BoneBody bodies[15];  // +0x60
    unsigned short count; // +0x27C
};

struct Ragdoll {
    Ent *entity;
    char pad4[0x1C];
    RagdollBody bodies[18]; // +0x20
    unsigned short count;   // +0x2F0
};

struct Kind {
    virtual void s0();
    virtual void s1();
    virtual int kind();
};

struct Filter {
    virtual Flag accept(void *sub, void *id);
};

struct Base8 {
    int a;
    int b;
};

struct Mgr : Base8, Filter {
};

struct Hit {
    char pad[0x20];
    void *a; // +0x20
    void *b; // +0x24
};

class Shape
{
public:
    float x;          // +0x0, distance of the nearest accepted hit
    const void *vptr; // +0x4
    unsigned int flags; // +0x8
    Body *ignore0;    // +0xC
    Body *ignore1;    // +0x10
    Placement *sink;  // +0x14
    char pad18[8];
    Vector v20;       // +0x20
    Vector v30;       // +0x30
    int blocked;      // +0x40
    char pad44[0xC];
    Vector v50;       // +0x50, summed push-out
    unsigned int count; // +0x60

    void reset(float tol);
    void addHit(Hit *hit);
};

int lbl_8066B7C0 = 0;
int lbl_8066B7C4 = 0;
void *lbl_8066B7C8 = 0;
unsigned int lbl_8066B7CC = 0;
int lbl_8066B7D0 = 0;
int lbl_8066B7D4 = 0;
int lbl_8066B7D8 = 0;
int lbl_8066B7DC = 0;
int lbl_8066B7E0 = 0;
unsigned short lbl_8066B7E4 = 0;
unsigned short lbl_8066B7E6 = 0;
unsigned short lbl_8066B7E8 = 0;

// The two axes to project on, by the normal's longest one
int lbl_804CA504[3][2] = { { 2, 1 }, { 0, 2 }, { 1, 0 } };

extern "C" {

extern CastEntry lbl_8053F3E0[128];

void *Hashtable_Create(int capacity, const char *name);
void Hashtable_Destroy(void *table, int a);
void *Hashtable_Find(void *table, const char *name);
int Hashtable_Add(void *table, const char *name, void *item);
void Hashtable_Remove(void *table, const char *name);
Ent *gameThing_FromHandle(int handle);
int gameThing_GetHandle(Ent *e);
Ent *fn_800B1AC4(Ent *e);
char *strncpy(char *dst, const char *src, unsigned int n);
char *strlwr(char *s);
int strcmp(const char *a, const char *b);

extern Mgr *lbl_8066B83C;
extern void *lbl_8066B834;
extern unsigned int lbl_8066B85C;
extern Shape lbl_8053F8F0;
extern char lbl_80552110[];

int Physics_IsLocked();
void *fn_80322460(Phantom *phantom);
void fn_80322470(Phantom *phantom, const Vector4 &pos, float t);
void fn_80327378(void *world, Phantom *phantom);
void fn_80327934(void *world, Phantom *phantom);
void *fn_80318E84(Body *b);
void fn_8031929C(Body *b, void *pos);
Kind *fn_80317940(Body *b);
int fn_8006BCDC(Body *b);
Ent *fn_80436900(Body *b);
void fn_80436E44(void *self);
float fn_80436F10(void *self);
void *fn_80436658(void *transform);
void *fn_80436684(void *hit);
void *fn_804366AC(void *hit);
float fn_804366D8(void *hit);
void *fn_80436754(void *p);
int fn_804367D8(void *p);
void fn_80437300(Placement *sink, void *id, Vector *a, Vector *b, float d);
int gameThing_IsProp(Ent *e);
int gameThing_IsPlayerChar(Ent *e);
Ent *gameThing_AsPlayerChar(Ent *e);
void *fn_80085AF0(Ent *actor);
Ent *fn_800945E4(void *game);
int fn_800B1048(Ent *e);
int fn_800B2084(Ent *e);
int fn_800B20B4(Ent *e);
int fn_800B21D4(Ent *e);
int fn_800B2264(Ent *e);
int fn_800B22F4(Ent *e);
int fn_804371C0(Placement &hit);
Body *fn_804367A8(void *collidable);
int fn_80436820(const PropertyValue &v);
CollisionShape *fn_80435340(void *collidable);
void *fn_80434ED0(CollisionShape *shape);
void *fn_8032A228(Body *b);
const void *fn_80318EA8(Body *b);
int fn_8008A624(void *mesh, int key, unsigned short *out);
int gameThing_HasModel(Ent *e);
Ent *gameThing_AsModel(Ent *e);
unsigned int fn_8009ABC0(Ent *model);

extern NearMiss lbl_8053F840[4];
extern char lbl_8053F8C0[];
extern char lbl_805528F0[];
extern char lbl_8052F060[];
extern int lbl_805431A0[11];
extern char lbl_80549F30[];
extern Vector lbl_80593DE0; // up
extern Vector lbl_80593DF0; // down

int List_Count(void *list);
void *List_Get(void *list, int i);
void Vector_Sub(void *out, const void *a, const void *b);
void Vector_Copy(void *out, const void *v);
float Vector_NormalizeLen(void *v);
World *fn_80430050(void *p);
World *fn_80430BA0(Sector *sector);
void fn_804378CC(World *world);
Body *fn_80436D5C(World *world);
Body *fn_80436ABC(Sector *sector);
Sector *fn_8004DD38(World *world, void *pos);
Sector *fn_8004DCA0(Sector *sector, void *pos);
int fn_8043798C(Portal *p);
void *fn_80437960(Portal *p);
int fn_801BAF48(void *from, void *dir, float length, void *verts, void *normal);
float fn_801BB7EC(void *p0, void *p1, void *q0, void *q1, void *outP, void *outQ);
void *fn_80434EA8(RayBody *ray);
void *fn_80437378(RayBody *ray);
void *fn_804370E8(void *segment);
void *fn_80437110(void *segment);
void *fn_80434D88(void *segment);
float fn_8043713C(void *segment);
int fn_804373A4(RayBody *ray);
int fn_804373D0(RayBody *ray);
void fn_80437B60(Body *body, RayBody *ray, int arg);
void fn_80437E50(Body *body, RayBody *ray, int arg);
int fn_80437A94(Ent *e, unsigned int mask);
int fn_80437AC0(RayBody *ray, unsigned int mask, Body *skip, Sector *sector, int skipHandle, int unused);
Placement *fn_8043745C(FirstRay *ray);
Placement *fn_804374E8(NearestRay *ray);
Placement *fn_80437514(CallbackRay *ray);
Component *fn_8043684C(Component *c);
Component *HitRegions_Find(Ent *e);
Body *fn_800B24AC(Ent *e);
int fn_800B13A8(Ent *e);
Ent *fn_800B1CF4(Ent *e);
Sector *fn_800B1CC8(Ent *e);
Vector *fn_800B1724(Ent *e);
float fn_800B2670(Ent *e);
float gameThing_GetHeight(Ent *e);
void Vector_AddScaled(void *out, const void *a, const void *b, float s);
void Vector_AddScaledTo(void *v, const void *b, float s);
void Vector_Scale(void *out, const void *v, float s);
void Vector_Cross(void *out, const void *a, const void *b);
float *fn_8042FB28(Vector *v);
float *fn_804304CC(Vector *v);
void fn_80433FC0(float *out, const float *v);
void fn_80435530(Vector *v, float s);
float fn_80434E0C(Placement *hit);
Vector *fn_80437168(Placement *hit);
int fn_80437194(Placement *hit);
void fn_80437210(Placement *hit, void *collidable, void *segment, ShapeData *data, int part, int sound);
int fn_80436728(void *collidable);
MeshShape *fn_80435340M(void *collidable) __asm__("fn_80435340");
void fn_8037E388(Vector *out, int transform, const Vector4 &v);
void fn_80436F94(MeshCollector *self);
int fn_80066538(Body *b);
int fn_800B0F88(Ent *e);

int fn_8004AD30(Ent *e, void *from, void *to, Vector *nearest);
int fn_8004E4B4(Query *query, Vector *center, float radius, Sector *sector);
int fn_8004E048(Ent *e, Vector *center, float radius);
Vector *fn_80437034(Query *query);
float fn_8043705C(Query *query);
Sector *fn_80437088(Query *query);
void fn_80434420(Matrix *out, Matrix *m);
void Vector_TransformPoint(Vector *out, const Vector *v, const Matrix *m);
int fn_804361FC(Box *box, Vector *point);
int fn_800B0BEC(Ent *e);
int gameThing_IsActor(Ent *e);
Actor *gameThing_AsActor(Ent *e);
int gameThing_IsProjectile(Ent *e);
Projectile *gameThing_AsProjectile(Ent *e);
Ent *gameThing_AsProp(Ent *e);
Ent *fn_8009ACC0(ProjectileBase &projectile);
int fn_80084C80(Actor *a, Actor *b);
void *fn_80085B1C(Ent *actor);
int fn_80085EBC(Actor *actor);
void fn_80086A2C(Actor *actor, float rage);
int fn_80095608(Ent *e);
void fn_80099F7C(Ent *model, int a, int b);
ActorController *Actor_GetController(Ent *actor);
int Controller_GetState(Controller &controller);
int Controller_IsInvulnerable(Controller &controller);
int fn_80426AB0(void *game);
void *fn_8043289C(void *game);
void fn_8003DBF0(void *camera, int time, float strength, int a);
void fn_800D9D68(Ent *victim, const char *effect, Ent *cause, float damage, float radius, float maxRadius, float falloff, int flags);
void fn_80130F88(void *player, Actor *victim);
float fn_8002FD50(Actor *victim, Ent *source, int kind, int type, float damage, Vector *center, Vector *dir, unsigned int flags, int a, float b, int *blocked, int c, int d, int e);
int fn_80393D0C(Ent *e, const char *effect, int a, int b);
void fn_8009E998(Projectile *projectile, Ent *source, int kind, int type, float damage, Vector *center, Vector *dir, float a);
void fn_800A2F94(Ent *prop, Ent *source, int kind, int type, float damage, Vector *center, Vector *dir, float a, int b);
void Physics_ApplyImpulse(Ent *e, Vector *impulse, int timesMass, int regions, void *at);
void fn_80066F74(Ent *e, Vector *impulse, int timesMass);
void fn_80069444(Ent *e, Vector *center, float radius, float push);
int List_IndexOf(void *list, void *item);
void List_Add(void *list, void *item);
void List_Remove(void *list, void *item);
float Vector_Dot(const void *a, const void *b);
void Vector_Set(Vector *v, float x, float y, float z);
int fn_800B1318(Ent *e);
void fn_80436100(Vector *v, Matrix *m);
int fn_80436AE8(Sector *sector, Vector *point);
int fn_80436BAC(Sector *sector, Vector *from, Vector *dir, float *length);

void *fn_8042FA34();
void fn_804379BC(void *profiler, int section);
void fn_804379E0(void *profiler, int section, int a);
Constraint *fn_80437A08(BoneBody *item);
int ConstraintDef_IgnoresForces(Constraint *constraint);
int fn_80060DB8(Constraint *constraint);
float Vector_Distance(const void *a, const void *b);
int fn_801BA900(Vector *a, float ra, Vector *b, float rb, float *distance);
int fn_801BA9A4(Vector *a, float ra, Vector *b, float rb, float hb, float *distance);
int fn_801BA588(Vector *center, float radius, Matrix *matrix, Box *box, float *distance);
int fn_801BAAC4(Vector *a, float ra, Vector *b, float rb, float hb);
int fn_801BA784(Vector *center, float radius, Matrix *matrix, Box *box);

void qsort(void *base, unsigned int n, unsigned int size, int (*compare)(const void *, const void *));
int fn_8042FA58(QueryResult *result);
void fn_80438044(Query *query, Vector *center, float radius, Sector *sector);
int fn_8043810C(Query *query, Ent *e);
int fn_80437784(Query *query, Sector *sector);
void fn_80437758(Query *query, Sector *sector);
void fn_80437540(Query *query, Sector *sector, float distance);
void fn_8043764C(Query *query, Ent *e, float distance);
int fn_80437004(Query *query);
void fn_804370B4(Query *query);
extern int lbl_8066C7D8 __attribute__((section(".sbss"))); // the frame counter

Sector *fn_8042F1C4(QueryResult *result);
int fn_8042F2C8(SectorModel *model);
void *fn_8042F2FC(SectorModel *model);
int fn_80236274(void *material);
int fn_80436068(Box *a, Box *b);
void fn_804369DC(Sector *sector, Vector *out, int set, int vertex);
int fn_80436A54(Sector *sector, int set, int vertex);
void fn_80436000(void *out, Vector *v, Vector *dir, float s);
void Vec2_Copy(Vec2 *out, const Vec2 *v);
void Vector_Add(void *out, const void *a, const void *b);
void Vector_Normalize(Vector *v);
double __ieee754_sqrt(double x);
void __10ShapeBaseB(void *self);
void __9Placement(Placement *self);
void __12VectorHolder(NearMiss *self);
void __5Shape(Shape *self);
void __10BoundsLink(SurfaceVertex *self);
void List_Init(void *list, int capacity, float grow);
void List_Destroy(void *list, int inChrg);
void fn_80435E28(MeshCollector *self, int inChrg);
void fn_80435F1C(Shape *self, int inChrg);
MeshCollector *fn_800502D8(MeshCollector *self);

extern const char lbl_804F3260[]; // MeshCollector's vtable
extern MeshCollector lbl_8053F7E0;
extern SurfaceVertex lbl_8053F960[600];

int fn_8004E75C(Query *query, Vector *center, float radius, Sector *sector);
int fn_8004D458(Vector *point, float radius, Sector *sector);
int fn_8004D564(Matrix *matrix, Box *box, Sector *sector);
void fn_80048814(World *world);
int fn_80049474(Phantom *phantom, unsigned int flags, Body *skip0, Body *skip1, float tolerance, Placement *out);
int fn_80048EBC(Phantom *phantom, void *pos, unsigned int flags, Body *skip0, Body *skip1, float tolerance, Placement *out);

int fn_80048518()
{
    if (lbl_8066B7C0)
        return 0;
    lbl_8066B7C0 = 1;
    return 1;
}

int fn_80048558(World *world)
{
    lbl_8066B7C8 = Hashtable_Create(0x80, "simCastList");
    if (!lbl_8066B7C8)
        return 0;
    lbl_8066B7CC = 0;
    lbl_8066B7C4 = 1;
    fn_80048814(world);
    return 1;
}

void fn_800485D4()
{
    if (lbl_8066B7C8) {
        Hashtable_Destroy(lbl_8066B7C8, 0);
        lbl_8066B7C8 = 0;
    }
    lbl_8066B7C4 = 0;
}

Ent *fn_80048628(const char *castId)
{
    char name[0x20];
    CastEntry *entry;

    strncpy(name, castId, sizeof(name));
    name[sizeof(name) - 1] = 0;
    strlwr(name);
    entry = (CastEntry *)Hashtable_Find(lbl_8066B7C8, name);
    if (entry)
        return gameThing_FromHandle(entry->handle);
    else
        return 0;
}

int fn_800486C4(Ent *e)
{
    if (lbl_8066B7CC >= 128)
        return 0;
    lbl_8053F3E0[lbl_8066B7CC].name = e->castId;
    lbl_8053F3E0[lbl_8066B7CC].handle = gameThing_GetHandle(e);
    if (!Hashtable_Add(lbl_8066B7C8, e->castId, &lbl_8053F3E0[lbl_8066B7CC]))
        return 0;
    lbl_8066B7CC++;
    return 1;
}

int fn_800487A8(Ent *e)
{
    if (e) {
        if (lbl_8066B7C8)
            Hashtable_Remove(lbl_8066B7C8, e->castId);
        fn_800486C4(e);
    }
    return 1;
}

void fn_80048814(World *world)
{
    Ent *e;

    for (e = world->lists[0]; e; e = fn_800B1AC4(e)) {
        if (strcmp(e->castId, ""))
            fn_800486C4(e);
    }
    for (e = world->lists[1]; e; e = fn_800B1AC4(e)) {
        if (strcmp(e->castId, ""))
            fn_800486C4(e);
    }
    for (e = world->lists[2]; e; e = fn_800B1AC4(e)) {
        if (strcmp(e->castId, ""))
            fn_800486C4(e);
    }
}

// No code reads it
__asm__(".section .rodata\n\t.balign 4\n\t.asciz \"invalid\"\n\t.text");

Body *fn_80048958(register Placement &hit)
{
    if (fn_804371C0(hit))
        return fn_804367A8(hit.object);
    else
        return 0;
}

int fn_800489BC(register Placement &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(0);
        return fn_80436820(value);
    } else
        return fn_80436820(fn_804367A8(hit.object)->GetProperty(0));
}

Ent *fn_80048A74(register Placement &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(0);
        return gameThing_FromHandle(fn_80436820(value));
    } else
        return gameThing_FromHandle(fn_80436820(fn_804367A8(hit.object)->GetProperty(0)));
}

Ent *fn_80048B44(register Placement &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(3);
        return gameThing_FromHandle(fn_80436820(value));
    } else
        return gameThing_FromHandle(fn_80436820(fn_804367A8(hit.object)->GetProperty(3)));
}

unsigned int fn_80048C14(register Placement &hit, unsigned int fallback)
{
    if (hit.sound != -1)
        return hit.sound;
    if (fn_80435340(hit.object)->GetType() == 0x18) {
        unsigned short sound;
        if (fn_8008A624(fn_80434ED0(fn_80435340(hit.object)), hit.triangle, &sound))
            return sound;
    }
    Ent *e = fn_80048A74(hit);
    if (e && gameThing_HasModel(e))
        return fn_8009ABC0(gameThing_AsModel(e));
    return fallback;
}

Phantom *fn_80048D50(Body *body)
{
    return new Phantom(fn_80435340(fn_8032A228(body)), fn_80318EA8(body), 0);
}

int fn_80048DD0(Body *body, void *pos, unsigned int flags, Body *skip0, Body *skip1, float tolerance, Placement *out)
{
    if (Physics_IsLocked())
        return 0;
    Phantom *phantom = fn_80048D50(body);
    int hit = fn_80048EBC(phantom, pos, flags, skip0, skip1, tolerance, out);
    delete phantom;
    return hit;
}

int fn_80048EBC(Phantom *phantom, void *pos, unsigned int flags, Body *skip0, Body *skip1, float tolerance, Placement *out)
{
    if (Physics_IsLocked())
        return 0;
    fn_80322470(phantom, Vector4(pos), 0.0f);
    return fn_80049474(phantom, flags, skip0, skip1, tolerance, out);
}

} // extern "C"

void Shape::reset(float tol)
{
    fn_80436E44(this);
    x = tol;
    blocked = 0;
    count = 0;
    v50.zero();
}

void Shape::addHit(Hit *hit)
{
    void *obj;
    Body *body;

    if (fn_804366D8(hit) > x)
        return;
    obj = fn_804367D8(fn_80436754(hit->a)) == 2 ? hit->b : hit->a;
    if (fn_804367D8(fn_80436754(obj)) == 2)
        return;
    body = (Body *)(void *)fn_804367A8(fn_80436754(obj));
    if (body == ignore0 || body == ignore1)
        return;
    if (flags & 1) {
        register int skip = !body->flag().test() && fn_80317940(body)->kind() != 6;
        if (skip)
            return;
        if (fn_8006BCDC(body))
            return;
    }
    if (flags & 2) {
        Ent *e = fn_80436900(body);
        if (!(e && gameThing_IsProp(e)))
            return;
    }
    if (ignore1) {
        if (!lbl_8066B83C->accept(fn_8032A228(ignore1), fn_80436754(obj)).test())
            return;
    }
    if (flags & 0x80000000) {
        Vector n(*(Vector *)fn_804366AC(hit));
        float d = -fn_804366D8(hit);
        float p = n.dot(fn_80436684(hit));
        if (n.dot(&v20) < p) {
            n.scale(-1.0f);
            Point t;
            t.sub(fn_80436684(hit), &v30);
            d = t.length();
            d = d + 0.2f;
        }
        if (count) {
            Vector m(v50);
            m.normalize();
            if (n.dot(&m) < -0.2f) {
                blocked = 1;
                x = -3.4028235e38f;
                return;
            }
        }
        v50.addScaled(d, &n);
        count++;
        return;
    }
    x = -3.4028235e38f;
    if (sink) {
        Vector a;
        Vector b;
        a.set(fn_80436684(hit));
        b.set(fn_804366AC(hit));
        fn_80437300(sink, fn_80436754(obj), &a, &b, fn_804366D8(hit));
    }
}

extern "C" {

int fn_80049474(Phantom *phantom, unsigned int flags, Body *skip0, Body *skip1, float tolerance, Placement *out)
{
    if (Physics_IsLocked())
        return 0;
    if (!phantom->flag().test())
        fn_80327378(lbl_8066B834, phantom);
    lbl_8053F8F0.flags = flags;
    lbl_8053F8F0.ignore0 = skip0;
    lbl_8053F8F0.ignore1 = skip1;
    lbl_8053F8F0.sink = out;
    if (flags & 4)
        lbl_8066B85C |= 1;
    lbl_8053F8F0.reset(tolerance);
    phantom->Query(&lbl_8053F8F0);
    lbl_8066B85C &= ~1;
    fn_80327934(lbl_8066B834, phantom);
    return fn_80436F10(&lbl_8053F8F0) == -3.4028235e38f;
}

int fn_800495F8(Phantom *phantom, unsigned int flags, Body *skip0, Body *skip1, float tolerance, int *tries)
{
    lbl_8053F8F0.reset(tolerance);
    phantom->Query(&lbl_8053F8F0);
    if (!lbl_8053F8F0.count)
        return 1;
    if (lbl_8053F8F0.blocked)
        return 2;
    Vector push(lbl_8053F8F0.v50);
    push.scale(1.0f / lbl_8053F8F0.count);
    Vector pos(*(Vector *)fn_80436658(fn_80322460(phantom)));
    pos.add(&push);
    fn_80322470(phantom, *(Vector4 *)&pos, 0.0f);
    if (*tries) {
        --*tries;
        return fn_800495F8(phantom, flags, skip0, skip1, tolerance, tries);
    } else
        return 0;
}

int fn_800497CC(Body *body, void *pos, unsigned int flags, Body *skip0, Body *skip1, float tolerance, int tries)
{
    if (Physics_IsLocked())
        return 0;
    Phantom *phantom = fn_80048D50(body);
    fn_80327378(lbl_8066B834, phantom);
    lbl_8053F8F0.flags = flags | 0x80000000;
    lbl_8053F8F0.ignore0 = skip0;
    lbl_8053F8F0.ignore1 = skip1;
    lbl_8053F8F0.sink = 0;
    lbl_8053F8F0.v30.copy(fn_80318E84(body));
    lbl_8053F8F0.v20.copy3(pos);
    int left = tries;
    int result = fn_800495F8(phantom, flags, skip0, skip1, tolerance, &left);
    if (result == 1 && left == tries)
        result = 3;
    fn_8031929C(body, fn_80322460(phantom));
    fn_80327934(lbl_8066B834, phantom);
    delete phantom;
    return result;
}

int fn_80049984(Ent *e, unsigned int mask)
{
    if (fn_800B2264(e))
        return 0;
    if (fn_800B21D4(e))
        return mask & 0x80000;
    if (gameThing_IsPlayerChar(e) && fn_80085AF0(gameThing_AsPlayerChar(e))) {
        if (mask & 0x2000)
            return 1;
        if ((mask & 0x1000) && fn_800945E4(lbl_80552110) == e)
            return 1;
    }
    if ((mask & 0x10000) && fn_800B1048(e))
        return 0;
    if ((mask & 0x20000) && fn_800B20B4(e))
        return 1;
    if ((mask & 0x800000) && fn_800B22F4(e))
        return 0;
    unsigned int kinds = (mask & 0x5F) << 20;
    if (!kinds)
        return fn_800B2084(e);
    if (e->physicsFlags & kinds)
        return 1;
    return 0;
}

void fn_80049B54(Ent *e, RayBody *ray, unsigned int mask, Body *skip, int skipHandle)
{
    if (gameThing_GetHandle(e) == skipHandle)
        return;
    if (skip && fn_800B24AC(e) == skip)
        return;
    if (!fn_80049984(e, mask))
        return;
    int testBody = 1;
    Component *c;
    if (mask & 0x40000) {
        for (c = e->components; c; c = fn_8043684C(c)) {
            c->castRay(ray, mask, &testBody);
            if (fn_804373D0(ray))
                return;
        }
    } else if (mask & 0x100000) {
        c = HitRegions_Find(e);
        if (c)
            c->castRay(ray, mask, &testBody);
    }
    if (testBody && fn_800B24AC(e) && !fn_800B13A8(e)) {
        if (mask & 0x4000)
            fn_80437E50(fn_800B24AC(e), ray, 0);
        else
            fn_80437B60(fn_800B24AC(e), ray, 0);
        if (fn_804373D0(ray))
            return;
    }
    if ((mask & 0x3000000) && ray->hitHandle() != gameThing_GetHandle(e) && lbl_8066B7E6 < 4 && fn_80437A94(e, mask)) {
        if (fn_8004AD30(e, fn_804370E8(fn_80437378(ray)), fn_80437110(fn_80437378(ray)), &lbl_8053F840[lbl_8066B7E6].pos))
            lbl_8053F840[lbl_8066B7E6++].handle = gameThing_GetHandle(e);
    }
}

void fn_80049ED0(Sector *sector, RayBody *ray, unsigned int mask, Body *skip, int skipHandle)
{
    Ent *e;
    SharedBody *shared;
    Portal *portal;
    unsigned short i;

    sector->stamp = lbl_8066B7D0;
    for (e = sector->entities; e; e = fn_800B1CF4(e)) {
        fn_80049B54(e, ray, mask, skip, skipHandle);
        if (fn_804373D0(ray))
            return;
    }
    if (fn_80436ABC(sector)) {
        fn_80437B60(fn_80436ABC(sector), ray, 0);
        if (fn_804373D0(ray))
            return;
    }
    if (sector->flags & 0x1000000) {
        shared = fn_80430050(lbl_8052F060)->shared[0];
        if (shared->stamp != lbl_8066B7D0) {
            shared->stamp = lbl_8066B7D0;
            fn_80437B60(shared->body, ray, 0);
            if (fn_804373D0(ray))
                return;
        }
    }
    if (sector->flags & 0x2000000) {
        shared = fn_80430050(lbl_8052F060)->shared[1];
        if (shared->stamp != lbl_8066B7D0) {
            shared->stamp = lbl_8066B7D0;
            fn_80437B60(shared->body, ray, 0);
            if (fn_804373D0(ray))
                return;
        }
    }
    if (sector->flags & 0x4000000) {
        shared = fn_80430050(lbl_8052F060)->shared[2];
        if (shared->stamp != lbl_8066B7D0) {
            shared->stamp = lbl_8066B7D0;
            fn_80437B60(shared->body, ray, 0);
            if (fn_804373D0(ray))
                return;
        }
    }
    if (sector->flags & 0x8000000) {
        shared = fn_80430050(lbl_8052F060)->shared[3];
        if (shared->stamp != lbl_8066B7D0) {
            shared->stamp = lbl_8066B7D0;
            fn_80437B60(shared->body, ray, 0);
            if (fn_804373D0(ray))
                return;
        }
    }
    portal = sector->portals;
    for (i = 0; i < sector->portalCount; i++, portal++) {
        if (fn_8043798C(portal))
            continue;
        if (portal->other->stamp == lbl_8066B7D0)
            continue;
        if (fn_801BAF48(fn_804370E8(fn_80437378(ray)), fn_80434D88(fn_80437378(ray)), fn_8043713C(fn_80437378(ray)),
                        portal->verts, fn_80437960(portal))) {
            fn_80049ED0(portal->other, ray, mask, skip, skipHandle);
            if (fn_804373D0(ray))
                return;
        }
    }
}

int fn_8004A2FC(RayBody *ray, unsigned int mask, Body *skip, Sector *sector, int skipHandle, int unused)
{
    Sector *start;
    World *world;
    int i;
    int j;
    Ent *e;
    Body *body;

    if (!sector)
        start = fn_8004DD38(fn_80430050(lbl_8052F060), fn_804370E8(fn_80434EA8(ray)));
    else if (mask & 0x8000)
        start = fn_8004DCA0(sector, fn_804370E8(fn_80434EA8(ray)));
    else
        start = sector;
    if (!start)
        return 0;
    world = fn_80430BA0(start);
    fn_804378CC(world);
    lbl_8066B7DC = 1;
    lbl_8066B7E6 = 0;
    fn_80049ED0(start, ray, mask, skip, skipHandle);
    if (!fn_804373D0(ray) && fn_80436D5C(fn_80430050(lbl_8052F060)))
        fn_80437B60(fn_80436D5C(fn_80430050(lbl_8052F060)), ray, 0);
    for (i = 0; i < List_Count(lbl_805528F0); i++) {
        e = (Ent *)List_Get(lbl_805528F0, i);
        if (fn_800B1CC8(e)->stamp == lbl_8066B7D0)
            continue;
        for (j = 0; j < e->sectorCount; j++) {
            if (world->sectors[e->sectorIds[j]].stamp == lbl_8066B7D0)
                break;
        }
        if (j == e->sectorCount)
            continue;
        fn_80049B54(e, ray, mask, skip, skipHandle);
        if (fn_804373D0(ray))
            break;
    }
    for (i = 0; i < List_Count(lbl_8053F8C0); i++) {
        body = (Body *)List_Get(lbl_8053F8C0, i);
        e = fn_80436900(body);
        if (body == skip)
            continue;
        if (e && gameThing_GetHandle(e) == skipHandle)
            continue;
        if (e && !fn_80049984(e, mask))
            continue;
        if (mask & 0x4000)
            fn_80437E50(body, ray, 0);
        else
            fn_80437B60(body, ray, 0);
        if (fn_804373D0(ray))
            break;
    }
    lbl_8066B7DC = 0;
    if (mask & 0x3000000) {
        for (i = 0; i < lbl_8066B7E6; i++)
            e = gameThing_FromHandle(lbl_8053F840[i].handle);
    }
    lbl_8066B7D8 = 0;
    return fn_804373A4(ray);
}

int fn_8004A758(Vector *from, Vector *dir, float length, unsigned int mask, Placement *out, Body *skip, Sector *sector, int skipHandle, int unused)
{
    Segment segment(from, dir, length);
    NearestRay ray(&segment);
    int hit = fn_80437AC0(&ray, mask, skip, sector, skipHandle, unused);
    if (hit && out)
        *out = *fn_804374E8(&ray);
    return hit;
}

int fn_8004A8A4(Segment *segment, unsigned int mask, Placement *out, Body *skip, Sector *sector, int skipHandle, int unused)
{
    NearestRay ray(segment);
    int hit = fn_80437AC0(&ray, mask, skip, sector, skipHandle, unused);
    if (hit && out)
        *out = *fn_804374E8(&ray);
    return hit;
}

int fn_8004A9CC(Vector *from, Vector *dir, float length, unsigned int mask, Placement *out, Body *skip, Sector *sector, int skipHandle, int unused)
{
    Segment segment(from, dir, length);
    FirstRay ray(&segment);
    int hit = fn_80437AC0(&ray, mask, skip, sector, skipHandle, unused);
    if (hit && out)
        *out = *fn_8043745C(&ray);
    return hit;
}

int fn_8004AB18(Vector *from, Vector *dir, float length, int callback, int context, int stop, unsigned int mask, Placement *out, Sector *sector, int skipHandle, int unused)
{
    Segment segment(from, dir, length);
    CallbackRay ray(&segment, callback, context, stop);
    int hit = fn_80437AC0(&ray, mask, 0, sector, skipHandle, unused);
    if (hit && out)
        *out = *fn_80437514(&ray);
    return hit;
}

int fn_8004AC84(Vector *from, Vector *to, int unused, int skipHandle, unsigned int mask)
{
    Vector dir;
    Vector_Sub(&dir, to, from);
    float length = Vector_NormalizeLen(&dir);
    return fn_8004A9CC(from, &dir, length, mask, 0, 0, 0, skipHandle, unused);
}

int fn_8004AD30(Ent *e, void *from, void *to, Vector *nearest)
{
    Vector top;
    Vector_Copy(&top, fn_800B1724(e));
    top.v[2] += gameThing_GetHeight(e);
    float distance = fn_801BB7EC(from, to, fn_800B1724(e), &top, nearest, 0);
    return distance < fn_800B2670(e) * 1.25f;
}

int fn_8004AE10(Sector *sector, Vector *from, Vector *dir, float length, Sector *target, int walk)
{
    Portal *portal;
    unsigned short i;

    if (walk)
        sector->walkStamp = lbl_8066B7D4;
    else
        sector->stamp = lbl_8066B7D0;
    if (sector == target)
        return 0;
    portal = sector->portals;
    for (i = 0; i < sector->portalCount; i++, portal++) {
        if (fn_8043798C(portal))
            continue;
        if (walk && portal->other->walkStamp == lbl_8066B7D4)
            continue;
        if (!walk && portal->other->stamp == lbl_8066B7D0)
            continue;
        if (fn_801BAF48(from, dir, length, portal->verts, fn_80437960(portal))) {
            if (!fn_8004AE10(portal->other, from, dir, length, target, walk))
                return 0;
        }
    }
    return 1;
}

int fn_8004AFC8(Vector *from, Vector *dir, float length, Sector *sector, int search, int walk)
{
    Sector *start = sector;
    if (!start)
        start = fn_8004DD38(fn_80430050(lbl_8052F060), from);
    else if (search)
        start = fn_8004DCA0(sector, from);
    if (!start)
        return 0;
    Vector end;
    Vector_AddScaled(&end, from, dir, length);
    Sector *target = fn_8004DCA0(start, &end);
    if (!target)
        return 0;
    fn_804378CC(fn_80430BA0(start));
    if (walk)
        lbl_8066B7E0 = 1;
    else
        lbl_8066B7DC = 1;
    int blocked = fn_8004AE10(start, from, dir, length, target, walk);
    if (walk)
        lbl_8066B7E0 = 0;
    else
        lbl_8066B7DC = 0;
    return blocked;
}

int fn_8004B150(void *collidable, Segment *segment, Placement *out)
{
    ShapeDataPair ends;
    fn_8037E388(&ends.from, fn_80436728(collidable), Vector4(fn_804370E8(segment)));
    fn_8037E388(&ends.to, fn_80436728(collidable), Vector4(fn_80437110(segment)));
    ShapeData data;
    if (fn_80435340(collidable)->castRay(&ends, &data).test()) {
        if (out)
            fn_80437210(out, collidable, segment, &data, 0, -1);
        return 1;
    } else
        return 0;
}

int fn_8004B2DC(void *collidable, Segment *segment, int *key, Placement *out)
{
    ShapeDataPair ends;
    fn_8037E388(&ends.from, fn_80436728(collidable), Vector4(fn_804370E8(segment)));
    fn_8037E388(&ends.to, fn_80436728(collidable), Vector4(fn_80437110(segment)));
    ShapeData data;
    ShapeContainer *container = fn_80435340M(collidable)->container();
    CollisionShape *child = container->getChild(*key, lbl_80549F30);
    if (child->castRay(&ends, &data).test()) {
        data.key = *key;
        if (out)
            fn_80437210(out, collidable, segment, &data, 0, -1);
        return 1;
    } else
        return 0;
}

void fn_8004B4D8(register MeshCollector *self, RayBody *ray, int part)
{
    self->ray = ray;
    self->part = part;
    fn_80436F94(self);
}

void fn_8004B528(register MeshCollector *self, void *hit, ShapeData *data)
{
    fn_80437210(&self->hit, fn_80436754(hit), fn_80437378(self->ray), data, self->part, -1);
    if (self->ray->addHit(&self->hit))
        self->fraction = data->fraction;
    if (fn_804373D0(self->ray))
        self->fraction = 0.0f;
}

int fn_8004B60C(Body *body, Vector *from, Vector *dir, float length, Placement *out)
{
    Segment segment(from, dir, length);
    NearestRay ray(&segment);
    fn_80437B60(body, &ray, 0);
    if (out)
        *out = *fn_804374E8(&ray);
    return fn_804373A4(&ray);
}

int fn_8004B734(Vector *from, Vector *dir, float length, unsigned int mask, Body *skip, int *part, Placement *out, Sector *sector, int skipHandle)
{
    Segment segment(from, dir, length);
    NearestRay ray(&segment);
    unsigned int rayMask = mask;
    if (length < 50.0f)
        rayMask |= 0x4000;
    if (!(mask & 0x80000000))
        rayMask |= 0x100000;
    int hit = fn_8004A2FC(&ray, rayMask, skip, sector, skipHandle, 8);
    if (!hit) {
        if (part)
            *part = 0;
        return hit;
    }
    if (part) {
        *part = fn_80437194(fn_804374E8(&ray));
        if (!*part)
            *part = 1;
    }
    if (out)
        *out = *fn_804374E8(&ray);
    return fn_804373A4(&ray);
}

int fn_8004B940(Ent *e, Vector *dir, float *height, float up, float forward, float down, float extra)
{
    Vector pos;
    Placement hit;
    if (fn_8004A758(fn_800B1724(e), &lbl_80593DE0, up, 0x40041, 0, 0, 0, 0, 10))
        return 0;
    Vector_Copy(&pos, fn_800B1724(e));
    pos.v[2] += up;
    float distance;
    if (fn_8004A758(&pos, dir, forward, 0x40041, &hit, 0, 0, 0, 10))
        distance = fn_80434E0C(&hit) - 0.1f;
    else
        distance = fn_800B2670(e) + extra;
    if (distance < fn_800B2670(e))
        return 0;
    Vector_AddScaledTo(&pos, dir, distance);
    if (!fn_8004A758(&pos, &lbl_80593DF0, down, 0x40043, &hit, 0, 0, 0, 10))
        return 0;
    if (fn_80437168(&hit)->v[2] < 0.9f)
        return 0;
    Ent *ground = fn_80048A74(hit);
    if (ground && fn_800B0F88(ground))
        return 0;
    *height = pos.v[2] - fn_80434E0C(&hit);
    return 1;
}

int fn_8004BBA8(Body *body, Vector *pos, Vector *center, float radius, float push, int limit, Vector *velocity, Vector *spin)
{
    if (!fn_80066538(body))
        return 0;
    Vector dir;
    Vector_Sub(&dir, pos, center);
    float distance = Vector_NormalizeLen(&dir);
    if (distance == 0.0f)
        fn_80433FC0(fn_8042FB28(&dir), fn_804304CC(&lbl_80593DE0));
    if (body) {
        Placement hit;
        if (fn_8004B60C(body, center, &dir, distance, &hit))
            distance = fn_80434E0C(&hit);
        else
            distance = 0.0f;
    }
    if (limit && distance > radius)
        return 0;
    float falloff = 1.0f - distance / radius;
    float speed = falloff * push;
    if (speed < 0.0f)
        return 0;
    float half = speed * 0.5f;
    if (velocity) {
        Vector_Scale(velocity, &dir, speed);
        if (velocity->v[2] > 0.0f)
            velocity->v[2] = velocity->v[2] + half;
    }
    if (spin) {
        Vector_Cross(spin, &dir, &lbl_80593DE0);
        fn_80435530(spin, half);
    }
    return 1;
}

void fn_8004BDF4()
{
    lbl_8066B7E8 = 0;
}

void fn_8004BE18(int handle)
{
    if (lbl_8066B7E8 > 10)
        return;
    lbl_805431A0[lbl_8066B7E8++] = handle;
}

int fn_8004BE7C(int handle, int *handles, unsigned int count)
{
    if (!handles || !count)
        return 0;
    for (unsigned int i = 0; i < count; i++) {
        if (handles[i] == handle)
            return 1;
    }
    return 0;
}

int fn_8004BF28(int handle)
{
    return fn_8004BE7C(handle, lbl_805431A0, lbl_8066B7E8);
}

inline void sn_label_decl() { clear:; }

void fn_8004BF80(Query *query, Vector *center, float radius, Sector *sector, Ent *attacker, int kind, int type, float minDamage, float maxDamage, unsigned int damageFlags,
                 float push, int skipHandle, float height, float innerRadius, unsigned int flags, int *hits, unsigned int *hitCount, unsigned int hitMax, const char *effect, const char *hitEffect)
{
    Ent *e;
    Vector dir;
    Vector top;
    Vector from;
    Vector local;
    Matrix inverse;
    float distance;
    float length;
    float falloff;
    unsigned int i;
    int shaken = 0;
    unsigned int oldHits = hitCount ? *hitCount : 0;

    Vector_Copy(&from, center);
    fn_8042FB28(&from)[2] += 0.4f;
    float maxZ = center->v[2] + height;
    fn_8004BDF4();
    if (maxDamage != 0.0f) {
        fn_8004E4B4(query, center, radius, sector);
        if (!query->count)
            return;
        for (i = 0; i < query->count; i++) {
            e = query->results[i].object;
            distance = query->results[i].distance > 0.0f ? query->results[i].distance : 0.0f;
            if (e->thingFlags & 0x1000000)
                continue;
            if (skipHandle == gameThing_GetHandle(e))
                continue;
            if (fn_8004BE7C(gameThing_GetHandle(e), hits, oldHits))
                continue;
            if (innerRadius != 0.0f && fn_8004E048(e, center, radius)) {
                fn_8004BE18(gameThing_GetHandle(e));
                continue;
            }
            if ((flags & 2) && attacker && gameThing_IsActor(e) && gameThing_IsActor(attacker)
                && fn_80084C80(gameThing_AsActor(attacker), gameThing_AsActor(e)))
                continue;
            if (height != 0.0f && fn_800B1724(e)->v[2] > maxZ)
                continue;
            Vector_Copy(&top, fn_800B1724(e));
            fn_8042FB28(&top)[2] += gameThing_GetHeight(e);
            Vector_Sub(&dir, &top, &from);
            length = Vector_NormalizeLen(&dir);
            if (query->results[i].distance > 0.0f && length > fn_800B2670(e)) {
                fn_80434420(&inverse, &e->matrix);
                Vector_TransformPoint(&local, &from, &inverse);
                if (!fn_804361FC(&e->bounds, &local)) {
                    if (length < fn_800B2670(e) + 0.5f) {
                        if (fn_8004AFC8(&from, &dir, length, fn_80437088(query), 0, 0)) {
                            fn_8004BE18(gameThing_GetHandle(e));
                            continue;
                        }
                    } else if (fn_8004A9CC(&from, &dir, length, 0x8001, 0, 0, fn_80437088(query), gameThing_GetHandle(e), 13)) {
                        Vector_Sub(&dir, fn_800B1724(e), &from);
                        length = Vector_NormalizeLen(&dir);
                        if (length != 0.0f && fn_8004A9CC(&from, &dir, length, 0x8001, 0, 0, fn_80437088(query), gameThing_GetHandle(e), 13)) {
                            fn_8004BE18(gameThing_GetHandle(e));
                            continue;
                        }
                    }
                }
            }
            Vector_Sub(&dir, fn_800B1724(e), fn_80437034(query));
            length = Vector_NormalizeLen(&dir);
            if (length == 0.0f)
                fn_80433FC0(fn_8042FB28(&dir), fn_804304CC(&lbl_80593DE0));
            falloff = (fn_8043705C(query) - distance) / fn_8043705C(query);
            falloff = falloff < 0.1f ? 0.1f : falloff;
            float damage = minDamage + (maxDamage - minDamage) * falloff;
            if (damage != 0.0f) {
                switch (fn_800B0BEC(e)) {
                case 0:
                case 7:
                    if (fn_80085AF0(gameThing_AsPlayerChar(e)) && fn_80085B1C(gameThing_AsPlayerChar(e)) && (flags & 1)) {
                        void *camera = 0;
                        if (fn_80426AB0(lbl_80552110))
                            camera = fn_80085B1C(gameThing_AsPlayerChar(e));
                        else {
                            camera = !shaken ? fn_8043289C(lbl_80552110) : 0;
                            shaken = 1;
                        }
                        if (camera) {
                            if (distance != 0.0f)
                                fn_8003DBF0(camera, 100, MIN(1.0f / MAX(distance, 1.0f), 2.0f), 1);
                            else
                                fn_8003DBF0(camera, 100, 2.0f, 1);
                        }
                    }
                    if ((damageFlags & 0x800) && (push == 0.0f || damage < 5.0f))
                        damageFlags &= ~0x800;
                    if (Actor_GetController(gameThing_AsPlayerChar(e)) && Controller_GetState(*Actor_GetController(gameThing_AsPlayerChar(e))) == 0x16)
                        continue;
                    if (Actor_GetController(gameThing_AsPlayerChar(e)) && Controller_GetState(*Actor_GetController(gameThing_AsPlayerChar(e))) == 0xD
                        && attacker && gameThing_IsProjectile(attacker))
                        continue;
                    if (Actor_GetController(gameThing_AsPlayerChar(e)) && Controller_IsInvulnerable(*Actor_GetController(gameThing_AsPlayerChar(e))))
                        continue;
                    if (effect)
                        fn_800D9D68(gameThing_AsActor(e), effect, attacker, damage, distance, fn_8043705C(query), falloff, damageFlags);
                    if (attacker && gameThing_IsActor(attacker) && Actor_GetController(gameThing_AsActor(attacker))) {
                        fn_80086A2C(gameThing_AsActor(attacker), Actor_GetController(gameThing_AsActor(attacker))->rage);
                        Actor_GetController(gameThing_AsActor(attacker))->rage = 0.0f;
                        fn_80130F88(fn_80085AF0(gameThing_AsActor(attacker)), gameThing_AsActor(e));
                    } else if (attacker && gameThing_IsProjectile(attacker) && fn_8009ACC0(*gameThing_AsProjectile(attacker))
                               && gameThing_IsPlayerChar(fn_8009ACC0(*gameThing_AsProjectile(attacker)))) {
                        fn_80130F88(fn_80085AF0(gameThing_AsPlayerChar(fn_8009ACC0(*gameThing_AsProjectile(attacker)))), gameThing_AsActor(e));
                    }
                    if (fn_8002FD50(gameThing_AsActor(e), attacker, kind, type, damage, fn_80437034(query), &dir, damageFlags, 1, 0.0f, 0, 0, 0xFF, 0xFF) > 0.0f
                        && hitEffect)
                        fn_80393D0C(e, hitEffect, 0xFF, 0xFF);
                    break;
                case 4:
                    fn_8009E998(gameThing_AsProjectile(e), attacker, kind, type, damage, 0, 0, 0.0f);
                    break;
                case 2:
                case 8:
                    fn_800A2F94(gameThing_AsProp(e), attacker, kind, type, damage, fn_80437034(query), &dir, 0.0f, 0);
                    break;
                }
                if (gameThing_HasModel(e)) {
                    Ent *source = attacker;
                    if (attacker && gameThing_IsProjectile(attacker))
                        source = attacker;
                    if (source && fn_80095608(source))
                        fn_80099F7C(gameThing_AsModel(e), 2, 1);
                }
                if (hits && hitCount && *hitCount < hitMax) {
                    hits[*hitCount] = gameThing_GetHandle(e);
                    *hitCount = *hitCount + 1;
                }
            }
        }
    }
    if (push > 0.0f) {
        fn_8004E4B4(query, center, radius, sector);
        Vector pos;
        Vector velocity;
        Vector spin;
        for (i = 0; i < query->count; i++) {
            e = query->results[i].object;
            distance = query->results[i].distance > 0.0f ? query->results[i].distance : 0.0f;
            if (e->thingFlags & 0x1000000)
                continue;
            if (skipHandle == gameThing_GetHandle(e))
                continue;
            if (fn_8004BF28(gameThing_GetHandle(e)))
                continue;
            if (fn_8004BE7C(gameThing_GetHandle(e), hits, oldHits))
                continue;
            if (gameThing_IsActor(e))
                continue;
            if (fn_800B24AC(e) && (!gameThing_IsActor(e) || !fn_80085EBC(gameThing_AsActor(e))))
                pos.set(fn_80318E84(fn_800B24AC(e)));
            else
                Vector_Copy(&pos, fn_800B1724(e));
            Vector_Copy(&top, fn_800B1724(e));
            fn_8042FB28(&top)[2] += gameThing_GetHeight(e) * 0.5f;
            Vector_Sub(&dir, &top, &from);
            length = Vector_NormalizeLen(&dir);
            if (length > fn_800B2670(e)) {
                if (length < fn_800B2670(e) + 0.5f) {
                    if (fn_8004AFC8(&from, &dir, length, fn_80437088(query), 0, 0))
                        continue;
                } else if (fn_8004A9CC(&from, &dir, length, 0x8001, 0, 0, fn_80437088(query), gameThing_GetHandle(e), 13)) {
                    Vector_Sub(&dir, fn_800B1724(e), &from);
                    length = Vector_NormalizeLen(&dir);
                    if (length != 0.0f && fn_8004A9CC(&from, &dir, length, 0x8001, 0, 0, fn_80437088(query), gameThing_GetHandle(e), 13))
                        continue;
                }
            }
            if (fn_8004BBA8(fn_800B24AC(e), &pos, fn_80437034(query), fn_8043705C(query), push, 1, &velocity, &spin)) {
                Physics_ApplyImpulse(e, &velocity, 0, 0, 0);
                fn_80066F74(e, &spin, 0);
            }
            fn_80069444(e, fn_80437034(query), fn_8043705C(query), push);
        }
    }
}

void fn_8004D224(Body *body)
{
    if (List_IndexOf(lbl_8053F8C0, body) != -1)
        return;
    List_Add(lbl_8053F8C0, body);
}

void fn_8004D290(Body *body)
{
    List_Remove(lbl_8053F8C0, body);
}

int fn_8004D2D8(Vector *point, Plane *planes, unsigned int count)
{
    unsigned int i;
    Plane *plane = planes;
    for (i = 0; i < count; i++, plane++) {
        if (Vector_Dot(point, plane) > plane->d)
            return 0;
    }
    return 1;
}

int fn_8004D388(Ent *e, Sector *sector)
{
    switch (fn_800B1318(e)) {
    case 1:
        return fn_8004D458(fn_800B1724(e), e->radius, sector);
    case 2:
    case 6:
    default:
        return fn_8004D564(&e->matrix, &e->bounds, sector);
    }
    return 0;
}

int fn_8004D458(Vector *point, float radius, Sector *sector)
{
    float distance;
    unsigned short i;
    for (i = 0; i < sector->planeCount; i++) {
        distance = Vector_Dot(point, &sector->planes[i]) - sector->planes[i].d;
        if (distance >= 0.0f && distance < radius)
            return 1;
    }
    return 0;
}

int fn_8004D564(Matrix *matrix, Box *box, Sector *sector)
{
    Vector corners[8];
    unsigned short i;
    unsigned short j;

    Vector_Copy(&corners[0], &box->min);
    Vector_Copy(&corners[1], &box->max);
    Vector_Set(&corners[2], box->min.v[0], box->min.v[1], box->max.v[2]);
    Vector_Set(&corners[3], box->min.v[0], box->max.v[1], box->max.v[2]);
    Vector_Set(&corners[4], box->max.v[0], box->max.v[1], box->min.v[2]);
    Vector_Set(&corners[5], box->max.v[0], box->min.v[1], box->min.v[2]);
    Vector_Set(&corners[6], box->max.v[0], box->min.v[1], box->max.v[2]);
    Vector_Set(&corners[7], box->min.v[0], box->max.v[1], box->min.v[2]);
    for (i = 0; i < 8; i++) {
        fn_80436100(&corners[i], matrix);
        if (fn_80436AE8(sector, &corners[i]))
            return 1;
    }
    Vector edge;
    for (i = 0; i < 8; i++) {
        for (j = i + 1; j < 8; j++) {
            Vector_Sub(&edge, &corners[j], &corners[i]);
            float length = Vector_NormalizeLen(&edge);
            if (fn_80436BAC(sector, &corners[i], &edge, &length))
                return 1;
        }
    }
    return 0;
}

int fn_8004D8AC(Vector *pos, float minUp, float depth, int unused)
{
    fn_804379BC(fn_8042FA34(), 0x26);
    int found = 0;
    Vector from;
    Vector_AddScaled(&from, pos, &lbl_80593DE0, 0.5f);
    Segment segment(&from, &lbl_80593DF0, depth + 0.5f);
    NearestRay ray(&segment);
    if (fn_80437AC0(&ray, 2, 0, 0, 0, unused)) {
        if (fn_80437168(fn_804374E8(&ray))->v[2] >= minUp)
            found = 1;
        else
            found = 0;
    }
    fn_804379E0(fn_8042FA34(), 0x26, 1);
    return found;
}

void fn_8004DA08(register ConstraintComponent *self, RayBody *ray, unsigned int mask, int *testBody)
{
    BoneBody *item;
    for (unsigned short i = 0; i < self->count; i++) {
        item = &self->bodies[i];
        if (!item->body)
            continue;
        if (ConstraintDef_IgnoresForces(fn_80437A08(item)))
            continue;
        if (mask & 0x4000)
            fn_80437E50(item->body, ray, fn_80060DB8(fn_80437A08(item)));
        else
            fn_80437B60(item->body, ray, fn_80060DB8(fn_80437A08(item)));
    }
}

void fn_8004DB38(register Ragdoll *self, RayBody *ray, unsigned int mask, int *testBody)
{
    RagdollBody *item;
    if (!fn_80085EBC(gameThing_AsActor(self->entity)))
        return;
    if (mask & 0x400000)
        return;
    for (unsigned short i = 0; i < self->count; i++) {
        item = &self->bodies[i];
        if (!item->body)
            continue;
        if (ConstraintDef_IgnoresForces(fn_80437A08(item)))
            continue;
        if (mask & 0x4000)
            fn_80437E50(item->body, ray, fn_80060DB8(fn_80437A08(item)));
        else
            fn_80437B60(item->body, ray, fn_80060DB8(fn_80437A08(item)));
    }
}

Sector *fn_8004DCA0(register Sector *sector, void *pos)
{
    World *world = fn_80430BA0(sector);
    if (fn_80436AE8(sector, (Vector *)pos))
        return sector;
    Sector *found = fn_8004DD38(world, pos);
    if (found)
        return found;
    return sector;
}

Sector *fn_8004DD38(register World *world, void *pos)
{
    unsigned int i;
    Sector *sector;
    for (i = 0, sector = world->sectors; i < world->sectorCount; i++, sector++) {
        if (fn_80436AE8(sector, (Vector *)pos))
            return sector;
    }
    return 0;
}

int fn_8004DDD8(Ent *e, Vector *center, float radius, float *out)
{
    float distance;
    switch (fn_800B1318(e)) {
    case 0:
        distance = Vector_Distance(fn_800B1724(e), center) - e->radius;
        if (distance <= radius) {
            if (out)
                *out = distance;
            return 1;
        }
        break;
    case 1:
    case 5: {
        Vector middle;
        Vector_AddScaled(&middle, fn_800B1724(e), &lbl_80593DE0, fn_800B2670(e));
        if (fn_801BA900(&middle, e->radius, center, radius, &distance)) {
            if (out)
                *out = distance - e->radius;
            return 1;
        }
        break;
    }
    case 2:
    case 6:
        if (fn_801BA9A4(center, radius, fn_800B1724(e), e->radius, e->height, &distance)) {
            if (out)
                *out = distance - e->radius;
            return 1;
        }
        break;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (fn_801BA588(center, radius, &e->matrix, &e->bounds, &distance)) {
            if (out)
                *out = distance;
            return 1;
        }
        break;
    }
    return 0;
}

int fn_8004E048(Ent *e, Vector *center, float radius)
{
    float distance;
    switch (fn_800B1318(e)) {
    case 0:
        distance = Vector_Distance(fn_800B1724(e), center);
        if (distance + e->radius <= radius)
            return 1;
        break;
    case 1:
    case 5: {
        Vector middle;
        Vector_AddScaled(&middle, fn_800B1724(e), &lbl_80593DE0, fn_800B2670(e));
        distance = Vector_Distance(&middle, center);
        if (distance + e->radius <= radius)
            return 1;
        break;
    }
    case 2:
    case 6:
        if (fn_801BAAC4(center, radius, fn_800B1724(e), e->radius, e->height))
            return 1;
        break;
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (fn_801BA784(center, radius, &e->matrix, &e->bounds))
            return 1;
        break;
    }
    return 0;
}

int fn_8004E234(const void *a, const void *b)
{
    float da = ((const QueryResult *)a)->distance;
    float db = ((const QueryResult *)b)->distance;
    if (da > db)
        return 1;
    else if (da < db)
        return -1;
    else
        return 0;
}

void fn_8004E2B8(register Query *self)
{
    if (self->flags & 0x80000000)
        return;
    qsort(self->results, self->count, sizeof(QueryResult), fn_8004E234);
    self->next = 0;
    self->flags |= 0x80000000;
}

QueryResult *fn_8004E334(register Query *self)
{
    if (!(self->flags & 0x80000000))
        fn_8004E2B8(self);
    if (self->next >= self->count)
        return 0;
    else
        return &self->results[self->next++];
}

QueryResult *fn_8004E3C4(register Query *self, float distance)
{
    if (!(self->flags & 0x80000000))
        fn_8004E2B8(self);
    return &self->results[self->count - 1];
}

QueryResult *fn_8004E430(register Query *self)
{
    if (!(self->flags & 0x80000000))
        fn_8004E2B8(self);
    if (self->next >= self->count)
        return 0;
    else
        return &self->results[self->next];
}

int fn_8004E4B4(register Query *self, Vector *center, float radius, Sector *sector)
{
    SectorQuery sectors;
    int oldCount = self->count;
    int i;
    Vector_Copy(&self->center, center);
    self->radius = radius;
    self->sector = sector;
    fn_804370B4(&sectors);
    fn_8004E75C(&sectors, center, radius, sector);
    fn_804370B4(self);
    for (i = 0; i < sectors.count; i++) {
        if (fn_8042FA58(&sectors.results[i]))
            fn_80438044(self, center, radius, (Sector *)sectors.results[i].object);
    }
    for (i = 0; i < List_Count(lbl_805528F0); i++) {
        Ent *e = (Ent *)List_Get(lbl_805528F0, i);
        if (fn_8043810C(self, e))
            continue;
        if (fn_80437784(self, fn_800B1CC8(e)))
            continue;
        float distance;
        if (fn_8004DDD8(e, center, radius, &distance))
            fn_8043764C(self, e, distance);
    }
    return self->count;
}

int fn_8004E69C(register Query *self, Vector *center, float radius, float height, Sector *sector)
{
    SectorQuery sectors;
    int oldCount = self->count;
    unsigned int i;
    fn_804370B4(&sectors);
    fn_8004E75C(&sectors, center, radius, sector);
    fn_804370B4(self);
    for (i = 0; i < sectors.count; i++) {
    }
    return self->count;
}

// No code reads it
__asm__(".section .rodata\n\t.float 0.0\n\t.text");

int fn_8004E75C(register Query *self, Vector *center, float radius, Sector *sector)
{
    unsigned int i = 0;
    fn_804370B4(self);
    fn_804378CC(fn_80430BA0(sector));
    lbl_8066B7DC = 1;
    fn_80437758(self, sector);
    fn_80437540(self, sector, 0.0f);
    for (; i < self->count; i++) {
        Sector *near = (Sector *)self->results[i].object;
        if (!fn_8042FA58(&self->results[i]))
            continue;
        Portal *portal = near->portals;
        for (unsigned int j = 0; j < near->portalCount; portal++, j++) {
            Sector *other = portal->other;
            if (fn_80437784(self, other))
                continue;
            if (fn_80437004(self) && other->seenFrame != lbl_8066C7D8) {
                fn_80437758(self, portal->other);
                continue;
            }
            float distance = portal->normal.v[0] * (center->v[0] - portal->verts[0].v[0])
                + portal->normal.v[1] * (center->v[1] - portal->verts[0].v[1])
                + portal->normal.v[2] * (center->v[2] - portal->verts[0].v[2]);
            if (distance >= 0.0f && distance < radius) {
                fn_80437540(self, portal->other, distance);
                fn_80437758(self, portal->other);
            }
        }
    }
    lbl_8066B7DC = 0;
    return self->count;
}

} // extern "C"

__asm__(".text\n\t.globl fn_8004E9C8\n\t.type fn_8004E9C8,@function\nfn_8004E9C8:");
Query::Query()
{
    count = 0;
    flags = 0;
    f20 = 0.0f;
    skipKinds = 0;
    f1844 = 0;
    skip = 0;
    sector = 0;
}
__asm__(".size fn_8004E9C8, 0xCC");

extern "C" {

int fn_8004EA94(Vector *center, float radius, Sector *sector)
{
    SectorQuery query;
    fn_8004E75C(&query, center, radius, sector);
    QueryResult *result;
    unsigned int count = 0;
    float radiusSq = radius * radius;
    while ((result = fn_8004E334(&query))) {
        if (!fn_8042FA58(result))
            continue;
        Sector *near = fn_8042F1C4(result);
        Box bounds;
        Vector extent;
        Vector_Set(&extent, radius, radius, radius);
        Vector_Add(&bounds.max, center, &extent);
        Vector_Sub(&bounds.min, center, &extent);
        for (unsigned int i = 0; i < near->modelCount; i++) {
            SectorModel *model = &near->models[i];
            if (fn_8042F2C8(model))
                continue;
            if (fn_80236274(fn_8042F2FC(model)))
                continue;
            if (!fn_80436068(&bounds, &model->bounds))
                continue;
            unsigned short *indices = near->indices + model->firstIndex;
            Vector verts[3];
            Vector edge0;
            Vector edge1;
            Vector normal;
            Vector offset;
            int flip = 0;
            for (int j = 0; j < model->stripCount - 2; j++, flip = 1 - flip) {
                fn_804369DC(near, &verts[0], model->vertexSet, indices[j] + model->firstVertex);
                fn_804369DC(near, &verts[1], model->vertexSet, indices[j + flip + 1] + model->firstVertex);
                fn_804369DC(near, &verts[2], model->vertexSet, indices[j + 2 - flip] + model->firstVertex);
                Vector_Sub(&edge0, &verts[1], &verts[0]);
                Vector_Sub(&edge1, &verts[2], &verts[0]);
                Vector_Sub(&offset, center, &verts[0]);
                Vector_Cross(&normal, &edge0, &edge1);
                Vector_Normalize(&normal);
                if (normal.v[0] == 0.0f && normal.v[1] == 0.0f && normal.v[2] == 0.0f)
                    continue;
                float distance = Vector_Dot(&offset, &normal);
                if (distance < 0.0f && distance > -0.01f)
                    distance = 0.0f;
                if (distance > radius || distance < 0.0f)
                    continue;
                float scale = __ieee754_sqrt(radiusSq - distance * distance);
                scale = 0.5f / scale;
                float x = ABS(fn_8042FB28(&normal)[0]);
                float y = ABS(fn_8042FB28(&normal)[1]);
                float z = ABS(fn_8042FB28(&normal)[2]);
                Vec2 unused;
                int u;
                int v;
                if (x > y) {
                    if (x > z) {
                        u = lbl_804CA504[0][0];
                        v = lbl_804CA504[0][1];
                    } else {
                        u = lbl_804CA504[2][0];
                        v = lbl_804CA504[2][1];
                    }
                } else if (y > z) {
                    u = lbl_804CA504[1][0];
                    v = lbl_804CA504[1][1];
                } else {
                    u = lbl_804CA504[2][0];
                    v = lbl_804CA504[2][1];
                }
                Vec2 uv[3];
                Vec2 origin;
                origin.v[0] = fn_8042FB28(center)[u];
                origin.v[1] = fn_8042FB28(center)[v];
                uv[0].v[0] = (fn_8042FB28(&verts[0])[u] - origin.v[0]) * scale + 0.5f;
                uv[0].v[1] = (fn_8042FB28(&verts[0])[v] - origin.v[1]) * scale + 0.5f;
                uv[1].v[0] = (fn_8042FB28(&verts[1])[u] - origin.v[0]) * scale + 0.5f;
                uv[1].v[1] = (fn_8042FB28(&verts[1])[v] - origin.v[1]) * scale + 0.5f;
                uv[2].v[0] = (fn_8042FB28(&verts[2])[u] - origin.v[0]) * scale + 0.5f;
                uv[2].v[1] = (fn_8042FB28(&verts[2])[v] - origin.v[1]) * scale + 0.5f;
                if ((uv[0].v[0] > 1.0f && uv[1].v[0] > 1.0f && uv[2].v[0] > 1.0f)
                    | (uv[0].v[1] > 1.0f && uv[1].v[1] > 1.0f && uv[2].v[1] > 1.0f)
                    | (uv[0].v[0] < 0.0f && uv[1].v[0] < 0.0f && uv[2].v[0] < 0.0f)
                    | (uv[0].v[1] < 0.0f && uv[1].v[1] < 0.0f && uv[2].v[1] < 0.0f))
                    continue;
                fn_80436000(lbl_8053F960[count].pos, &verts[0], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count].uv, &uv[0]);
                lbl_8053F960[count].color = fn_80436A54(near, model->vertexSet, indices[j]);
                fn_80436000(lbl_8053F960[count + 1].pos, &verts[1], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count + 1].uv, &uv[1]);
                lbl_8053F960[count + 1].color = fn_80436A54(near, model->vertexSet, indices[j + flip + 1]);
                fn_80436000(lbl_8053F960[count + 2].pos, &verts[2], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count + 2].uv, &uv[2]);
                lbl_8053F960[count + 2].color = fn_80436A54(near, model->vertexSet, indices[j + 2 - flip]);
                count += 3;
                if (count + 3 >= 600)
                    return count;
            }
            for (int k = model->stripCount; k < model->listCount + model->stripCount; k += 3) {
                fn_804369DC(near, &verts[0], model->vertexSet, indices[k] + model->firstVertex);
                fn_804369DC(near, &verts[1], model->vertexSet, indices[k + 1] + model->firstVertex);
                fn_804369DC(near, &verts[2], model->vertexSet, indices[k + 2] + model->firstVertex);
                Vector_Sub(&edge0, &verts[1], &verts[0]);
                Vector_Sub(&edge1, &verts[2], &verts[0]);
                Vector_Sub(&offset, center, &verts[0]);
                Vector_Cross(&normal, &edge0, &edge1);
                Vector_Normalize(&normal);
                if (normal.v[0] == 0.0f && normal.v[1] == 0.0f && normal.v[2] == 0.0f)
                    continue;
                float distance = Vector_Dot(&offset, &normal);
                if (distance < 0.0f && distance > -0.01f)
                    distance = 0.0f;
                if (distance > radius || distance < 0.0f)
                    continue;
                float scale = __ieee754_sqrt(radiusSq - distance * distance);
                scale = 0.5f / scale;
                float x = ABS(fn_8042FB28(&normal)[0]);
                float y = ABS(fn_8042FB28(&normal)[1]);
                float z = ABS(fn_8042FB28(&normal)[2]);
                Vec2 unused;
                int u;
                int v;
                if (x > y) {
                    if (x > z) {
                        u = lbl_804CA504[0][0];
                        v = lbl_804CA504[0][1];
                    } else {
                        u = lbl_804CA504[2][0];
                        v = lbl_804CA504[2][1];
                    }
                } else if (y > z) {
                    u = lbl_804CA504[1][0];
                    v = lbl_804CA504[1][1];
                } else {
                    u = lbl_804CA504[2][0];
                    v = lbl_804CA504[2][1];
                }
                Vec2 uv[3];
                Vec2 origin;
                origin.v[0] = fn_8042FB28(center)[u];
                origin.v[1] = fn_8042FB28(center)[v];
                uv[0].v[0] = (fn_8042FB28(&verts[0])[u] - origin.v[0]) * scale + 0.5f;
                uv[0].v[1] = (fn_8042FB28(&verts[0])[v] - origin.v[1]) * scale + 0.5f;
                uv[1].v[0] = (fn_8042FB28(&verts[1])[u] - origin.v[0]) * scale + 0.5f;
                uv[1].v[1] = (fn_8042FB28(&verts[1])[v] - origin.v[1]) * scale + 0.5f;
                uv[2].v[0] = (fn_8042FB28(&verts[2])[u] - origin.v[0]) * scale + 0.5f;
                uv[2].v[1] = (fn_8042FB28(&verts[2])[v] - origin.v[1]) * scale + 0.5f;
                if ((uv[0].v[0] > 1.0f && uv[1].v[0] > 1.0f && uv[2].v[0] > 1.0f)
                    || (uv[0].v[1] > 1.0f && uv[1].v[1] > 1.0f && uv[2].v[1] > 1.0f)
                    || (uv[0].v[0] < 0.0f && uv[1].v[0] < 0.0f && uv[2].v[0] < 0.0f)
                    || (uv[0].v[1] < 0.0f && uv[1].v[1] < 0.0f && uv[2].v[1] < 0.0f))
                    continue;
                fn_80436000(lbl_8053F960[count].pos, &verts[0], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count].uv, &uv[0]);
                lbl_8053F960[count].color = fn_80436A54(near, model->vertexSet, indices[k]);
                fn_80436000(lbl_8053F960[count + 1].pos, &verts[1], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count + 1].uv, &uv[1]);
                lbl_8053F960[count + 1].color = fn_80436A54(near, model->vertexSet, indices[k + 1]);
                fn_80436000(lbl_8053F960[count + 2].pos, &verts[2], &normal, 0.0f);
                Vec2_Copy(&lbl_8053F960[count + 2].uv, &uv[2]);
                lbl_8053F960[count + 2].color = fn_80436A54(near, model->vertexSet, indices[k + 2]);
                count += 3;
                if (count + 3 >= 600)
                    return count;
            }
        }
    }
    return count;
}

void fn_80050198(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            fn_800502D8(&lbl_8053F7E0);
            {
                register NearMiss *base;
                register int n;
                register NearMiss *p;
                base = lbl_8053F840;
                p = lbl_8053F840;
                n = 4 - 1;
                if (n != -1) {
                    for (;;) {
                        __12VectorHolder(p);
                        p++;
                        n--;
                        if (n == -1)
                            break;
                    }
                }
            }
            List_Init(lbl_8053F8C0, 10, 1.0f);
            __5Shape(&lbl_8053F8F0);
            {
                register SurfaceVertex *base;
                register int n;
                register SurfaceVertex *p;
                base = lbl_8053F960;
                p = lbl_8053F960;
                n = 600 - 1;
                if (n != -1) {
                    for (;;) {
                        __10BoundsLink(p);
                        p++;
                        n--;
                        if (n == -1)
                            break;
                    }
                }
            }
        } else {
            fn_80435F1C(&lbl_8053F8F0, 2);
            List_Destroy(lbl_8053F8C0, 2);
            fn_80435E28(&lbl_8053F7E0, 2);
        }
    }
}

MeshCollector *fn_800502D8(register MeshCollector *self)
{
    __10ShapeBaseB(self);
    self->vptr = lbl_804F3260;
    __9Placement(&self->hit);
    self->ray = 0;
    self->part = 1;
    return self;
}

void fn_80050340()
{
    fn_80050198(1, 65535);
}

void fn_8005037C()
{
    fn_80050198(0, 65535);
}

} // extern "C"

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_80050340;
static void (*const sDtorEntry)(void) __attribute__((section(".dtors"))) = fn_8005037C;

// .rodata 0x8048682C-0x804868B8: only tail inlines read it
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000\n"
        "\t.size unused_rodata,0x24\n"
        "\t.globl lbl_80486850\n\t.type lbl_80486850,@object\nlbl_80486850:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_80486850,0x4\n"
        "\t.globl lbl_80486854\n\t.type lbl_80486854,@object\nlbl_80486854:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_80486854,0x4\n"
        "\t.globl lbl_80486858\n\t.type lbl_80486858,@object\nlbl_80486858:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_80486858,0x4\n"
        "\t.globl lbl_8048685C\n\t.type lbl_8048685C,@object\nlbl_8048685C:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_8048685C,0x4\n"
        "\t.globl lbl_80486860\n\t.type lbl_80486860,@object\nlbl_80486860:\n"
        "\t.4byte 0x7F7FFFFF\n"
        "\t.size lbl_80486860,0x4\n"
        "\t.globl lbl_80486864\n\t.type lbl_80486864,@object\nlbl_80486864:\n"
        "\t.4byte 0x3F800000\n"
        "\t.size lbl_80486864,0x4\n"
        "\t.globl lbl_80486868\n\t.type lbl_80486868,@object\nlbl_80486868:\n"
        "\t.4byte 0x00000000, 0x3F99999A, 0x3F4CCCCD, 0x40000000, 0x3F000000, 0x3F4CCCCD\n"
        "\t.4byte 0x3F4CCCCD, 0x3F800000, 0x3FA00000, 0x3F400000, 0x000007D0\n"
        "\t.size lbl_80486868,0x2C\n"
        "\t.globl lbl_80486894\n\t.type lbl_80486894,@object\nlbl_80486894:\n"
        "\t.4byte 0x3F800000\n"
        "\t.size lbl_80486894,0x4\n"
        "\t.globl lbl_80486898\n\t.type lbl_80486898,@object\nlbl_80486898:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_80486898,0x4\n"
        "\t.globl lbl_8048689C\n\t.type lbl_8048689C,@object\nlbl_8048689C:\n"
        "\t.4byte 0x3F800000\n"
        "\t.size lbl_8048689C,0x4\n"
        "\t.globl lbl_804868A0\n\t.type lbl_804868A0,@object\nlbl_804868A0:\n"
        "\t.4byte 0x00000000\n"
        "\t.size lbl_804868A0,0x4\n"
        "\t.globl lbl_804868A4\n\t.type lbl_804868A4,@object\nlbl_804868A4:\n"
        "\t.4byte 0x3F000000\n"
        "\t.size lbl_804868A4,0x4\n"
        "\t.globl lbl_804868A8\n\t.type lbl_804868A8,@object\nlbl_804868A8:\n"
        "\t.4byte 0x40400000, 0x00000000\n"
        "\t.asciz \"invalid\"\n"
        "\t.size lbl_804868A8,0x10\n"
        "\t.text");

__asm__(".section .bss\n\t.balign 8\n"
        "\t.globl lbl_8053F3E0\n\t.type lbl_8053F3E0,@object\nlbl_8053F3E0:\n\t.space 0x400\n\t.size lbl_8053F3E0,0x400\n"
        "\t.globl lbl_8053F7E0\n\t.type lbl_8053F7E0,@object\nlbl_8053F7E0:\n\t.space 0x60\n\t.size lbl_8053F7E0,0x60\n"
        "\t.globl lbl_8053F840\n\t.type lbl_8053F840,@object\nlbl_8053F840:\n\t.space 0x80\n\t.size lbl_8053F840,0x80\n"
        "\t.globl lbl_8053F8C0\n\t.type lbl_8053F8C0,@object\nlbl_8053F8C0:\n\t.space 0x30\n\t.size lbl_8053F8C0,0x30\n"
        "\t.globl lbl_8053F8F0\n\t.type lbl_8053F8F0,@object\nlbl_8053F8F0:\n\t.space 0x70\n\t.size lbl_8053F8F0,0x70\n"
        "\t.globl lbl_8053F960\n\t.type lbl_8053F960,@object\nlbl_8053F960:\n\t.space 0x3840\n\t.size lbl_8053F960,0x3840\n"
        "\t.globl lbl_805431A0\n\t.type lbl_805431A0,@object\nlbl_805431A0:\n\t.space 0x30\n\t.size lbl_805431A0,0x30\n"
        "\t.text");
