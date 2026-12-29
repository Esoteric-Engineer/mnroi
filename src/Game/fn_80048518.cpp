// Collision queries (docs/collision.md rows 2-10). simCastList maps a lowercased CASTID to an entity.

inline int sn_return_decl(int a) { return a; }

struct Ent {
    char pad0[0xDC];
    char castId[0x20]; // +0xDC
};

struct World {
    char pad0[0x130];
    Ent *lists[3]; // +0x130
};

struct CastEntry {
    char *name;
    int handle;
};

struct Hit {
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
};

class BodyBase
{
public:
    PropertyValue GetProperty(int type) __asm__("fn_8032A24C");
};

class Body : public BodyBase
{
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

int Physics_IsLocked();
int fn_804371C0(Hit &hit);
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
int fn_80048EBC(Phantom *body, const void *pos, int flags, void *skip0, void *skip1, float tolerance, Hit *out);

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

Body *fn_80048958(register Hit &hit)
{
    if (fn_804371C0(hit))
        return fn_804367A8(hit.object);
    else
        return 0;
}

int fn_800489BC(register Hit &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(0);
        return fn_80436820(value);
    } else
        return fn_80436820(fn_804367A8(hit.object)->GetProperty(0));
}

Ent *fn_80048A74(register Hit &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(0);
        return gameThing_FromHandle(fn_80436820(value));
    } else
        return gameThing_FromHandle(fn_80436820(fn_804367A8(hit.object)->GetProperty(0)));
}

Ent *fn_80048B44(register Hit &hit)
{
    if (fn_804371C0(hit)) {
        PropertyValue value = fn_804367A8(hit.object)->GetProperty(3);
        return gameThing_FromHandle(fn_80436820(value));
    } else
        return gameThing_FromHandle(fn_80436820(fn_804367A8(hit.object)->GetProperty(3)));
}

unsigned int fn_80048C14(register Hit &hit, unsigned int fallback)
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

int fn_80048DD0(Body *body, const void *pos, int flags, void *skip0, void *skip1, float tolerance, Hit *out)
{
    if (Physics_IsLocked())
        return 0;
    Phantom *phantom = fn_80048D50(body);
    int hit = fn_80048EBC(phantom, pos, flags, skip0, skip1, tolerance, out);
    delete phantom;
    return hit;
}

} // extern "C"
