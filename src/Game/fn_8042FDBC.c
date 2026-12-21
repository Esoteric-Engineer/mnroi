/* Vector scale helpers and angle and field getters (docs/core.md row 19). */

extern float fn_801BE5A8(float y, float x, int signedResult);
extern float fn_801BE3C4(float x);

void Vector_Scale(register float *out, register float *v, register float s)
{
    out[0] = s * v[0];
    out[1] = s * v[1];
    out[2] = s * v[2];
}

void Vector_AddScaledTo(register float *out, register float *v, register float s)
{
    out[0] += s * v[0];
    out[1] += s * v[1];
    out[2] += s * v[2];
}

float Vector_Heading(register float *v)
{
    return fn_801BE5A8(v[1], v[0], 0);
}

float fn_8042FEB8(register float *v)
{
    return fn_801BE3C4(v[2]);
}

unsigned char fn_8042FEFC(register unsigned char *obj)
{
    return obj[0x54];
}

void *fn_8042FF2C(register void **slot)
{
    return slot[0x28 / 4];
}
