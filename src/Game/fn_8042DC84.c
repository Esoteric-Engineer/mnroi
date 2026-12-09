// Copies three floats (a vector) from src to dst.

void Vector_Copy(register float *dst, register float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}
