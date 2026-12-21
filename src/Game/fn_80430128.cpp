// The aim state's constructor (docs/core.md row 19). The class name follows Game/fn_8002623C.cpp.

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

class AimState
{
public:
    char pad[0x10];
    Vector v0;
    Vector v1;
    Vector v2;
    Vector v3;
    Vector v4;
    Vector v5;
    Vector v6;
    Vector v7;
    AimState();
};

__asm__(".text\n\t.globl fn_80430128\n\t.type fn_80430128,@function\nfn_80430128:");
AimState::AimState()
{
}
__asm__(".size fn_80430128, 0x98");
