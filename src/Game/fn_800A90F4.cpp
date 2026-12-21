// Scene sectors: sector methods, setup and the visible-sector list (docs/entity.md row 4).

inline int sn_return_decl(int a) { return a; }

typedef unsigned char u8;
typedef unsigned short u16;

class Rect
{
public:
    float v[4];
    Rect() __asm__("fn_8042EA08");
};

struct World;
struct Sector;

struct Portal { // 0x70 bytes
    unsigned int flags;
    union {
        int twinIndex;
        Portal *twin;
    }; // +0x4
    union {
        int otherIndex;
        Sector *other;
    }; // +0x8
    int fC;
    char pad10[0x60];
};

struct Material;
struct SectorModel;

class ModelOwner
{
public:
    char pad0[0x58];
    virtual void v8();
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
    virtual void v78(SectorModel *model);
};

struct SectorModel { // 0x70 bytes
    Sector *sector;
    Material *material;
    char pad8[0x68];
};

struct SectorObject { // 0xC bytes
    void *object;
    SectorObject *prev;
    SectorObject *next;
};

struct SectorItem { // 0x60 bytes
    unsigned int flags;
    int f4;
    int f8;
    char padC[0x54];
};

struct Sector { // 0x1C0 bytes
    World *world;
    unsigned int flags; // +0x4
    char pad8[8];
    u16 itemCount; // +0x10
    u16 regionCount;
    u16 modelCount; // +0x14
    u8 portalCount;
    SectorModel *models; // +0x18
    Portal *portals;
    char pad20[0x38];
    void *regions[32]; // +0x58
    char padD8[0x14];
    int visStamp; // +0xEC
    int visIndex;
    SectorItem *items; // +0xF4
    char padF8[0x18];
    SectorObject *objects; // +0x110
    char pad114[8];
    short f11C; // +0x11C
    char pad11E[0xA2];
};

struct World {
    char pad0[4];
    unsigned int bytes; // +0x4
    char pad8[4];
    int count; // +0xC
    char pad10[0x11C];
    Sector *sectors; // +0x12C
};

struct VisSector { // 0x34 bytes
    Sector *sector;
    char pad4[0x1C];
    Rect rect; // +0x20
    unsigned int depth;
};

struct VisList {
    unsigned int count;
    VisSector entries[1];
};

extern int lbl_8066B9D0;

extern "C" {
void *memset(void *dst, int c, unsigned n);
void qsort(void *base, unsigned n, unsigned size, int (*cmp)(const void *, const void *));
void *Mem_Alloc(int size, const char *tag, int line, int x);
void fn_80442700(Portal *p);
void fn_804426D4(Portal *p);
void fn_80445834(Portal *p);
void fn_80445894(Portal *p);
World *fn_80430BA0(Sector *sector);
int fn_80216484(Sector *sector);
int fn_80236488(Material *m);
int fn_802364B8(Material *m);
ModelOwner *fn_8042F2FC(SectorModel *m);
void fn_804457F4(VisList *list);
int fn_8043798C(Portal *p);
int fn_800AA678(Portal *p, void *view);
int fn_800AACC0(Portal *p, void *view, Rect *in, Rect *out);
float *fn_8042E7E4(void *point);

void fn_800A99EC(VisList *self, void *view, Sector *sector, unsigned int depth);
int fn_800A9C94(Rect *out, Rect *a, Rect *b);

void fn_800A90F4(register Sector *self)
{
    for (unsigned int i = 0; i < self->portalCount; i++) {
        fn_80442700(&self->portals[i]);
    }
}

void fn_800A916C(register Sector *self)
{
    for (unsigned int i = 0; i < self->portalCount; i++) {
        fn_804426D4(&self->portals[i]);
    }
}

void fn_800A91E4(register Sector *self)
{
    for (unsigned int i = 0; i < self->portalCount; i++) {
        fn_80445834(&self->portals[i]);
    }
}

void fn_800A925C(register Sector *self)
{
    for (unsigned int i = 0; i < self->portalCount; i++) {
        fn_80445894(&self->portals[i]);
    }
}

void fn_800A92D4(register Sector *self)
{
    memset(self->regions, 0, sizeof(self->regions));
    self->regionCount = 0;
}

void fn_800A9320(register Sector *self)
{
    self->flags &= ~0x10;
}

void fn_800A934C(Sector *sector, void *object)
{
    SectorObject *node;

    for (node = sector->objects; node; node = node->next) {
        if (node->object == object) {
            return;
        }
    }
    node = (SectorObject *)Mem_Alloc(sizeof(SectorObject), "Game:Scene:Objects", 0xBB, 2);
    memset(node, 0, sizeof(SectorObject));
    fn_80430BA0(sector)->bytes += 0x20;
    node->object = object;
    node->next = sector->objects;
    sector->objects = node;
    if (node->next) {
        node->next->prev = node;
    }
}

int fn_800A9454(const void *a, const void *b)
{
    SectorItem *x = (SectorItem *)a;
    SectorItem *y = (SectorItem *)b;
    int xOn = x->f8 && !(x->flags & 0x4000000);
    int yOn = y->f8 && !(y->flags & 0x4000000);

    if (xOn) {
        return !yOn ? -1 : 0;
    } else {
        return yOn;
    }
}

int fn_800A9524(register Sector *self)
{
    if (!fn_80216484(self)) {
        return 0;
    }
    unsigned int i;
    for (i = 0; i < self->modelCount; i++) {
        SectorModel *m = &self->models[i];
        if (fn_80236488(m->material)) {
            self->flags |= 2;
        }
        if (fn_802364B8(m->material)) {
            self->flags |= 0x20;
        }
        m->sector = self;
        if (fn_8042F2FC(m)) {
            fn_8042F2FC(m)->v78(m);
        }
    }
    for (i = 0; i < self->portalCount; i++) {
        Portal *p = &self->portals[i];
        p->fC = 0;
        if (p->otherIndex < 0) {
            p->other = 0;
        } else if (p->otherIndex >= self->world->count) {
            goto fail;
        } else {
            p->other = &self->world->sectors[p->otherIndex];
        }
        if (p->other) {
            if (p->twinIndex < 0 || p->twinIndex >= p->other->portalCount) {
                goto fail;
            } else {
                p->twin = &p->other->portals[p->twinIndex];
            }
        }
    }
    if (self->itemCount && !(self->flags & 0x20000)) {
        qsort(self->items, self->itemCount, sizeof(SectorItem), fn_800A9454);
    }
    self->f11C = -1;
    return 1;
fail:
    return 0;
}

void fn_800A97E4(register VisList *self, Sector *sector, unsigned int depth)
{
    self->entries[self->count].sector = sector;
    self->entries[self->count].depth = depth;
    sector->visStamp = lbl_8066B9D0;
    sector->visIndex = self->count;
    self->count++;
}

void fn_800A9860(register VisList *self, Sector *sector, Rect *rect)
{
    self->entries[sector->visIndex].rect = *rect;
}

void fn_800A98CC(register VisList *self, void *view, Sector *sector, Rect *rect, int walk)
{
    fn_804457F4(self);
    self->count = 0;
    fn_800A97E4(self, sector, 0);
    fn_800A9860(self, sector, rect);
    if (walk) {
        fn_800A99EC(self, view, sector, 0);
    }
}

int fn_800A9964(register VisList *self, Sector *sector)
{
    for (unsigned int i = 0; i < self->count; i++) {
        if (sector == self->entries[i].sector) {
            return i;
        }
    }
    return -1;
}

inline int sn_return_walk(int a) { return a; }

void fn_800A99EC(register VisList *self, void *view, Sector *sector, unsigned int depth)
{
    Rect clip;
    Rect *own = &self->entries[sector->visIndex].rect;
    int index = sector->visIndex;

    for (unsigned int i = 0; i < sector->portalCount; i++) {
        Portal *p = &sector->portals[i];
        if (fn_8043798C(p)) {
            continue;
        }
        if (!fn_800AA678(p, view)) {
            continue;
        }
        if (!fn_800AACC0(p, view, &self->entries[index].rect, &clip)) {
            continue;
        }
        if (p->other->visStamp == lbl_8066B9D0) {
            if (!fn_800A9C94(&clip, &clip, &self->entries[p->other->visIndex].rect)) {
                continue;
            }
        } else {
            fn_800A97E4(self, p->other, depth);
        }
        VisSector *v = &self->entries[p->other->visIndex];
        v->rect = clip;
        if (v->depth > depth) {
            v->depth = depth;
        }
        fn_800A99EC(self, view, p->other, depth + 1);
    }
}

void fn_800A9C18(register VisList *self)
{
    for (unsigned int i = 0; i < self->count; i++) {
        self->entries[i].sector->visStamp = lbl_8066B9D0;
        self->entries[i].sector->visIndex = i;
    }
}

int fn_800A9C94(register Rect *out, register Rect *a, register Rect *b)
{
    int grew = 0;

    for (unsigned int i = 0; i <= 1; i++) {
        if (fn_8042E7E4(a)[i] < fn_8042E7E4(b)[i]) {
            grew = 1;
            fn_8042E7E4(out)[i] = fn_8042E7E4(a)[i];
        } else {
            fn_8042E7E4(out)[i] = fn_8042E7E4(b)[i];
        }
        if (fn_8042E7E4(&a->v[2])[i] > fn_8042E7E4(&b->v[2])[i]) {
            grew = 1;
            fn_8042E7E4(&out->v[2])[i] = fn_8042E7E4(&a->v[2])[i];
        } else {
            fn_8042E7E4(&out->v[2])[i] = fn_8042E7E4(&b->v[2])[i];
        }
    }
    return grew;
}
}
