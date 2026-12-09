/* Vector lerp (docs/core.md row 19). */

void Vector_Lerp(register float *out, register float *a, register float *b, register float t)
{
    out[0] = a[0] + (b[0] - a[0]) * t;
    out[1] = a[1] + (b[1] - a[1]) * t;
    out[2] = a[2] + (b[2] - a[2]) * t;
}
