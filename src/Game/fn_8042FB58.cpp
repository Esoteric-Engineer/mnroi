// A table lookup with a default, a float getter and in-place byte swaps (docs/core.md row 19).
// The pool 0x80484B08 is read through extern_pool. Struct names are placeholders.

inline int sn_return_decl(int a) { return a; }

struct Entry
{
    void *key;
    char pad[4];
    float value;
    char pad2[8];
};

struct Scaled
{
    char pad[0x48];
    float f48;
};

extern Entry lbl_8059491C[];

extern "C" float fn_8042FB58(register int i)
{
    return lbl_8059491C[i].key ? lbl_8059491C[i].value : 0.0f;
}

extern "C" float fn_8042FBB8(register Scaled *self)
{
    return self->f48;
}

#define SWAP32(x) ((x) >> 24 | ((x) >> 8 & 0xFF00) | ((x) & 0xFF00) << 8 | (x) << 24)

extern "C" void fn_8042FBE4(register unsigned int *p)
{
    p[0] = SWAP32(p[0]);
    p[1] = SWAP32(p[1]);
}

extern "C" void ByteSwap32x4(register unsigned int *p)
{
    p[0] = SWAP32(p[0]);
    p[1] = SWAP32(p[1]);
    p[2] = SWAP32(p[2]);
    p[3] = SWAP32(p[3]);
}
