/* A flag test on the second word (docs/core.md row 19). */

int fn_80430D90(register unsigned int *self)
{
    return self[1] & 0x08000000;
}
