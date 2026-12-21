// A one-word setter (docs/core.md row 19). The struct name is a placeholder.

struct Holder
{
    char pad[0x14];
    int f14;
};

extern "C" void fn_80431480(register Holder *self, register int v)
{
    self->f14 = v;
}
