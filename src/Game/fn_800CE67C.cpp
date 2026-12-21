// More controller states: ledge, walls, flight, swing, zipline, wire pickup, hover (docs/controller.md row 9).

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

class Placement
{
public:
    char d[0x40];
    Placement();
};

struct Ent {
    int f0;
};

class ActorBase : public Ent
{
public:
    char pad4[0x194];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0();
    virtual void vA8();
    virtual int vB0();
};

class Actor : public ActorBase
{
};

class Controller // 0x3B0 bytes
{
public:
    char pad0[0x3AC];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(int state);
    virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80();
    virtual void v88(); virtual void v90(); virtual void v98(); virtual void vA0(); virtual void vA8();
    virtual void vB0();
    virtual void *vB8();
};

class ActorController : public Controller // 0x960 bytes
{
};

extern "C" {
int fn_800CC2E0(Controller *self);
Actor *Entity_GetActor(Controller *self);
Vector *fn_800B1724(Ent &actor);
Vector *fn_800B1750(Ent &actor);
void fn_800B16D8(Ent &actor, Vector *out);
void *fn_800B24AC(Ent &actor);
void *fn_800B1CC8(Ent &actor);
Vector *fn_8042FB28(Vector *v);
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Negate(Vector *dst, Vector *src);
void Vector_AddScaledTo(Vector *v, Vector *dir, float t);
int fn_8004A758(Vector *a, Vector *b, float r, int mask, Placement *p, void *d, void *e, int f, int g);
Vector *fn_80437168(Placement *p);
float fn_80434E0C(Placement *p);
void fn_8005A9B8(Ent &actor, Vector *dir);
int fn_80048EBC(void *a, Vector *v, int b, int c, int d, float f, int e);
int fn_800C8CCC(ActorController *self, int motion, float f, int a, Vector *to);
void fn_800C7FF4(ActorController *self, Vector *to, float time);
void fn_800C85C8(ActorController *self, Ent *thing, Ent *owner);
int fn_800489BC(Placement *p);
ActorBase *fn_80048A74(Placement *p);
ActorBase *fn_80048B44(Placement *p);
int fn_800B0CFC(Ent *e);
ActorBase *fn_80048958(Placement *p);
int fn_8010CDCC(Ent &actor, int event, void *target, int a3, int a4, int a5, int a6);
Controller *fn_80085928(void *actor);
int fn_80097CE8(Ent &actor, int anim, int mode, float speed, int set, float blend, float f);
void fn_800BD2D0(ActorController *self, unsigned int ms);
}

extern "C" int fn_800CE67C(register ActorController *self, float a, Vector *to)
{
    if (fn_800CC2E0(self))
        return 0;
    float drop = fn_800B1724(*Entity_GetActor(self))->z - a;
    float lift = drop + 2.515f;
    Vector pos;
    fn_800B16D8(*Entity_GetActor(self), &pos);
    fn_8042FB28(&pos)->z -= lift;
    Vector from;
    Vector_Copy(&from, &pos);
    fn_8042FB28(&from)->z += 2.315f;
    Placement p;
    int hit = fn_8004A758(&from, to, 1.5f, 0x48041, &p, fn_800B24AC(*Entity_GetActor(self)),
                          fn_800B1CC8(*Entity_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    if ((fn_80437168(&p)->z < 0.0f ? -fn_80437168(&p)->z : fn_80437168(&p)->z) > 0.2f)
        return 0;
    Vector dir;
    Vector_Negate(&dir, fn_80437168(&p));
    hit = fn_8004A758(&from, &dir, 1.5f, 0x48041, &p, fn_800B24AC(*Entity_GetActor(self)),
                      fn_800B1CC8(*Entity_GetActor(self)), 0, 10);
    if (!hit)
        return 0;
    fn_8005A9B8(*Entity_GetActor(self), &dir);
    float dist = fn_80434E0C(&p) - 0.76f;
    Vector_AddScaledTo(&pos, fn_800B1750(*Entity_GetActor(self)), dist);
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Entity_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    pos.z += 0.45f;
    if (fn_80048EBC(self->vB8(), &pos, 0, 0, Entity_GetActor(self)->vB0(), -0.11f, 0))
        return 0;
    if (!fn_800C8CCC(self, 0x11A, 0.2f, 0, &pos))
        return 0;
    fn_800C7FF4(self, &pos, 0.1f);
    fn_800C85C8(self, 0, 0);
    if (fn_800489BC(&p) || fn_80048B44(&p)) {
        Ent *thing;
        thing = (Ent *)fn_80048A74(&p);
        if (!thing)
            thing = (Ent *)fn_80048B44(&p);
        if (thing && fn_800B0CFC(thing))
            fn_800C85C8(self, thing, (Ent *)fn_80048958(&p));
    }
    fn_8010CDCC(*Entity_GetActor(self), 0x35, 0, 0, 0, 0, 0);
    fn_80085928(Entity_GetActor(self))->v30(9);
    int ms = fn_80097CE8(*Entity_GetActor(self), 0x11B, 0, 30.0f, 0, 7.5f, -1.0f);
    if (ms > 0)
        fn_800BD2D0(self, ms);
    return 1;
}
