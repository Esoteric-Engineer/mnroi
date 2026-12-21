// A forwarder, a setter, mask set and clear, and a texture binder (docs/core.md row 19). Struct names are placeholders.

inline int sn_return_decl(int a) { return a; }

struct Owner
{
    char pad[0xD];
    unsigned char fD;
};

struct Slot
{
    char pad[0x40];
    void *f40;
    char pad44[4];
    unsigned int mask;
};

struct Texture
{
    char pad[0x5C];
    int format;
};

struct Binder
{
    int stage;
    char pad[4];
    Texture *bound;
};

extern "C" void fn_8046ED58(Owner *self, int v);
extern "C" void fn_8042FA88(Slot *self);
extern "C" char *fn_8042E528(Texture *tex);
extern "C" char *fn_8042E4FC(Texture *tex);
extern "C" void *fn_8042FA34();
extern "C" void fn_8042FA0C(void *p, int a, int b);
extern "C" void GXLoadTlut(void *tlut, int name);
extern "C" void GXLoadTexObj(void *obj, int map);
extern "C" void GXSetTevOrder(int stage, int coord, int map, int color);

extern "C" void fn_8042F328(register Owner *self)
{
    fn_8046ED58(self, self->fD);
}

extern "C" void fn_8042F36C(register Slot *self, register void *v, register int unused)
{
    self->f40 = v;
}

extern "C" void fn_8042F398(register Slot *self, register unsigned int bits)
{
    self->mask |= bits;
    fn_8042FA88(self);
}

extern "C" void fn_8042F3E0(register Slot *self, register unsigned int bits)
{
    self->mask &= ~bits;
    fn_8042FA88(self);
}

extern "C" void TexBinder_Bind(register Binder *self, register Texture *tex, register void *obj)
{
    if (tex == self->bound && !obj)
        return;
    if (tex)
    {
        if (tex->format == 9)
            GXLoadTlut(fn_8042E528(tex), 0xF);
        if (obj)
            GXLoadTexObj(obj, self->stage);
        else
            GXLoadTexObj(fn_8042E4FC(tex), self->stage);
        if (!self->bound)
            GXSetTevOrder(self->stage, self->stage, self->stage, 4);
        self->bound = tex;
        fn_8042FA0C(fn_8042FA34(), 2, 1);
    }
    else
    {
        GXSetTevOrder(self->stage, 0xFF, 0xFF, 4);
        self->bound = 0;
    }
}
