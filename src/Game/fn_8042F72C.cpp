// A plane constructor, Vector normalize, rotations about z and y, cross product and render-state stubs
// (docs/core.md row 19). The pool 0x804845A0 is read through extern_pool. Struct names are placeholders.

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

class Plane
{
public:
    Vector n;
    Plane();
};

struct Matrix
{
    float m[4][4];
    Matrix() __asm__("fn_8042D7B0");
};

struct Flags
{
    unsigned int bits;
};

extern "C" void Math_SinCosDeg(float deg, float *s, float *c);
extern "C" double __ieee754_sqrt(double x);

__asm__(".text\n\t.globl fn_8042F72C\n\t.type fn_8042F72C,@function\nfn_8042F72C:");
Plane::Plane()
{
}
__asm__(".size fn_8042F72C, 0x40");

extern "C" void Vector_Normalize(register Vector *self)
{
    float len = __ieee754_sqrt(self->x * self->x + self->y * self->y + self->z * self->z);
    if (len != 0.0f)
    {
        len = 1.0f / len;
        self->x *= len;
        self->y *= len;
        self->z *= len;
    }
}

extern "C" void Vector_RotateZ(register Vector *out, register Vector *v, register float deg)
{
    float c;
    float s;
    Math_SinCosDeg(deg, &s, &c);
    out->x = c * v->x + -s * v->y;
    out->y = s * v->x + c * v->y;
    out->z = v->z;
}

extern "C" void fn_8042F8D8(register Vector *out, register Vector *v, register float deg)
{
    Matrix unused;
    float s;
    float c;
    Math_SinCosDeg(deg, &s, &c);
    out->x = c * v->x + s * v->z;
    out->y = v->y;
    out->z = -s * v->x + c * v->z;
}

extern "C" void Vector_Cross(register Vector *out, register Vector *a, register Vector *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

extern "C" void fn_8042FA0C(register void *p, register int a, register int b)
{
}

extern "C" void *fn_8042FA34()
{
    return 0;
}

extern "C" int fn_8042FA58(register Flags *self)
{
    return self->bits & 1;
}

extern "C" void fn_8042FA88(register Flags *self)
{
    self->bits = 0;
    fn_8042FA0C(fn_8042FA34(), 5, 1);
}
