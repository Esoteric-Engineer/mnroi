// Template to entity: spawn, the property dispatcher and the CASTID handler (docs/entity.md row 5).

struct Property {
    unsigned int id;
    union {
        int i;
        float f;
        char s[0x20];
    } v;
};

struct Template {
    char name[0x20];
    char pad20[8];
    int count; // +0x28
    Property *props;
};

struct Row {
    float x, y, z, w;
};

struct Entity {
    char pad0[0x2C];
    unsigned int thingFlags; // +0x2C
    char pad30[0x48];
    Row mtx[4]; // +0x78
    int fB8;
    char name[0x20]; // +0xBC
    char castId[0x20];
};

struct PropInfo {
    char name[0x20];
    int kind; // +0x20
    int extra;
};

struct World;

extern PropInfo lbl_8048E748[]; // .rodata, 120 entries, indexed by property id

extern "C" {
char *strncpy(char *d, const char *s, unsigned int n);
char *strlwr(char *s);
void Matrix_Copy(Row *dst, Row *src);
int fn_800FD7E4(Property *props, Property **list, int count, int a);
Property *fn_800FD698(int id, Property **list, int count);
Entity *gameThing_NewByKind(int kind);
int fn_800AE534(Entity *self, Property *prop, World *world);
int fn_8007CA10(Entity *self, Property *prop, World *world);
int gameThing_IsActor(Entity *self);
int fn_80084498(Entity *self, Property *prop, World *world);
int Physics_ApplyProp(Entity *self, Property *prop, World *world);
int gameThing_IsProjectile(Entity *self);
int fn_8009E6AC(Entity *self, Property *prop, World *world);
int gameThing_IsProp(Entity *self);
Entity *gameThing_AsProp(Entity *self);
int fn_800A39F4(Entity *self, Property *prop, World *world);
int gameThing_IsSensor(Entity *self);
Entity *fn_800B1518(Entity *self);
int fn_800A9F90(Entity *self, Property *prop, World *world);
int gameThing_HasModel(Entity *self);
Entity *gameThing_AsModel(Entity *self);
int fn_80097750(Entity *self, Property *prop, World *world);
int fn_800AEB90(Entity *self, Property *prop, World *world);

Entity *gameThing_CreateFromProps(Property *props, int count, World *world, Row *mtx);
int gameThing_ApplyProp(Entity *self, Property *prop, World *world);
void fn_800AC6A8(Entity *self, Property **list, unsigned int count, World *world);
int fn_800AC750(Entity *self, Property *prop, World *world);

Entity *gameThing_CreateFromTemplate(Template *t, World *world, Row *mtx)
{
    Entity *e = gameThing_CreateFromProps(t->props, t->count, world, mtx);

    if (e) {
        strncpy(e->name, t->name, 0x20);
        e->name[0x1F] = 0;
    }
    return e;
}

Entity *gameThing_CreateFromProps(Property *props, int count, World *world, Row *mtx)
{
    Property *list[0x80];
    char name[0x20];

    if (!count) {
        return 0;
    }
    if (props->id == 0) {
        strncpy(name, props->v.s, 0x20);
        name[0x1F] = 0;
    }
    count = fn_800FD7E4(props, list, count, 0);
    if (!count) {
        return 0;
    }
    Property *kindProp = fn_800FD698(5, list, count);
    if (!kindProp) {
        return 0;
    }
    int kind = kindProp->v.i;
    Entity *e = gameThing_NewByKind(kind);
    if (!e) {
        return 0;
    }
    strncpy(e->name, name, 0x20);
    e->name[0x1F] = 0;
    if (mtx) {
        Matrix_Copy(e->mtx, mtx);
    }
    Property *first = fn_800FD698(0x30, list, count);
    if (first) {
        gameThing_ApplyProp(e, first, world);
    }
    fn_800AC6A8(e, list, count, world);
    e->thingFlags &= ~0x20;
    return e;
}

int gameThing_ApplyProp(Entity *self, Property *prop, World *world)
{
    switch (lbl_8048E748[prop->id].kind) {
    case 0:
        return fn_800AE534(self, prop, world);
    case 1:
        return 0;
    case 2:
        return fn_8007CA10(self, prop, world);
    case 3:
        return 0;
    case 4:
    case 10:
        if (gameThing_IsActor(self))
            return fn_80084498(self, prop, world);
        else
            return 0;
    case 8:
        return Physics_ApplyProp(self, prop, world);
    case 9:
        if (gameThing_IsProjectile(self))
            return fn_8009E6AC(self, prop, world);
        else
            return 0;
    case 7:
        return fn_800AC750(self, prop, world);
    case 11:
        if (gameThing_IsProp(self))
            return fn_800A39F4(gameThing_AsProp(self), prop, world);
        else
            return 0;
    case 12:
        return 0;
    case 13:
        if (gameThing_IsProp(self))
            return fn_800A39F4(self, prop, world);
        else
            return 0;
    case 14:
        if (gameThing_IsSensor(self))
            return fn_800A9F90(fn_800B1518(self), prop, world);
        else
            return 0;
    case 15:
        if (gameThing_HasModel(self))
            return fn_80097750(gameThing_AsModel(self), prop, world);
        else
            return 0;
    case 5:
    case 6:
    case 99:
        return fn_800AEB90(self, prop, world);
    default:
        return 0;
    }
}

void fn_800AC6A8(Entity *self, Property **list, unsigned int count, World *world)
{
    for (unsigned int i = 0; i < count; i++) {
        Property *prop = list[i];
        if (!gameThing_ApplyProp(self, prop, world)) {
        }
    }
}

int fn_800AC750(Entity *self, Property *prop, World *world)
{
    Entity *e = self; // dead local
    switch (prop->id) {
    case 0x14:
        strncpy(self->castId, prop->v.s, 0x20);
        self->castId[0x1F] = 0;
        strlwr(self->castId);
        return 1;
    default:
        return 0;
    }
}
}
