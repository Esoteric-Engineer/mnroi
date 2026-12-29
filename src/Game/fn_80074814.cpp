// The per-frame passes over a world's entities: timers, movement, sectors and regions, proximity and effects
// (docs/physics.md row 14).

inline int sn_return_decl(int a) { return a; }

// .rodata 0x804879A0-0x80487B74: read by no code
__asm__(".section .rodata\n\t.balign 8\n\t.type debris_names,@object\ndebris_names:\n"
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
        "\t.asciz \"debWood\"\n\t.balign 8\n"
        "\t.size debris_names,0x1B0\n"
        "\t.type assert_format,@object\nassert_format:\n\t.asciz \"Assert: %s:%i %s (%s)\"\n\t.balign 4\n"
        "\t.asciz \"%i\"\n\t.balign 4\n\t.asciz \"%.3f\"\n\t.balign 4\n\t.size assert_format,0x24\n\t.text");

struct Row {
    float x, y, z, w;
};

class Vector : public Row
{
public:
    Vector();
} __attribute__((aligned(8)));

class Transform
{
public:
    char d[0x40];
    Transform(void *transform) __asm__("fn_80441BE4");
} __attribute__((aligned(8)));

class Placement // a ray's hit record
{
public:
    char d[0x40];
    Placement();
} __attribute__((aligned(8)));

class Effect
{
public:
    char pad0[0x78];
    Effect *next;       // +0x78
    char pad7C[0x88 - 0x7C];
    unsigned int flags; // +0x88
    char pad8C[0x9C - 0x8C];
    unsigned int frame; // +0x9C
    char padA0;
    char fA1;
    char padA2[0xC8 - 0xA2];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50();
    virtual void Update(); // +0x58
};

struct Skeleton {
    char pad0[0xB];
    unsigned char planeCount; // +0xB
    char padC[0x84 - 0xC];
    void *planes;             // +0x84
};

struct Rig {
    Skeleton *skel;
    char pad4[0x38 - 4];
    int f38;
    int f3C;
};

struct Model;

struct Sector {
    char pad0[0x12];
    unsigned short regionCount; // +0x12
    char pad14[0x58 - 0x14];
    Model *regions[1];          // +0x58
};

struct Ent {
    unsigned char kind;
    unsigned char moveType;
    char pad2[2];
    void *world;           // +0x4
    char pad8[0x14 - 8];
    Sector *sector;        // +0x14
    char pad18[0x2C - 0x18];
    unsigned int flags;    // +0x2C
    char pad30[0x48 - 0x30];
    float proxRadius;      // +0x48
    float height;
    char pad50[0x78 - 0x50];
    Row mtx[4];            // +0x78
    char padB8[0x11C - 0xB8];
    unsigned int inRegions; // +0x11C
    char pad120[0x154 - 0x120];
    Effect *effects;       // +0x154
    char pad158[0x168 - 0x158];
    void *f168;
    char pad16C[0x174 - 0x16C];
    void *physModel;       // +0x174
    char pad178[0x180 - 0x178];
    void *body;            // +0x180
    char pad184[0x198 - 0x184];
    virtual void v08();
    virtual void TimeUp(); // +0x10, a guess
};

struct Model : Ent {
    char pad19C[0x240 - 0x19C];
    unsigned int f240;
    char pad244[4];
    char inverse[0x40]; // +0x248, a guess
};

struct Prop : Model {
    char pad288[0x290 - 0x288];
    unsigned int f290;
    char pad294[0x2DC - 0x294];
    float friction;             // +0x2DC, set once the time below has passed
    unsigned int frictionTime;
};

struct Projectile : Model {
    char pad288[0x2D0 - 0x288];
    Row velocity; // +0x2D0
};

class Controller
{
public:
    char pad0[0x3AC];
    virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38();
    virtual void Update(); // +0x40
};

struct Actor : Model {
    char pad288[0x3DC - 0x288];
    Controller *controller; // +0x3DC
};

struct World {
    char pad0[0x130];
    Ent *live; // +0x130
};

struct Slot;

struct Query {
    char d[0x1850];
} __attribute__((aligned(8)));

int lbl_8066B87C = 0;
int lbl_8066B880[2] = { 0, 0 };

extern int lbl_8066B63C __attribute__((section(".sdata")));
extern unsigned int lbl_8066C7D8 __attribute__((section(".sbss"))); // the frame counter
extern int lbl_8066D568 __attribute__((section(".sbss")));
extern int lbl_8066D808 __attribute__((section(".sbss")));
extern char lbl_80593BE8[]; // the game clock
extern char lbl_8064AA80[];

extern "C" {
int memcmp(const void *a, const void *b, unsigned int n);

float Clock_GetGameDelta(void *clock);
unsigned int Clock_GetGameMs(void *clock);
int fn_80441AD8(void *clock);
void Matrix_Copy(void *dst, void *src);
void Vector_AddScaledTo(Vector *v, Vector *dir, float s);
void Vector_Copy(Row *dst, Row *src);
float Vector_NormalizeLen(Vector *v);
void Vector_Scale(Vector *out, Row *v, float s);
void Vector_TransformPoint(Vector *out, Vector *v, void *m);

Actor *gameThing_AsActor(Ent *e);
Model *gameThing_AsModel(Ent *e);
Projectile *gameThing_AsProjectile(Ent *e);
Prop *gameThing_AsProp(Ent *e);
void gameThing_AssignHandle(Ent *e);
void gameThing_Disable(Ent *e, int on);
int gameThing_GetHandle(Ent *e);
int gameThing_HasModel(Ent *e);
int gameThing_IsActor(Ent *e);
int gameThing_IsDisabled(Ent *e);
int gameThing_IsProjectile(Ent *e);
int gameThing_IsProp(Ent *e);
int gameThing_IsRemoved(Ent *e);
void gameThing_Remove(Ent *e, int a, int b);

int fn_8003FD60(int handle, int b);
int fn_80041F00(int handle);
int fn_8004B734(Vector *from, Vector *dir, float len, unsigned int mask, int a, int *part, Placement *hit, Sector *sector, int b);
int fn_8004D2D8(Vector *p, void *planes, int count);
int fn_8004D8AC(Vector *pos, float a, float b, int c);
Sector *fn_8004DCA0(Sector *sector, Vector *pos);
Slot *fn_8004E334(Query *q);
void fn_8004E4B4(Query *q, Vector *pos, float r, Sector *sector);
void fn_8004E69C(Query *q, Vector *pos, float r, float height, Sector *sector);
void fn_8004E9C8(Query *q);
int fn_8005287C();
void fn_8005A778(Ent *e);
int fn_8005ABF0(Ent *e);
void Physics_ReleaseBody(Ent *e, int a);
void fn_800661EC(Ent *e, Row *out);
void Physics_SetFriction(Ent *e, float f);
float Physics_GetSpeed(Ent &e);
void fn_80069124(Ent *e);
void *Ragdoll_Find(Ent *e);
void fn_8007233C(void *ragdoll);
void fn_8007E564(Ent *e, Ent *other);
int fn_80085AF0(Actor *a);
int fn_80085EBC(Actor *a);
int fn_80085EEC(Actor *a);
int fn_80095608(Ent *e);
int fn_8009AC94(Ent *e);
Rig *fn_8009AD80(Model *m);
void fn_8009D818(Actor *a);
void fn_8009F010(Projectile *p, int v);
void fn_8009F51C(Projectile *p);
void fn_8009FBE0(Projectile *p, Placement *hit, int part);
int fn_800A0E34(Projectile *p);
void fn_800A3C14(Prop *p);
int fn_800A4250(Prop *p);
int fn_800A4568(Prop *p);
int fn_800A46E8(Prop *p);
void fn_800A481C(Model *region, Ent *e, unsigned int bit);
void fn_800A493C(Model *region, Ent *e, unsigned int bit);
void fn_800A9FF4(void *sensor);
int fn_800AA5BC(void *sensor);
int fn_800AECF4(Ent *e, Sector *sector, int flag);
void fn_800AEDD0(Ent *e);
void fn_800AF6C8(Ent *e);
int fn_800B0BEC(Ent *e);
int fn_800B0FE8(Ent *e);
int fn_800B10D8(Ent *e);
int fn_800B1228(Ent *e);
int fn_800B1318(Ent *e);
void *fn_800B1518(Ent *e);
void fn_800B1694(Ent *e, Vector *pos);
Vector *fn_800B1724(Ent *e);
int fn_800B1A98(Ent *e);
Ent *fn_800B1AC4(Ent *e);
Sector *fn_800B1CC8(Ent *e);
unsigned int fn_800B1F54(Ent *e);
void fn_800B1FA8(Ent *e, int ms);
void *fn_800B24AC(Ent *e);
unsigned int fn_8010C7EC(void *random, int lo, int hi);
void *fn_80114950(int handle, int id);
void fn_801A5B1C(Rig *rig, float a, float b);
void fn_801A5F8C(Rig *rig, float dt);
void *fn_80318EA8(void *body);
void fn_803934E4(Ent *e, int a);
float fn_8039C96C(Effect *e);
int fn_8039D01C(Effect *e);
int fn_8039D738(Effect *e);
void fn_8039D768(Effect *e);
void fn_8039D794(Effect *e);
int fn_8039D7F0(Effect *e);
void fn_803A1288(void *manager, Effect *e, int a);

int fn_80433EE0(void *p);
void fn_80434BA4(Row *dst, void *src);
Ent *fn_80434C2C(Slot *s);
void fn_80434C88(Query *q);
void fn_80434CDC(Query *q, int kind);
void fn_80434D18(Query *q, Ent *ignore);
float fn_80434E0C(Placement *hit);
void *fn_8043BEB8(void *transform, int axis);
void *fn_8043E450(void *a, int b);
void *fn_80441B98(Transform *t, int axis);
void fn_80441C54(World *world, unsigned int mask);
Sector *fn_80441C90(Vector *pos, Sector *from);

void fn_80074954(register Ent *self);
void fn_80074D64(register Ent *self);
void fn_800758B0(register Ent *self);
void fn_80075C4C(register Ent *self);
void fn_80075DCC(register Ent *self);
void fn_80075E60(register Ent *self);
void fn_80076060(register Ent *self, void *a, void *b, int c);

void World_UpdateEntities(register World *self)
{
    lbl_8066B87C = 0;
    Ent *e;
    Ent *next;
    for (e = self->live; e; e = next) {
        if (!gameThing_GetHandle(e))
            gameThing_AssignHandle(e);
        next = fn_800B1AC4(e);
        fn_80074954(e);
    }
}

void World_MoveEntities(register World *self)
{
    Ent *e;
    Ent *next;
    for (e = self->live; e; e = next) {
        next = fn_800B1AC4(e);
        int removed = gameThing_IsRemoved(e);
        fn_80074D64(e);
    }
    fn_80441C54(self, 4);
}

int fn_8007492C(register Ent *self)
{
    return 1;
}

void fn_80074954(register Ent *self)
{
    if (!(self->flags & 0x1000000) && fn_800B1F54(self) && fn_800B1F54(self) < Clock_GetGameMs(lbl_80593BE8) && !fn_80095608(self)) {
        if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self)) && (self->flags & 0x20000000)) {
            if (fn_8007492C(self)) {
                fn_801A5B1C(fn_8009AD80(gameThing_AsModel(self)), 0.0f, 1000.0f);
                self->flags &= ~0x20000000;
                fn_800B1FA8(self, 1000);
            }
        } else if (fn_800B10D8(self)) {
            gameThing_Disable(self, 1);
        } else {
            fn_80075DCC(self);
        }
    }
    if (self->flags & 0x1000000) {
        if (!fn_800B1228(self)) {
            if (fn_80041F00(gameThing_GetHandle(self)) && gameThing_IsProp(self) && fn_800A4568(gameThing_AsProp(self)) &&
                !fn_800A46E8(gameThing_AsProp(self))) {
                gameThing_Disable(self, 1);
                self->flags &= ~0x1000000;
            } else {
                self->TimeUp();
            }
        } else {
            fn_800AEDD0(self);
            if (self->world)
                fn_800AF6C8(self);
            fn_803934E4(self, 0);
            Physics_ReleaseBody(self, 1);
        }
        return;
    }
    if (self->effects)
        fn_80075E60(self);
    if (!fn_800B1A98(self))
        goto done;
    if (fn_800B0FE8(self))
        fn_80075C4C(self);
    switch (fn_800B0BEC(self)) {
    case 0:
    case 7: {
        Actor *actor = gameThing_AsActor(self);
        if (!fn_80085EEC(actor) && fn_8005287C())
            fn_8009D818(actor);
        if (actor->controller && !fn_80085AF0(actor))
            actor->controller->Update();
        break;
    }
    case 4:
        fn_8009F51C(gameThing_AsProjectile(self));
        break;
    case 12:
        if (fn_800AA5BC(fn_800B1518(self)))
            fn_800A9FF4(fn_800B1518(self));
        break;
    }
done:
    if (!gameThing_GetHandle(self))
        gameThing_AssignHandle(self);
}

void fn_80074D64(register Ent *self)
{
    if (fn_8003FD60(gameThing_GetHandle(self), 0)) {
        if (self->physModel)
            fn_80069124(self);
        return;
    }
    Rig *rig;
    Model *model = gameThing_AsModel(self);
    if (gameThing_HasModel(self) && (rig = fn_8009AD80(model))) {
        if (lbl_8066B63C && fn_8005ABF0(self) && Physics_GetSpeed(*gameThing_AsModel(self)) > fn_8010C7EC(&lbl_8066D808, 1, 101) &&
            fn_800B1724(self)->z > -30.0f && !self->f168) {
            int now = Clock_GetGameMs(lbl_80593BE8);
            if (now - lbl_8066B880[0] > 500) {
                self->f168 = fn_80114950(gameThing_GetHandle(self), 0x36);
                lbl_8066B880[0] = now;
            }
        }
        fn_801A5F8C(rig, Clock_GetGameDelta(lbl_80593BE8));
    }
    if (!(self->flags & 0x80000000)) {
        switch (self->moveType) {
        case 0:
            fn_800758B0(self);
            self->flags |= 0x80000000;
            break;
        case 1:
            if (gameThing_IsActor(self) && fn_80085EBC(gameThing_AsActor(self))) {
                fn_8007233C(Ragdoll_Find(gameThing_AsActor(self)));
                fn_800AECF4(self, fn_8004DCA0(fn_800B1CC8(self), fn_800B1724(self)), 0);
                fn_800758B0(self);
            } else if (!fn_80433EE0(&lbl_8066D568) && fn_800B24AC(self)) {
                Vector pos;
                fn_800661EC(self, &pos);
                if (memcmp(&pos, &self->mtx[3], 12)) {
                    self->mtx[3] = pos;
                    fn_800AECF4(self, fn_8004DCA0(fn_800B1CC8(self), fn_800B1724(self)), 0);
                    fn_800758B0(self);
                }
            }
            break;
        case 3:
            if (!fn_80433EE0(&lbl_8066D568) && self->body) {
                Vector pos;
                Transform m = Transform(fn_80318EA8(self->body));
                fn_80434BA4(&self->mtx[0], fn_80441B98(&m, 0));
                fn_80434BA4(&self->mtx[1], fn_80441B98(&m, 1));
                fn_80434BA4(&self->mtx[2], fn_80441B98(&m, 2));
                fn_800661EC(self, &pos);
                if (memcmp(&pos, fn_800B1724(self), 12)) {
                    Vector_Copy(&self->mtx[3], &pos);
                    fn_800AECF4(self, fn_8004DCA0(fn_800B1CC8(self), fn_800B1724(self)), 0);
                    fn_800758B0(self);
                }
            }
            break;
        case 4: {
            Projectile *shot = gameThing_AsProjectile(self);
            Vector step;
            Vector_Scale(&step, &shot->velocity, Clock_GetGameDelta(lbl_80593BE8));
            float dist = Vector_NormalizeLen(&step);
            if (dist != 0.0f) {
                unsigned int mask = 0x80042000;
                Placement hit;
                int part;
                if (fn_8004B734(fn_800B1724(self), &step, dist, mask, 0, &part, &hit, fn_800B1CC8(self), fn_8009AC94(shot))) {
                    Vector_AddScaledTo(fn_800B1724(self), &step, fn_80434E0C(&hit));
                    fn_8009FBE0(shot, &hit, part);
                } else {
                    Vector_AddScaledTo(fn_800B1724(self), &step, dist);
                }
                fn_800AECF4(self, fn_8004DCA0(fn_800B1CC8(self), fn_800B1724(self)), 0);
                fn_800758B0(self);
            }
            break;
        }
        case 2:
            if (self->body) {
                fn_80434BA4(&self->mtx[0], fn_8043BEB8(fn_80318EA8(fn_800B24AC(self)), 0));
                fn_80434BA4(&self->mtx[1], fn_8043BEB8(fn_80318EA8(fn_800B24AC(self)), 1));
                fn_80434BA4(&self->mtx[2], fn_8043BEB8(fn_80318EA8(fn_800B24AC(self)), 2));
                fn_800661EC(self, &self->mtx[3]);
            }
            if (gameThing_IsProp(self) && fn_800A4250(gameThing_AsProp(self))) {
                fn_8005A778(gameThing_AsModel(self));
                if (fn_800B1CC8(self))
                    fn_800AECF4(self, fn_8004DCA0(fn_800B1CC8(self), fn_800B1724(self)), 0);
                fn_800758B0(self);
            }
            break;
        }
    }
    if (gameThing_IsProp(self)) {
        Prop *prop = gameThing_AsProp(self);
        fn_800A3C14(prop);
        if ((prop->f290 & 0x20000) && prop->frictionTime < Clock_GetGameMs(lbl_80593BE8)) {
            Physics_SetFriction(prop, prop->friction);
            prop->f290 &= ~0x20000;
        }
    }
    if (self->physModel)
        fn_80069124(self);
}

int fn_800755DC(register Ent *self)
{
    return fn_8004D8AC(fn_800B1724(self), 0.7f, 0.5f, 1);
}

void fn_80075648(register Ent *self, Vector *pos)
{
    fn_800B1694(self, pos);
    Sector *sector = fn_80441C90(pos, fn_800B1CC8(self));
    if (sector && sector != fn_800B1CC8(self))
        fn_800AECF4(self, sector, 0);
    if (sector)
        fn_800758B0(self);
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self))) {
        fn_8009AD80(gameThing_AsModel(self))->f3C = 0;
        fn_8009AD80(gameThing_AsModel(self))->f38 = 0;
    }
}

void fn_80075774(register Ent *self, void *m)
{
    Matrix_Copy(self->mtx, m);
    Sector *sector = fn_80441C90(fn_800B1724(self), fn_800B1CC8(self));
    if (sector && sector != fn_800B1CC8(self))
        fn_800AECF4(self, sector, 0);
    if (sector)
        fn_800758B0(self);
    if (gameThing_HasModel(self) && fn_8009AD80(gameThing_AsModel(self))) {
        fn_8009AD80(gameThing_AsModel(self))->f3C = 0;
        fn_8009AD80(gameThing_AsModel(self))->f38 = 0;
    }
}

void fn_800758B0(register Ent *self)
{
    unsigned int i;
    Sector *sector;
    Vector p;
    Skeleton *skel;
    Model *region;
    unsigned int bit;
    if (fn_800B0BEC(self) == 3)
        return;
    sector = fn_800B1CC8(self);
    for (i = 0; i < sector->regionCount; i++) {
        region = sector->regions[i];
        if (!region)
            continue;
        if (region->f240 & 1)
            continue;
        bit = 1 << i;
        if (!(self->inRegions & bit))
            continue;
        skel = fn_8009AD80(region)->skel;
        Vector_TransformPoint(&p, fn_800B1724(self), region->inverse);
        if (!fn_8004D2D8(&p, skel->planes, skel->planeCount))
            fn_800A493C(region, self, bit);
    }
    for (i = 0; i < sector->regionCount; i++) {
        region = sector->regions[i];
        if (!region)
            continue;
        if (region->f240 & 1)
            continue;
        bit = 1 << i;
        if (self->inRegions & bit)
            continue;
        skel = fn_8009AD80(region)->skel;
        Vector_TransformPoint(&p, fn_800B1724(self), region->inverse);
        if (fn_8004D2D8(&p, skel->planes, skel->planeCount))
            fn_800A481C(region, self, bit);
    }
}

void fn_80075B54(register Ent *self)
{
    Model *region;
    unsigned int bit;
    unsigned short i;
    if (!self->sector)
        return;
    for (i = 0; i < self->sector->regionCount; i++) {
        region = self->sector->regions[i];
        bit = 1 << i;
        if (region->f240 & 1)
            continue;
        if (!(self->inRegions & bit))
            continue;
        fn_800A493C(region, self, bit);
    }
}

void fn_80075C4C(register Ent *self)
{
    if (gameThing_IsDisabled(self))
        return;
    if ((fn_80441AD8(lbl_80593BE8) + gameThing_GetHandle(self)) & 7)
        return;
    Query q;
    Slot *slot;
    fn_8004E9C8(&q);
    fn_80434C88(&q);
    fn_80434CDC(&q, 0);
    fn_80434CDC(&q, 7);
    fn_80434D18(&q, self);
    if (fn_800B1318(self) == 2)
        fn_8004E69C(&q, fn_800B1724(self), self->proxRadius, self->height, fn_800B1CC8(self));
    else
        fn_8004E4B4(&q, fn_800B1724(self), self->proxRadius, fn_800B1CC8(self));
    while ((slot = fn_8004E334(&q))) {
        fn_8007E564(self, fn_80434C2C(slot));
        if (!fn_800B0FE8(self))
            return;
    }
}

void fn_80075DCC(register Ent *self)
{
    if (gameThing_IsProjectile(self) && fn_800A0E34(gameThing_AsProjectile(self)))
        fn_8009F010(gameThing_AsProjectile(self), 0);
    gameThing_Remove(self, 0, 0);
}

void fn_80075E60(register Ent *self)
{
    if (gameThing_IsDisabled(self))
        return;
    Effect *e = self->effects;
    while (e) {
        if (!fn_8039D7F0(e)) {
            if (fn_8039D01C(e) && ((e->flags & 0x2000) || e->frame + 3000 >= lbl_8066C7D8 || fn_8039C96C(e) != -1.0f ||
                                   (e->flags & 0x100) || (e->flags & 0x20))) {
                fn_8039D768(e);
                e->Update();
                fn_8039D794(e);
            }
            e->fA1 = 1;
        }
        if (fn_8039D738(e)) {
            Effect *next = e->next;
            fn_803A1288(lbl_8064AA80, e, 0);
            e = next;
        } else {
            e = e->next;
        }
    }
}

inline int sn_return_again(int a) { return a; }

void fn_80076004(Ent *self, void *a, int b)
{
    fn_80076060(self, fn_8043E450(a, b), a, b);
}

void fn_80076060(register Ent *self, void *a, void *b, int c)
{
}
}

// .rodata 0x80487B9C-0x80487BF0: read by no code
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.float 1, 0, 1, 0, 1, 1\n"
        "\t.4byte 0x3F99999A, 0x3F4CCCCD, 0x40000000, 0x3F000000, 0x3F4CCCCD, 0x3F4CCCCD\n"
        "\t.4byte 0x3F800000, 0x3FA00000, 0x3F400000, 0x000007D0, 0x3F000000, 0x3FC00000, 0x00000000\n"
        "\t.asciz \"invalid\"\n\t.size unused_rodata,0x54\n\t.text");
