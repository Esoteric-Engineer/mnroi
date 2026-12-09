// Matrix identity, Euler angles (degrees) to a rotation matrix, and matrix product (docs/core.md row 19).

struct Matrix {
    float m[4][4];
    Matrix() __asm__("fn_8042D7B0");
};

inline int sn_return_decl(int a) { return a; }

struct Vector
{
    float x, y, z;
};

extern "C" {
void *memset(void *dst, int value, unsigned int n);
void Math_SinCosDeg(float deg, float *s, float *c);
void Matrix_Copy(Matrix *dst, const Matrix *src);

void Matrix_Identity(register Matrix *self)
{
    memset(self, 0, 0x40);
    self->m[0][0] = 1.0f;
    self->m[1][1] = 1.0f;
    self->m[2][2] = 1.0f;
    self->m[3][3] = 1.0f;
}

void fn_8042DD30(register Matrix *m, register const Vector *e)
{
    float cx, sx, cz, sz, cy, sy;
    Math_SinCosDeg(e->x, &sx, &cx);
    Math_SinCosDeg(e->z, &sz, &cz);
    Math_SinCosDeg(e->y, &sy, &cy);
    float sxsz = sx * sz;
    float sxcz = sx * cz;
    float cxsz = cx * sz;
    float cxcz = cx * cz;
    m->m[0][0] = cy * cz;
    m->m[0][1] = cy * sz;
    m->m[0][2] = -sy;
    m->m[0][3] = 0.0f;
    m->m[1][0] = sy * sxcz - cxsz;
    m->m[1][1] = sy * sxsz + cxcz;
    m->m[1][2] = cy * sx;
    m->m[1][3] = 0.0f;
    m->m[2][0] = sy * cxcz + sxsz;
    m->m[2][1] = sy * cxsz - sxcz;
    m->m[2][2] = cx * cy;
    m->m[2][3] = 0.0f;
    m->m[3][0] = 0.0f;
    m->m[3][1] = 0.0f;
    m->m[3][2] = 0.0f;
    m->m[3][3] = 1.0f;
}

void fn_8042DEE8(register Matrix *self, register const Matrix *b)
{
    Matrix tmp;
    Matrix *t = &tmp;
    Matrix_Copy(t, self);
    self->m[0][0] = b->m[0][0] * t->m[0][0] + b->m[1][0] * t->m[0][1] + b->m[2][0] * t->m[0][2] + b->m[3][0] * t->m[0][3];
    self->m[0][1] = b->m[0][1] * t->m[0][0] + b->m[1][1] * t->m[0][1] + b->m[2][1] * t->m[0][2] + b->m[3][1] * t->m[0][3];
    self->m[0][2] = b->m[0][2] * t->m[0][0] + b->m[1][2] * t->m[0][1] + b->m[2][2] * t->m[0][2] + b->m[3][2] * t->m[0][3];
    self->m[0][3] = b->m[0][3] * t->m[0][0] + b->m[1][3] * t->m[0][1] + b->m[2][3] * t->m[0][2] + b->m[3][3] * t->m[0][3];
    self->m[1][0] = b->m[0][0] * t->m[1][0] + b->m[1][0] * t->m[1][1] + b->m[2][0] * t->m[1][2] + b->m[3][0] * t->m[1][3];
    self->m[1][1] = b->m[0][1] * t->m[1][0] + b->m[1][1] * t->m[1][1] + b->m[2][1] * t->m[1][2] + b->m[3][1] * t->m[1][3];
    self->m[1][2] = b->m[0][2] * t->m[1][0] + b->m[1][2] * t->m[1][1] + b->m[2][2] * t->m[1][2] + b->m[3][2] * t->m[1][3];
    self->m[1][3] = b->m[0][3] * t->m[1][0] + b->m[1][3] * t->m[1][1] + b->m[2][3] * t->m[1][2] + b->m[3][3] * t->m[1][3];
    self->m[2][0] = b->m[0][0] * t->m[2][0] + b->m[1][0] * t->m[2][1] + b->m[2][0] * t->m[2][2] + b->m[3][0] * t->m[2][3];
    self->m[2][1] = b->m[0][1] * t->m[2][0] + b->m[1][1] * t->m[2][1] + b->m[2][1] * t->m[2][2] + b->m[3][1] * t->m[2][3];
    self->m[2][2] = b->m[0][2] * t->m[2][0] + b->m[1][2] * t->m[2][1] + b->m[2][2] * t->m[2][2] + b->m[3][2] * t->m[2][3];
    self->m[2][3] = b->m[0][3] * t->m[2][0] + b->m[1][3] * t->m[2][1] + b->m[2][3] * t->m[2][2] + b->m[3][3] * t->m[2][3];
    self->m[3][0] = b->m[0][0] * t->m[3][0] + b->m[1][0] * t->m[3][1] + b->m[2][0] * t->m[3][2] + b->m[3][0] * t->m[3][3];
    self->m[3][1] = b->m[0][1] * t->m[3][0] + b->m[1][1] * t->m[3][1] + b->m[2][1] * t->m[3][2] + b->m[3][1] * t->m[3][3];
    self->m[3][2] = b->m[0][2] * t->m[3][0] + b->m[1][2] * t->m[3][1] + b->m[2][2] * t->m[3][2] + b->m[3][2] * t->m[3][3];
    self->m[3][3] = b->m[0][3] * t->m[3][0] + b->m[1][3] * t->m[3][1] + b->m[2][3] * t->m[3][2] + b->m[3][3] * t->m[3][3];
}
}
