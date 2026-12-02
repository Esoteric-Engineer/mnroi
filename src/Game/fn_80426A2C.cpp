// Two-float vector constructor and setter (docs/core.md row 1), then a timer's delta, an all-clear test
// and an image's width and height (row 21). Struct names past Vec2 are placeholders.

class Vec2
{
public:
    float x;
    float y;
    Vec2();
};

__asm__(".text\n\t.globl fn_80426A2C\n\t.type fn_80426A2C,@function\nfn_80426A2C:");
Vec2::Vec2()
{
}
__asm__(".size fn_80426A2C, 0x28");

extern "C" void fn_80426A54(register Vec2 *v, register float x, register float y)
{
    v->x = x;
    v->y = y;
}

struct Timer
{
    char pad[0x50];
    float delta;
};

struct Slots
{
    char pad[0x770];
    void *f770;
    void *f774;
    void *f778;
};

extern "C" void *fn_802CCAB8(void *image);
extern "C" int fn_804292E4(void *tex);
extern "C" int fn_80429310(void *tex);

extern "C" float fn_80426A84(register Timer *self)
{
    return self->delta;
}

extern "C" int fn_80426AB0(register Slots *self)
{
    return !self->f770 && !self->f774 && !self->f778;
}

extern "C" int fn_80426B04(register void *image)
{
    return fn_804292E4(fn_802CCAB8(image));
}

extern "C" int fn_80426B54(register void *image)
{
    return fn_80429310(fn_802CCAB8(image));
}
