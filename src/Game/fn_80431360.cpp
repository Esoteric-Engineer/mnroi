// A flag setter (docs/core.md row 19). The struct name is a placeholder.

struct Flags
{
    char pad[8];
    unsigned int bits;
};

extern "C" void fn_80431360(register Flags *self, register int on)
{
    if (on)
        self->bits &= ~0x10;
    else
        self->bits |= 0x10;
}
