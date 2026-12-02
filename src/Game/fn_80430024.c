/* Two one-word getters (docs/core.md row 19). */

void *fn_80430024(register void **self)
{
    return self[0x9C / 4];
}

void *fn_80430050(register void **self)
{
    return self[0x10 / 4];
}
