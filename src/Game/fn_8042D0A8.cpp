// A float-field reset (docs/core.md row 19). The pool 0x80483790 is read through extern_pool.

struct Scaled
{
    char pad[0x40];
    float f40;
};

extern "C" void fn_8042D0A8(register Scaled *self)
{
    self->f40 = 1.0f;
}
