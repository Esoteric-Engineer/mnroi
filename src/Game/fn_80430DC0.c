/* A 16-bit flag test (docs/core.md row 19). */

unsigned short fn_80430DC0(register unsigned short *self)
{
    return self[0x10 / 2] & 0x8;
}
