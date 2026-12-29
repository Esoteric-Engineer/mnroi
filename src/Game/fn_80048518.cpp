// Collision queries (docs/collision.md rows 2-10). simCastList maps a lowercased CASTID to an entity.

inline int sn_return_decl(int a) { return a; }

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

struct Ent {
    char pad0[0xDC];
    char castId[0x20];         // +0xDC
    char padFC[0x178 - 0xFC];
    unsigned int physicsFlags; // +0x178
};

struct World {
    char pad0[0x130];
    Ent *lists[3]; // +0x130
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
};

class PropertyValue
{
public:
    int type;
    int value;
};

class CollisionShape
{
public:
    virtual void v08();
    virtual void v10();
    virtual int GetType(); // +0x18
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

extern "C" {

extern int lbl_8066B7C0;
extern int lbl_8066B7C4;
extern void *lbl_8066B7C8;
extern unsigned int lbl_8066B7CC;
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

} // extern "C"
