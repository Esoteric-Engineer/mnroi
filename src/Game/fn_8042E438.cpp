// Copies a matrix.

struct Matrix {
    float m[4][4];
};

inline int sn_return_decl(int a) { return a; }

extern "C" void Matrix_Copy(register Matrix *self, register Matrix *src)
{
    *self = *src;
}
