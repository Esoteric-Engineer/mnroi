// A Vector's float-array accessor (docs/core.md row 19).

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(8)));

extern "C" float *fn_804304CC(register Vector *v)
{
    return &v->x;
}
