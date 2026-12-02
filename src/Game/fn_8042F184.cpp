// A generation check and a guarded getter (docs/core.md row 19). Struct names are placeholders.

inline int sn_return_decl(int a) { return a; }

extern int lbl_8066B9D0;

struct Stamped
{
    char pad[0xEC];
    int stamp;
};

struct Guarded
{
    void *f0;
    void *f4;
};

extern "C" int fn_8042FA58(Guarded *self);

extern "C" int fn_8042F184(register void *self, register Stamped *p)
{
    return p->stamp == lbl_8066B9D0;
}

extern "C" void *fn_8042F1C4(register Guarded *self)
{
    if (fn_8042FA58(self))
    {
        return self->f4;
    }
    else
    {
        return 0;
    }
}
