/* A flag test on the second word and a one-word getter (docs/core.md row 19). */

int fn_80430BFC(register unsigned int *self)
{
    return self[1] & 0x10;
}

void *fn_80430C2C(register void **self)
{
    return self[0x50 / 4];
}
