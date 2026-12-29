// The volume registry lbl_80569890: script-registered volumes the AI avoids or stays inside (docs/ai.md row 10, section 4.5).
// The file's .rodata (0x8049B088-0x8049B204) is extern_pool: it ends in linkonce words and a header's strings this source doesn't emit.

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct Volume {
    int handle; // +0x0
    char pad4[0xC];
    Vector center; // +0x10

    unsigned int edgeCount; // +0x20
    char pad24[0xC];
    Vector from[16]; // +0x30
    Vector to[16];   // +0x130
    Vector normal[16]; // +0x230, guess
};

// The registry's volume kinds, one per list; lists 0 and 1 also record an owner
class DamageVolume : public Volume
{
public:
    int owner; // +0x330
    char pad334[0xC];
    DamageVolume() __asm__("fn_80462F3C");
};

class DefendVolume : public Volume
{
public:
    int owner; // +0x330, the actor id the volume holds
    char pad334[0xC];
    DefendVolume() __asm__("fn_80462F7C");
};

class RingOutVolume : public Volume
{
public:
    RingOutVolume() __asm__("fn_80462FBC");
};

class RooftopVolume : public Volume
{
public:
    RooftopVolume() __asm__("fn_80462FFC");
};

struct Registry {
    int pad;
    char lists[6][0x24]; // +0x4
};

struct PathLink;

struct Mat4 {
    float m[4][4];
};

struct Ent {
    char pad[0x78];
    Mat4 xform; // +0x78
};

struct Hull {
    char pad0[0xB];
    unsigned char planeCount; // +0xB
    char padC[0x78];
    Vector *planes; // +0x84, normal and distance (w)
};

struct Shape {
    Hull *hull; // +0x0
};

struct Colors { // matching_notes: local array fill
    unsigned int c[6];
};

struct PathNode {
    char d[0x30];
};

struct Level {
    char pad0[0x2A];
    unsigned short nodeCount; // +0x2A
    char pad2c[0x12C];
    PathNode *nodes; // +0x158
};

extern "C" {
Level *fn_80430050(void *level);
extern char lbl_8052F060[]; // the level object
}

extern "C" {
void List_Clear(void *list);
int List_Count(void *list);
void *List_Get(void *list, int i);
void List_Add(void *list, void *e);
void *fn_80444984(void *p, int i);
void *fn_80444904(void *p, int i);
int fn_80444740(void *p);
void *fn_80444770(void *p, unsigned short i);
Vector *fn_80444688(void *p);
int fn_804445A4(void *link);
int fn_804445D8(void *link);
void Vector_Copy(Vector *dst, Vector *src);
float fn_8015E580(Vector *a, Vector *b);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
void Vector_Normalize(Vector *v);
float Vector_Dot(Vector *a, Vector *b);
extern Vector lbl_80593DE0; // up
int fn_80444D6C(void *link);
int fn_80444DE0(void *node);
void Vector_Add(Vector *out, Vector *a, Vector *b);
void fn_80435530(Vector *v, float s);
void Geom_ClosestOnSegment(Vector *p, Vector *a, Vector *b, Vector *out);
float Vector_Distance(Vector *a, Vector *b);
float fn_801BB7EC(Vector *a, Vector *b, Vector *c, Vector *d, Vector *hit, int e);
void fn_80447C38(Vector *v);
void Vector_AddScaledTo(Vector *v, Vector *dir, float t);
Ent *gameThing_FromHandle(int handle);
int gameThing_IsRegion(Ent *e);
Shape *fn_8009AD80(Ent &e);
int fn_801BBCBC(Vector *a, Vector *b, Vector *point, Vector *dir);
void fn_80433FFC(Vector *v);
float *fn_8042FB28(Vector *v);
void fn_804354B8(Vector *dst, float *src);
void fn_80436100(Vector *v, Mat4 *m);
void fn_80435754(Vector *v, Mat4 *m);
void fn_8042D7B0(Mat4 *m);
void fn_80434420(Mat4 *dst, Mat4 *src);
void Vector_SubFrom(Vector *dst, Vector *src);
void Vector_AddTo(Vector *dst, Vector *src);
float Math_IntToFloat(unsigned int n);
Ent *AI_GetEntity(void *ai);
int AI_GetRingOutCount(Registry *self);
Volume *AI_GetRingOut(Registry *self, int i);
Vector *fn_800B1724(Ent *e);
int fn_8004D2D8(Vector *p, Vector *planes, int count);
typedef int (*Pred)(void *elem, int key);
int List_Find(void *list, int key, Pred pred);
int List_Remove(void *list, void *e);
void fn_8009B994(Volume *v, int on);
int AI_GetDefendRegionCount(Registry *self);
DefendVolume *AI_GetDefendRegion(Registry *self, int i);
int gameThing_GetHandle(Ent *e);
void Vector_AddScaled(Vector *out, Vector *a, Vector *dir, float t);
extern Colors lbl_8049B0BC; // 0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFF00FFFF, 0xFFFF00FF, 0xFFFFFF00
void fn_8014601C(Registry *self);

// Predicate: the volume is the one for this handle
int fn_80145CB0(void *elem, int handle)
{
    if (!elem || !handle) {
        return 0;
    }
    Volume *v = (Volume *)elem;
    if (v->handle == handle) {
        return 1;
    }
    return 0;
}

// Predicate: the element is this handle
int fn_80145D24(int elem, int handle)
{
    if (!elem || !handle) {
        return 0;
    }
    if (elem == handle) {
        return 1;
    }
    return 0;
}

void fn_80145D8C(register Registry *self)
{
    List_Clear(self->lists[0]);
    List_Clear(self->lists[1]);
    List_Clear(self->lists[3]);
    List_Clear(self->lists[2]);
    List_Clear(self->lists[4]);
}

void fn_80145DF8(register Registry *self)
{
    int i;
    for (i = 0; i < List_Count(self->lists[0]); i++) {
        Volume *v = (Volume *)List_Get(self->lists[0], i);
        if (v) {
            delete v;
        }
    }
    int j;
    for (j = 0; j < List_Count(self->lists[1]); j++) {
        Volume *v = (Volume *)List_Get(self->lists[1], j);
        if (v) {
            delete v;
        }
    }
    int k;
    for (k = 0; k < List_Count(self->lists[3]); k++) {
        Volume *v = (Volume *)List_Get(self->lists[3], k);
        if (v) {
            delete v;
        }
    }
    int l;
    for (l = 0; l < List_Count(self->lists[2]); l++) {
        Volume *v = (Volume *)List_Get(self->lists[2], l);
        if (v) {
            delete v;
        }
    }
    List_Clear(self->lists[0]);
    List_Clear(self->lists[1]);
    List_Clear(self->lists[3]);
    List_Clear(self->lists[2]);
    List_Clear(self->lists[5]);
}

void fn_80145FE4(register Registry *self)
{
    fn_8014601C(self);
}

// Rebuilds list 5 from the level's path links that climb more than 1 unit
void fn_8014601C(register Registry *self)
{
    List_Clear(self->lists[5]);
    Level *level = fn_80430050(lbl_8052F060);
    for (int i = 0; i < level->nodeCount; i++) {
        PathNode *node = &level->nodes[i];
        void *links = fn_80444984(node, 0);
        for (int j = 0; j < fn_80444740(links); j++) {
            void *link = fn_80444770(links, j);
            Vector from;
            Vector to;
            Vector_Copy(&from, fn_80444688(fn_80444904(link, 0)));
            Vector_Copy(&to, fn_80444688(fn_80444984(link, 0)));
            if (to.z - from.z - 1.0f <= 0.0f) {
                continue;
            }
            register float dist = fn_8015E580(&from, &to);
            if (to.z - from.z < 0.0f ? -(to.z - from.z) < dist : to.z - from.z < dist) {
                continue;
            }
            if (fn_804445D8(link)) {
                List_Add(self->lists[5], link);
            } else if (fn_804445A4(link)) {
                Vector dir;
                Vector_Sub(&dir, fn_80444688(fn_80444984(link, 0)), fn_80444688(fn_80444904(link, 0)));
                Vector_Normalize(&dir);
                if (Vector_Dot(&dir, &lbl_80593DE0) > 0.5) {
                    List_Add(self->lists[5], link);
                }
            }
        }
    }
}

// The list-5 link whose midpoint is above pos and 2 to 5 units from it
void *fn_8014630C(register Registry *self, Vector *pos)
{
    for (int i = 0; i < List_Count(self->lists[5]); i++) {
        PathLink *link = (PathLink *)List_Get(self->lists[5], i);
        if (!link) {
            continue;
        }
        if (fn_80444D6C(link) || fn_80444DE0(fn_80444904(link, 0)) || fn_80444DE0(fn_80444984(link, 0))) {
            continue;
        }
        Vector mid;
        Vector_Add(&mid, fn_80444688(fn_80444904(link, 0)), fn_80444688(fn_80444984(link, 0)));
        fn_80435530(&mid, 0.5f);
        if (mid.z <= pos->z) {
            continue;
        }
        float d = fn_8015E580(&mid, pos);
        if (d >= 2.0f && d <= 5.0f) {
            return link;
        }
    }
    return 0;
}

// Whether p is inside the volume's outline (on the inner side of every edge)
int fn_801464E4(register Volume *self, Vector *p)
{
    for (unsigned int i = 0; i < self->edgeCount; i++) {
        Vector *a = &self->from[i];
        Vector *b = &self->to[i];
        float c = (p->y - a->y) * (b->x - a->x) - (p->x - a->x) * (b->y - a->y);
        if (c < 0.0f) {
            continue;
        }
        if (c > 0.0f) {
            return 0;
        } else {
        }
    }
    return 1;
}

// The normal of the outline edge nearest p, flattened to z = 0
void fn_80146604(register Volume *self, Vector *p, Vector *out)
{
    Vector best;
    float bestDist = 3.4028235e+38f;
    for (unsigned int i = 0; i < self->edgeCount; i++) {
        Vector q;
        Vector a;
        Vector b;
        Vector_Copy(&q, p);
        Vector_Copy(&a, &self->from[i]);
        Vector_Copy(&b, &self->to[i]);
        q.z = a.z = b.z = 0.0f;
        Vector c;
        Geom_ClosestOnSegment(&q, &a, &b, &c);
        float d = Vector_Distance(&c, &q);
        if (d < bestDist) {
            Vector_Copy(&best, &self->normal[i]);
            bestDist = d;
        }
    }
    Vector_Copy(out, &best);
    return;
}

// The flat distance from p to the volume's outline
float fn_801467AC(register Volume *self, Vector *p)
{
    float bestDist = 3.4028235e+38f;
    for (unsigned int i = 0; i < self->edgeCount; i++) {
        Vector q;
        Vector a;
        Vector b;
        Vector_Copy(&q, p);
        Vector_Copy(&a, &self->from[i]);
        Vector_Copy(&b, &self->to[i]);
        q.z = a.z = b.z = 0.0f;
        Vector c;
        Geom_ClosestOnSegment(&q, &a, &b, &c);
        float d = Vector_Distance(&c, &q);
        if (d < bestDist) {
            bestDist = d;
        }
    }
    return bestDist;
}

// Whether the flat segment from-to crosses the volume's outline
int fn_80146918(register Volume *self, Vector *from, Vector *to, Vector *hit)
{
    for (unsigned int i = 0; i < self->edgeCount; i++) {
        Vector p;
        Vector q;
        Vector a;
        Vector b;
        Vector_Copy(&p, from);
        Vector_Copy(&q, to);
        Vector_Copy(&a, &self->from[i]);
        Vector_Copy(&b, &self->to[i]);
        p.z = q.z = a.z = b.z = 0.0f;
        float t = fn_801BB7EC(&a, &b, &p, &q, hit, 0);
        if (t == 0.0f) {
            return 1;
        }
    }
    return 0;
}

__asm__(".section .rodata\n\t.long 0x6F727068\n\t.long 0x6F727068\n\t.long 0x6F727068\n\t.long 0x6F727068\n\t.long 0x6F727068\n\t.long 0x6F727068\n\t.text"); // 0x8049B0BC-0x8049B0D4, lbl_8049B0BC

// The outline crossing of the flat segment from-to nearest from; a leftover debug pass computes each edge's midpoint
int fn_80146A88(register Volume *self, Vector *from, Vector *to, Vector *hit)
{
    Vector best;
    float bestDist = 3.4028235e+38f;
    for (unsigned int i = 0; i < self->edgeCount; i++) {
        Colors colors = lbl_8049B0BC;
        Vector mid;
        fn_80447C38(&mid);
        Vector_Add(&mid, &self->from[i], &self->to[i]);
        fn_80435530(&mid, 0.5f);
    }
    Vector p;
    Vector q;
    Vector_Copy(&p, from);
    Vector_Copy(&q, to);
    p.z = self->from[0].z;
    q.z = p.z;
    for (unsigned int j = 0; j < self->edgeCount; j++) {
        Vector a;
        Vector b;
        Vector e0;
        Vector e1;
        Vector_Copy(&a, from);
        Vector_Copy(&b, to);
        Vector_Copy(&e0, &self->from[j]);
        Vector_Copy(&e1, &self->to[j]);
        a.z = b.z = e0.z = e1.z = 0.0f;
        Vector h;
        float t = fn_801BB7EC(&e0, &e1, &a, &b, &h, 0);
        float d = Vector_Distance(&h, &a);
        if (t < 0.1f && d < bestDist) {
            Vector_Copy(&best, &h);
            bestDist = d;
        }
    }
    if (bestDist != 3.4028235e+38f) {
        Vector_Copy(hit, &best);
        return 1;
    }
    return 0;
}

// Clips the segment a-b (direction dir) to the side of the plane n.p = d below it; 0 if it lies wholly above
int fn_80146DA4(Vector *a, Vector *b, Vector *dir, Vector *n, float d)
{
    float da = Vector_Dot(a, n);
    float db = Vector_Dot(b, n);
    float t;
    float k;
    if (da > d) {
        if (db > d) {
            return 0;
        }
        k = -Vector_Dot(dir, n);
        t = (da - d) / k;
        Vector_AddScaledTo(a, dir, t);
    } else if (db > d) {
        k = Vector_Dot(dir, n);
        t = (d - da) / k;
        Vector_AddScaled(b, a, dir, t);
    }
    return 1;
}

// Builds the volume's outline from its entity's hull: one edge per near-vertical plane where it meets the
// downward-facing plane, clipped by the other planes, in world space; the centre is the mean of the edge starts
void fn_80146ED0(Volume *vol)
{
    if (!vol) {
        return;
    }
    Ent *e = gameThing_FromHandle(vol->handle);
    if (!e || !gameThing_IsRegion(e)) {
        return;
    }
    Ent *o = e;
    if (!fn_8009AD80(*o)) {
        return;
    }
    Vector *ground = 0;
    Vector *pl = fn_8009AD80(*o)->hull->planes;
    unsigned int n = fn_8009AD80(*o)->hull->planeCount;
    unsigned int i;
    float dot;
    for (i = 0; i < n; i++, pl++) {
        dot = Vector_Dot(pl, &lbl_80593DE0);
        if (dot < -0.5f) {
            ground = pl;
            break;
        }
    }
    if (!ground) {
        return;
    }
    register Hull *hull = fn_8009AD80(*o)->hull;
    pl = hull->planes;
    for (unsigned int j = 0; j < n; j++, pl++) {
        Vector nrm;
        Vector_Copy(&nrm, pl);
        Vector_Normalize(&nrm);
        dot = Vector_Dot(&nrm, &lbl_80593DE0);
        if (dot > -0.25f && dot < 0.25f) {
            Vector point;
            Vector dir;
            if (fn_801BBCBC(pl, ground, &point, &dir)) {
                Vector a;
                Vector b;
                Vector_AddScaled(&a, &point, &dir, 1000.0f);
                fn_80433FFC(&dir);
                Vector_AddScaled(&b, &point, &dir, 1000.0f);
                unsigned int k = vol->edgeCount;
                Vector *from = &vol->from[k];
                Vector *to = &vol->to[k];
                Vector *normal = &vol->normal[k];
                fn_804354B8(from, fn_8042FB28(&a));
                fn_80436100(from, &o->xform);
                fn_804354B8(to, fn_8042FB28(&b));
                fn_80436100(to, &o->xform);
                fn_804354B8(normal, fn_8042FB28(pl));
                fn_80435754(normal, &o->xform);
                normal->z = 0.0f;
                Vector_Normalize(normal);
                vol->edgeCount++;
            }
        }
    }
    Mat4 inv;
    fn_8042D7B0(&inv);
    fn_80434420(&inv, &o->xform);
    register Hull *hull2 = fn_8009AD80(*o)->hull;
    pl = hull2->planes;
    for (unsigned int p = 0; p < n; p++, pl++) {
        Vector a;
        Vector b;
        Vector d;
        for (unsigned int k = 0; k < vol->edgeCount; k++) {
            Vector_Copy(&a, &vol->from[k]);
            Vector_Copy(&b, &vol->to[k]);
            fn_80436100(&a, &inv);
            fn_80436100(&b, &inv);
            Vector_Copy(&d, &b);
            Vector_SubFrom(&d, &a);
            Vector_Normalize(&d);
            dot = Vector_Dot(&d, pl);
            if (dot < -0.75f || dot > 0.75f) {
                if (fn_80146DA4(&a, &b, &d, pl, pl->w)) {
                    fn_80436100(&a, &o->xform);
                    fn_80436100(&b, &o->xform);
                    Vector_Copy(&vol->from[k], &a);
                    Vector_Copy(&vol->to[k], &b);
                }
            }
        }
    }
    Vector c;
    fn_80447C38(&c);
    for (unsigned int k = 0; k < vol->edgeCount; k++) {
        Vector_AddTo(&c, &vol->from[k]);
    }
    fn_80435530(&c, 1.0f / Math_IntToFloat(vol->edgeCount));
    c.z = 0.0f;
    Vector_Copy(&vol->center, &c);
}

// Whether pos (or, without one, the AI's actor) is inside the hull of any list-2 volume
int fn_801475D8(register Registry *self, void *ai, Vector *pos)
{
    Ent *actor = AI_GetEntity(ai);
    for (int i = 0; i < AI_GetRingOutCount(self); i++) {
        Volume *v = AI_GetRingOut(self, i);
        if (v) {
            Ent &e = *gameThing_FromHandle(v->handle);
            if (&e && gameThing_IsRegion(&e)) {
                void *level = fn_80430050(lbl_8052F060);
                Mat4 inv;
                fn_8042D7B0(&inv);
                fn_80434420(&inv, &e.xform);
                Vector p;
                if (!pos) {
                    Vector_Copy(&p, fn_800B1724(actor));
                } else {
                    Vector_Copy(&p, pos);
                }
                Vector local;
                Vector_Copy(&local, &p);
                fn_80436100(&local, &inv);
                if (fn_8004D2D8(&local, fn_8009AD80(e)->hull->planes, fn_8009AD80(e)->hull->planeCount)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void fn_801477B0(register Registry *self, int handle, int owner)
{
    if (gameThing_FromHandle(handle)) {
        int idx = List_Find(self->lists[0], handle, fn_80145CB0);
        if (idx == -1) {
            DamageVolume *v = new DamageVolume;
            v->handle = handle;
            v->owner = owner;
            fn_80146ED0(v);
            List_Add(self->lists[0], v);
            fn_8009B994(v, 0);
        }
    }
}

void fn_80147884(register Registry *self, int handle)
{
    int idx = List_Find(self->lists[0], handle, fn_80145CB0);
    if (idx != -1) {
        DamageVolume *v = (DamageVolume *)List_Get(self->lists[0], idx);
        if (!v) {
            return;
        }
        Ent &e = *gameThing_FromHandle(handle);
        if (&e && gameThing_IsRegion(&e)) {
            fn_8009B994(v, 1);
        }
        idx = List_Remove(self->lists[0], v);
        delete v;
    }
}

void fn_80147968(register Registry *self, int owner, int handle)
{
    if (gameThing_FromHandle(handle)) {
        int idx = List_Find(self->lists[1], handle, fn_80145CB0);
        DefendVolume *v = new DefendVolume;
        v->handle = handle;
        v->owner = owner;
        fn_80146ED0(v);
        List_Add(self->lists[1], v);
    }
}

void fn_80147A20(register Registry *self, int owner, int handle)
{
    int idx = List_Find(self->lists[1], handle, fn_80145CB0);
    if (idx != -1) {
        DefendVolume *v = (DefendVolume *)List_Get(self->lists[1], idx);
        if (!v) {
            return;
        }
        idx = List_Remove(self->lists[1], v);
        delete v;
    }
}

// The list-1 volume that holds this actor
DefendVolume *fn_80147ACC(register Registry *self, Ent *actor)
{
    for (int i = 0; i < AI_GetDefendRegionCount(self); i++) {
        DefendVolume *v = AI_GetDefendRegion(self, i);
        if (!v) {
            continue;
        }
        if (v->owner == gameThing_GetHandle(actor)) {
            return v;
        }
    }
    return 0;
}

void fn_80147B88(register Registry *self, int handle)
{
    if (gameThing_FromHandle(handle)) {
        int idx = List_Find(self->lists[2], handle, fn_80145CB0);
        if (idx == -1) {
            RingOutVolume *v = new RingOutVolume;
            v->handle = handle;
            fn_80146ED0(v);
            List_Add(self->lists[2], v);
        }
    }
}

void fn_80147C40(register Registry *self, int handle)
{
    if (gameThing_FromHandle(handle)) {
        int idx = List_Find(self->lists[3], handle, fn_80145CB0);
        if (idx == -1) {
            RooftopVolume *v = new RooftopVolume;
            v->handle = handle;
            fn_80146ED0(v);
            List_Add(self->lists[3], v);
        }
    }
}

// List 4 holds bare handles
void fn_80147CF8(register Registry *self, int handle)
{
    if (!handle) {
        return;
    }
    void *e = gameThing_FromHandle(handle);
    if (!e) {
        return;
    }
    List_Add(self->lists[4], (void *)handle);
}

void fn_80147D68(register Registry *self, int handle)
{
    int idx = List_Find(self->lists[4], handle, (Pred)fn_80145D24);
    if (idx != -1) {
        idx = List_Remove(self->lists[4], (void *)handle);
    }
}
}
