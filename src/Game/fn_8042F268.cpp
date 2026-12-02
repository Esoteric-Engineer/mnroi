// Two flag tests, a 16-bit flag test and a one-word getter (docs/core.md row 19). Struct names are placeholders.

inline int sn_return_decl(int a) { return a; }

struct Flags
{
    unsigned int bits;
};

struct Half
{
    char pad[0x10];
    unsigned short bits;
};

struct Word
{
    void *f0;
    void *f4;
};

extern "C" int fn_8042F268(register Flags *self)
{
    return self->bits & 0x400;
}

extern "C" int fn_8042F298(register Flags *self)
{
    return self->bits & 0x800;
}

extern "C" unsigned short fn_8042F2C8(register Half *self)
{
    return self->bits & 0x200;
}

extern "C" void *fn_8042F2FC(register Word *self)
{
    return self->f4;
}
