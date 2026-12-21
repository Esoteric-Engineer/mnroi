// The sensor class, kind 0xC (docs/entity.md row 4 and section 4.6).

typedef unsigned char u8;

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

struct Placement {
    float m[16];
    Placement();
};

struct Property {
    unsigned int id;
    int i;
};

struct ThingFrame { // 0x30 bytes, "Game:Scene:tThingFrame"
    float f0[4];
    Vector pos; // +0x10
    char pad20[0x10];
};

struct Entity;

struct Sensor {
    u8 kind;
    char pad1[0x43];
    float radius; // +0x44
    char pad48[0xFC];
    unsigned int frameCount; // +0x144
    ThingFrame *frames;
    char pad14C[0x4C];
    void *vptr; // +0x198
    char pad19C[0xF4];
    unsigned int sensorFlags; // +0x290
    int seen;
    char pad298[8];
    Vector end; // +0x2A0
};

inline int sn_return_decl(int a) { return a; }

extern "C" {
extern char lbl_804F5170[]; // the vtable
void *ActorK_ctor(void *self) __asm__("__6ActorK");
void *Vector_ctor(Vector *v) __asm__("__6Vector");
void fn_8009A38C(Sensor *self);
Vector *fn_800B1724(Sensor *self);
Vector *fn_800B17A8(Sensor *self);
void *fn_800B24AC(Sensor *self);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
float Vector_NormalizeLen(Vector *v);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float t);
void Vector_Copy(Vector *dst, Vector *src);
int fn_8004A758(Vector *from, Vector *dir, float len, int mask, Placement *hit, void *body, int e, int f, int g);
float fn_80434E0C(Placement *hit);
Entity &fn_80048A74(Placement *hit);
int gameThing_GetHandle(Entity *e);
Entity *gameThing_FromHandle(int handle);
void *fn_800531AC();
int fn_80430024(void *mgr);
void fn_8007E430(Sensor *self, Entity *other);
void fn_8007E2FC(Sensor *self, Entity *other);
Entity *fn_8043E450(void *pair, int second);

void fn_800AA45C(Sensor *self, Entity *entity);
int fn_800AA5BC(Sensor *self);
Entity *fn_800AA608(Sensor *self);

Sensor *fn_800A9EE8(register Sensor *self)
{
    ActorK_ctor(self);
    self->vptr = lbl_804F5170;
    Vector_ctor(&self->end);
    self->sensorFlags = 0;
    self->seen = 0;
    self->kind = 0xC;
    return self;
}

void fn_800A9F58(register Sensor *self)
{
    fn_8009A38C(self);
}

int fn_800A9F90(register Sensor *self, Property *prop, int arg)
{
    switch (prop->id) {
    case 0x6B:
        self->sensorFlags = prop->i;
        return 1;
    default:
        break;
    }
    return 0;
}

void fn_800A9FF4(register Sensor *self)
{
    if (fn_800AA5BC(self)) {
        Vector dir;
        Vector_Sub(&dir, &self->frames[1].pos, fn_800B1724(self));
        float len = Vector_NormalizeLen(&dir);
        int mask = 0x2000;
        if (self->sensorFlags & 2) {
            mask |= 0x10;
        } else if (self->sensorFlags & 4) {
            mask |= 1;
        }
        Placement hit;
        int found = 0;
        if (self->sensorFlags & 8) {
            float best = len;
            if (fn_8004A758(fn_800B1724(self), &dir, best, mask, &hit, fn_800B24AC(self), 0, 0, 0)) {
                found = 1;
                best = fn_80434E0C(&hit);
            }
            Placement side;
            Vector from;
            Vector_AddScaled(&from, fn_800B1724(self), fn_800B17A8(self), self->radius * 0.5f);
            if (fn_8004A758(&from, &dir, best, mask, &side, fn_800B24AC(self), 0, 0, 0)) {
                hit = side;
                found = 1;
                best = fn_80434E0C(&hit);
            }
            Vector_AddScaled(&from, fn_800B1724(self), fn_800B17A8(self), -self->radius * 0.5f);
            if (fn_8004A758(&from, &dir, best, mask, &side, fn_800B24AC(self), 0, 0, 0)) {
                hit = side;
                found = 1;
            }
        } else {
            found = fn_8004A758(fn_800B1724(self), &dir, len, mask, &hit, fn_800B24AC(self), 0, 0, 0);
        }
        if (found) {
            fn_800AA45C(self, &fn_80048A74(&hit));
            Vector_AddScaled(&self->end, fn_800B1724(self), &dir, fn_80434E0C(&hit));
        } else {
            fn_800AA45C(self, 0);
            Vector_Copy(&self->end, &self->frames[1].pos);
        }
    }
}

void fn_800AA45C(register Sensor *self, Entity *entity)
{
    int handle = entity ? gameThing_GetHandle(entity) : 0;

    if (handle == self->seen) {
        return;
    }
    Entity *old = fn_800AA608(self);
    if (old && !fn_80430024(fn_800531AC())) {
        fn_8007E430(self, old);
    }
    self->seen = handle;
    if (entity && !fn_80430024(fn_800531AC())) {
        fn_8007E2FC(self, entity);
    }
}

void fn_800AA550(register Sensor *self, void *pair, int second)
{
    Entity *e = fn_8043E450(pair, second);

    if (e) {
        fn_800AA45C(self, e);
    }
}

inline int sn_return_tail(int a) { return a; }

int fn_800AA5BC(register Sensor *self)
{
    return self->frameCount > 1 && (self->sensorFlags & 1);
}

Entity *fn_800AA608(register Sensor *self)
{
    return gameThing_FromHandle(self->seen);
}

Vector *fn_800AA64C(register Sensor *self)
{
    return &self->end;
}
}

__asm__(".section .rodata\n\t.float 1.0\n\t.float 0.0\n\t.float 1.0\n\t.text"); // header inlines' pools, which no code loads
