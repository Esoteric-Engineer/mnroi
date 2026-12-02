// A bit-0 flag test on the second word (docs/core.md row 19). The struct name is a placeholder.

struct Flagged
{
    void *f0;
    unsigned int bits;
};

extern "C" int fn_80430B30(register Flagged *self)
{
    return self->bits & 1;
}
