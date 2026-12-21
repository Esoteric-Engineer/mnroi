// Clips a segment against a plane set; the .rodata float pool is read through extern_pool.

typedef struct Plane
{
    float x, y, z, d;
} Plane;

typedef struct PlaneSet
{
    char pad0[0x17];
    unsigned char count; // +0x17
    char pad1[8];
    Plane *planes;       // +0x20
} PlaneSet;

extern float Vector_Dot(void *a, void *b);
extern void Vector_AddScaledTo(void *a, void *b, float t);

int fn_80436BAC(register PlaneSet *self, register void *a, register void *b, register float *t)
{
    float da;
    float db;
    unsigned int i = 0;
    float s;
    while (i < self->count)
    {
        da = Vector_Dot(&self->planes[i], a) - self->planes[i].d;
        db = Vector_Dot(&self->planes[i], b);
        if (da < 0.0f)
        {
            if (db <= 0.0f || *t * db < -da)
                return 0;
            s = -da / db;
            Vector_AddScaledTo(a, b, s);
            *t = *t - s;
        }
        else if (db < 0.0f)
        {
            if (-db * *t > da)
                *t = da / -db;
        }
        i++;
    }
    return 1;
}

int fn_80436D5C(register char *self)
{
    return *(int *)(self + 0x150);
}
