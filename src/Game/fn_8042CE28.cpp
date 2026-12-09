// Int to float (docs/core.md row 19).

inline int sn_return_decl(int a) { return a; }

extern "C" float Math_IntToFloat(register int x)
{
    return (float)x;
}
