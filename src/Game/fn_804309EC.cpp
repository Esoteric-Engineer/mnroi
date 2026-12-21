// A scale product (docs/core.md row 19). The struct name is a placeholder.

struct Scales
{
    char pad[0x48];
    float f48;
    char pad4C[8];
    float f54;
    float f58;
    float f5C;
};

extern "C" int fn_80431258(Scales *self);

extern "C" float fn_804309EC(register Scales *self)
{
    if (fn_80431258(self))
    {
        return self->f48 * self->f54 * self->f58 * self->f5C;
    }
    else
    {
        return self->f54 * self->f58 * self->f5C;
    }
}
