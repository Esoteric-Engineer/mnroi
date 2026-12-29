// Turning and moving helpers: an entity's matrix turned to face a point or a direction (docs/physics.md row 3).

inline int sn_return_decl(int a) { return a; }

__asm__(".section .rodata\n\t.balign 4\n\t.float 0.0\n\t.text");

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

struct Matrix {
    float m[4][4];
};

struct Ent {
    char type;
    unsigned char kind;
    char pad2[0x78 - 2];
    Matrix m; // +0x78
};

class Flag
{
public:
    char v;
    Flag(int v);
};

extern char lbl_80593BE8[]; // the game clock
extern Vector lbl_80593DE0; // (0, 0, 1)

extern "C" {
void *fn_8009AF80(Ent &e);
void fn_8019C3AC(void *anim, Vector *out, int noTargets);
Matrix *fn_800B1668(Ent &e);
void fn_80434368(Vector *out, Vector *v, Matrix *m);
float fn_8043B3B0(void *clock);
void fn_80435530(Vector *v, float s);
void Physics_SetVelocity(Ent &e, Vector *v);
float *fn_8042FB28(Vector *v);
float &fn_8042DC3C(Matrix *m, int row, int col);
float fn_8043B348(Vector *v);
Vector *fn_800B1750(Ent &e);
Vector *fn_800B177C(Ent &e);
Vector *fn_800B17A8(Ent &e);
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Set(Vector *v, float x, float y, float z);
void Vector_Cross(Vector *out, Vector *a, Vector *b);
void Vector_Negate(Vector *out, Vector *v);
void Vector_Normalize(Vector *v);
void Vec2_Copy(Vector *dst, Vector *src);
float *fn_804304CC(Vector *v);
void fn_80433FC0(float *dst, float *src);
void *fn_800B24AC(Ent &e);
float *fn_80318EB4(void *body);
float *fn_8043B4A4();
Flag fn_8043B3DC(float *a, float *b, float eps);
int fn_80436294(const Flag &f);
void fn_80076174(Ent &e);

void fn_8005A778(register Ent &e)
{
    Vector v;
    Vector vel;
    fn_8019C3AC(fn_8009AF80(e), &v, 0);
    fn_80434368(&vel, &v, fn_800B1668(e));
    fn_80435530(&vel, fn_8043B3B0(lbl_80593BE8));
    Physics_SetVelocity(e, &vel);
}

void gameThing_FacePoint(register Ent &e, Vector *p)
{
    Vector v;
    v.x = fn_8042FB28(p)[0] - fn_8042DC3C(&e.m, 3, 0);
    v.y = fn_8042FB28(p)[1] - fn_8042DC3C(&e.m, 3, 1);
    v.z = 0.0f;
    float len = fn_8043B348(&v);
    if (len < 0.01f)
        return;
    len = 1.0f / len;
    v.x = v.x * len;
    v.y = v.y * len;
    Vector_Copy(fn_800B1750(e), &v);
    Vector_Set(fn_800B177C(e), 0.0f, 0.0f, 1.0f);
    Vector_Cross(fn_800B17A8(e), fn_800B1750(e), fn_800B177C(e));
}

__asm__(".section .rodata\n\t.float 0.0\n\t.text");

void gameThing_FaceDir(register Ent &e, Vector *dir)
{
    Vec2_Copy(fn_800B1750(e), dir);
    fn_8042DC3C(&e.m, 1, 2) = 0.0f;
    Vector_Normalize(fn_800B1750(e));
    fn_80433FC0(fn_8042FB28(fn_800B177C(e)), fn_804304CC(&lbl_80593DE0));
    Vector_Cross(fn_800B17A8(e), fn_800B1750(e), &lbl_80593DE0);
}

void fn_8005AAA0(register Ent &e, Vector *dir)
{
    Vector_Copy(fn_800B1750(e), dir);
    Vector_Normalize(fn_800B1750(e));
    Vector_Copy(fn_800B177C(e), &lbl_80593DE0);
    Vector_Cross(fn_800B17A8(e), fn_800B1750(e), &lbl_80593DE0);
    Vector_Normalize(fn_800B17A8(e));
    Vector_Cross(fn_800B177C(e), fn_800B17A8(e), fn_800B1750(e));
}

void gameThing_FaceAway(register Ent &e, Vector *dir)
{
    Vector v;
    Vector_Negate(&v, dir);
    gameThing_FaceDir(e, &v);
}

int fn_8005ABF0(register Ent &e)
{
    switch (e.kind) {
    case 1:
    case 3:
        return fn_800B24AC(e) && !fn_80436294(fn_8043B3DC(fn_80318EB4(fn_800B24AC(e)), fn_8043B4A4(), 0.001f));
    default:
        return 0;
    }
}

void fn_8005ACC0(register Ent &e)
{
    switch (e.kind) {
    case 2:
        fn_80076174(e);
        break;
    }
}
}

// .rodata 0x80487214-0x80487230: no code reads it
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x00000000\n"
        "\t.size unused_rodata,0x1C\n\t.text");
