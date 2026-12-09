// Text flag setters and test, and a font swap (docs/core.md row 21). The struct name is a placeholder.

struct Text
{
    char pad[0x10];
    unsigned int flags;
    char pad14[4];
    int font;
    int dirty;
};

extern "C" int fn_80426E50(register Text *self);

extern "C" void fn_80426D90(register Text *self)
{
    if (!fn_80426E50(self))
    {
        self->flags |= 1;
        self->dirty = 1;
    }
}

extern "C" void fn_80426DF0(register Text *self)
{
    if (fn_80426E50(self))
    {
        self->flags &= ~1;
        self->dirty = 1;
    }
}

extern "C" int fn_80426E50(register Text *self)
{
    return self->flags & 1;
}

extern "C" int Text_SetFont(register Text *self, register int font)
{
    int old = self->font;
    self->font = font;
    return old;
}
