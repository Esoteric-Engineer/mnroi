// Picks the nearest valid target in range (GLOBALS 3.0 radius, PLAYER 0xF4 facing floor).

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct Ent {
    int pad;
};

struct PEnt : Ent { // matching_notes 44
    int x;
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
    int pad184c;
};

extern "C" {
PEnt *Entity_GetActor(void *self);
void fn_8004E9C8(Query *q);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int bit);
void fn_80434D18(Query *q, void *ignore);
void fn_8004E4B4(Query *q, void *pos, float r, void *world);
void *fn_800B1CC8(Ent &actor);
void *fn_800B1724(Ent &actor);
Vector *fn_800B1750(Ent &actor);
float fn_800B1884(Ent &actor, int id);
int fn_800CDA20(void *self);
void fn_800CE158(void *self, int a);
int fn_80434C2CT(Slot *s) __asm__("fn_80434C2C");
int gameThing_IsActorK(void *c);
void *gameThing_AsActorK(void *c);
int fn_800F5CC8(void *self, void *c, int a);
int gameThing_IsProp(void *c);
void *gameThing_AsProp(void *c);
int fn_8008572C(void *a, void *b);
int fn_8008582C(void *actor);
void *fn_800B24AC(void *c);
void *fn_80318E84(void *p);
void fn_80434BA4(Vector *out, void *v);
void Vector_Copy(Vector *dst, void *src);
void Vector_Sub(Vector *out, Vector *a, void *b);
void Vector_Normalize(Vector *v);
float Vector_Dot(Vector *a, Vector *b);
}

extern "C" void *fn_800C94C8(register void *self)
{
    Query q;
    Ent *cand;
    void *best;
    fn_8004E9C8(&q);
    if (!Entity_GetActor(self) || !fn_800B1CC8(*Entity_GetActor(self)) || fn_800CDA20(self))
        return 0;
    fn_800CE158(self, 0);
    fn_80434C88(&q);
    fn_80434CDC(&q, 2);
    fn_80434CDC(&q, 8);
    fn_80434D18(&q, Entity_GetActor(self));
    fn_8004E4B4(&q, fn_800B1724(*Entity_GetActor(self)), 3.0f, fn_800B1CC8(*Entity_GetActor(self)));
    best = 0;
    Vector v0;
    float bestScore;
    float score;
    float f;
    unsigned int i;
    bestScore = 99999.9f;
    for (i = 0; i < q.count; i++) {
        cand = (Ent *)(PEnt *)fn_80434C2CT(&q.slot[i]);
        if (!cand || !gameThing_IsActorK(cand) || !fn_800F5CC8(self, gameThing_AsActorK(cand), 0))
            continue;
        score = q.slot[i].dist;
        if (gameThing_IsProp(cand) && !fn_8008572C(Entity_GetActor(self), gameThing_AsProp(cand))) {
            if (q.slot[i].dist > 1.0f || fn_8008582C(Entity_GetActor(self)))
                continue;
            score = score + 200.0f;
        }
        Vector v2;
        if (fn_800B24AC(cand))
            fn_80434BA4(&v2, fn_80318E84(fn_800B24AC(cand)));
        else
            Vector_Copy(&v2, fn_800B1724(*cand));
        Vector v3;
        Vector_Sub(&v3, &v2, fn_800B1724(*Entity_GetActor(self)));
        v3.z = 0.0f;
        Vector_Normalize(&v3);
        f = Vector_Dot(&v3, fn_800B1750(*Entity_GetActor(self)));
        if (f < fn_800B1884(*Entity_GetActor(self), 0xF4))
            continue;
        score = score - f * 100.0f;
        if (score < bestScore) {
            bestScore = score;
            best = cand;
        }
    }
    return best;
}
