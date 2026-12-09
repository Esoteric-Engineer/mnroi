/* Vector helpers on x, y and z: add, subtract, add scaled, distance. */

void Vector_Add(register float *out, register float *a, register float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void Vector_Sub(register float *out, register float *a, register float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

void Vector_AddScaled(register float *out, register float *a, register float *b, register float s)
{
    out[0] = s * b[0] + a[0];
    out[1] = s * b[1] + a[1];
    out[2] = s * b[2] + a[2];
}

extern double __ieee754_sqrt(double x);

float Vector_Distance(register float *a, register float *b)
{
    return __ieee754_sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1])
                          + (a[2] - b[2]) * (a[2] - b[2]));
}
