/* A mask test and a one-word setter (docs/core.md row 19). */

int fn_80430CD8(register int *flags, register int bit)
{
    return bit & *flags;
}

void fn_80430D0C(register int *p, register int v)
{
    *p = v;
}
