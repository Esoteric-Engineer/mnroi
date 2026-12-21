/* A point to homogeneous copy, an empty constructor, a 4x4 point transform and a view's 2D scale (docs/core.md row 19).
   The pool 0x80484E7C is read through extern_pool. */

float *Vector_ToPoint4(register float *out, register float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = 1.0f;
    return out;
}

void *fn_80430728(register void *self)
{
    return self;
}

void Vector_TransformPoint4(register float *out, register float *v, register float *m)
{
    out[0] = m[0] * v[0] + m[4] * v[1] + m[8] * v[2] + m[12];
    out[1] = m[1] * v[0] + m[5] * v[1] + m[9] * v[2] + m[13];
    out[2] = m[2] * v[0] + m[6] * v[1] + m[10] * v[2] + m[14];
    out[3] = m[3] * v[0] + m[7] * v[1] + m[11] * v[2] + m[15];
}

typedef struct View
{
    char pad0[0x2B8];
    float offset[2]; // +0x2B8
    float scale[2];
} View;

void fn_80430858(register View *view, register float *p)
{
    p[0] = p[0] * view->scale[0] + view->offset[0];
    p[1] = p[1] * view->scale[1] + view->offset[1];
}
