// A one-word getter (docs/core.md row 19). The struct name is a placeholder.

struct Holder
{
    char pad[0x14];
    void *f14;
};

extern "C" void *fn_80430910(register Holder *self)
{
    return self->f14;
}
