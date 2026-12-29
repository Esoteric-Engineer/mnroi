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

void fn_80048814(World *world);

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

} // extern "C"
