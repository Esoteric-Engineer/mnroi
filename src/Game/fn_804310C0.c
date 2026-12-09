/* Distance between two points (docs/core.md row 19). */

extern float Math_InvSqrtFast(float x);

float Vector_DistanceFast(register float *a, register float *b)
{
    float sum;
    float r;
    float d;
    sum = b[0] - a[0];
    sum = sum * sum;
    d = b[1] - a[1];
    sum = sum + d * d;
    d = b[2] - a[2];
    sum = sum + d * d;
    r = Math_InvSqrtFast(sum);
    return sum * r;
}
