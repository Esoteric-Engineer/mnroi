// A flag test (docs/core.md row 19). The struct name is a placeholder.

struct Flagged
{
    void *f0;
    unsigned int bits;
};

extern "C" int fn_80431258(register Flagged *self)
{
    return ((self->bits >> 16) ^ 1) & 1;
}
