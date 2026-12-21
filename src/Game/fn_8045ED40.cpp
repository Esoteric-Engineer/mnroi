// HandleE's copy constructor (class name is a guess; see fn_8045E6AC.cpp).
extern "C" char lbl_804F58B8[];
extern "C" void RefBase_AddRef(void *impl);

class HandleE
{
public:
    void *impl;       // +0x0
    const void *vptr; // +0x4
    HandleE(const HandleE &other);
};

HandleE::HandleE(register const HandleE &other)
{
    vptr = lbl_804F58B8;
    RefBase_AddRef(other.impl);
    impl = other.impl;
}
