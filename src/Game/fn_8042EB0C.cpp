// Three flag tests, Vector set, dot and normalize, a look-at matrix builder, a four-Vector constructor and one-word and record-array getters (docs/core.md row 19).
// The pool 0x80484554 is read through extern_pool. Struct names are placeholders.

struct Flags
{
    unsigned int bits;
};

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct Matrix
{
    float m[4][4];
    Matrix() __asm__("fn_8042D7B0");
    float &at(int row, int col) __asm__("fn_8042DC3C");
};

extern "C" int fn_8042EB0C(register Flags *self)
{
    return self->bits & 0x40;
}

extern "C" int fn_8042EB44(register Flags *self)
{
    return self->bits & 0x40000;
}

extern "C" int fn_8042EB7C(register Flags *self)
{
    return self->bits & 0x20000;
}

extern "C" void fn_8042EBB4(register Vector *self, register float x, register float y, register float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}

extern "C" float fn_8042EBF4(register Vector *a, register Vector *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

extern "C" double __ieee754_sqrt(double x);

extern "C" float fn_8042EC54(register Vector *self)
{
    float len = __ieee754_sqrt(self->x * self->x + self->y * self->y + self->z * self->z);
    if (len != 0.0f)
    {
        float inv = 1.0f / len;
        self->x *= inv;
        self->y *= inv;
        self->z *= inv;
    }
    return len;
}

extern "C" void fn_8042DCC0(Matrix *m);
extern "C" void fn_80429038(void *out, void *a, void *b);
extern "C" void Vector_Copy(void *dst, void *src);
extern "C" void fn_8042F838(void *out, void *axis, float angle);
extern "C" void fn_8042F8D8(void *out, void *axis, float angle);
extern "C" void fn_8042F984(void *out, void *a, void *b);
extern "C" void fn_8042F76C(void *v);
extern Vector lbl_80593DC0;
extern Vector lbl_80593DE0;

extern "C" void fn_8042ED2C(register Matrix *m, register Vector *eye, register Vector *target, register float roll)
{
    Vector dir;
    Vector unused;
    Matrix scratch;
    fn_8042DCC0(m);
    fn_80429038(&dir, target, eye);
    if (fn_8042EC54(&dir) == 0.0f)
        return;
    Vector_Copy(m->m[1], &dir);
    if ((fn_8042EBF4((Vector *)m->m[1], &lbl_80593DE0) < 0.0f ? -fn_8042EBF4((Vector *)m->m[1], &lbl_80593DE0)
                                                               : fn_8042EBF4((Vector *)m->m[1], &lbl_80593DE0))
        > 0.999)
    {
        fn_8042F838(&dir, &lbl_80593DC0, roll);
        fn_8042F984(m->m[2], &dir, m->m[1]);
        fn_8042F76C(m->m[2]);
        fn_8042F984(m->m[0], m->m[1], m->m[2]);
    }
    else
    {
        fn_8042F8D8(&dir, &lbl_80593DE0, roll);
        fn_8042F984(m->m[0], m->m[1], &dir);
        fn_8042F76C(m->m[0]);
        fn_8042F984(m->m[2], m->m[0], m->m[1]);
    }
    Vector_Copy(m->m[3], eye);
    m->at(0, 3) = 0.0f;
    m->at(1, 3) = 0.0f;
    m->at(2, 3) = 0.0f;
    m->at(3, 3) = 1.0f;
}

class VecFrame
{
public:
    char pad[0x20];
    Vector a;
    Vector b;
    Vector c;
    Vector d;
    VecFrame();
};

__asm__(".text\n\t.globl fn_8042EF90\n\t.type fn_8042EF90,@function\nfn_8042EF90:");
VecFrame::VecFrame()
{
}
__asm__(".size fn_8042EF90, 0x68");

struct Words
{
    void *f0;
    unsigned int f4;
    void *f8;
    char pad[0x38];
    void *f44;
    char pad48[4];
    void *f4C;
};

extern "C" void *fn_8042EFF8(register Words *self)
{
    return self->f44;
}

extern "C" void *fn_8042F024(register Words *self)
{
    return self->f4C;
}

extern "C" void *fn_8042F050(register Words *self)
{
    return self->f8;
}

extern "C" int fn_8042F07C(register Words *self)
{
    return self->f4 & 0x40;
}

extern "C" void *fn_8042F0AC(register Words *self)
{
    return self->f0;
}

struct Rec
{
    void *f0;
    char pad[0x1C];
    float f20[4];
    int f30;
};

struct RecArray
{
    int n;
    Rec items[1];
};

extern "C" void *fn_8042F0D8(register RecArray *self, register int i)
{
    return self->items[i].f0;
}

extern "C" float *fn_8042F110(register RecArray *self, register int i)
{
    return self->items[i].f20;
}
