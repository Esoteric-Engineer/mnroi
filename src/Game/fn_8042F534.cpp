// A compare-and-set (docs/core.md row 19). The struct name is a placeholder.

struct Holder
{
    char pad[0x34];
    int value;
};

extern "C" void fn_8042F534(register Holder *self, register int v)
{
    if (self->value == v)
        return;
    self->value = v;
}
