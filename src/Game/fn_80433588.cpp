// Link wrappers that forward to the implementation's virtual slots (names are guesses; docs/versus.md section 5).

inline int sn_return_decl(int a) { return a; }

// Link's implementation as the wrappers see it: the same object as LinkImpl below, with its virtual slots declared.
class LinkImplVT
{
public:
    int unk0; // +0x0, the vptr follows at +0x4
    virtual void v0();
    virtual int v1();
    virtual void v2();
};

class Link
{
public:
    LinkImplVT *impl; // +0x0, the vptr follows at +0x4
    virtual ~Link();
    void release();
    int get();
};

void Link::release()
{
    impl->v2();
}

int Link::get()
{
    return impl->v1();
}

extern "C" void *fn_80165158(void *owner, int size);

extern "C" void *fn_8043365C(register int size, register void *owner)
{
    return fn_80165158(owner, size);
}

extern "C" int fn_804336A8(register char *self)
{
    return *(int *)(self + 0x4C);
}

extern "C" char lbl_804F31D0[];
extern "C" char lbl_804F31A8[];
extern "C" char lbl_804F3180[];
extern "C" char lbl_804F3160[];
extern "C" void *Handle_MakeKey(void *self, void *owner, int key);

struct Name
{
    int a;
    int b;
};

struct Pmf // a member-function pointer: delta, index, function
{
    short delta;
    short index;
    void *pfn;
};

class LinkBase
{
public:
    int x; // +0x0; the real constructor also stores its own vptr at +0x4
    LinkBase();
};

class LinkImpl : public LinkBase
{
public:
    const void *vptr; // +0x4
    void *owner;      // +0x8
    Pmf name;         // +0xC
    Name *result;     // +0x14
    LinkImpl(void *owner, const void *name);
    Name *getResult();
    void invoke();
};

LinkImpl::LinkImpl(register void *owner, register const void *name)
    : vptr(lbl_804F31D0), owner(owner), name(*(const Pmf *)name),
      result((Name *)Handle_MakeKey(this, owner, ((const Name *)name)->a))
{
}

class LinkImplB : public LinkBase
{
public:
    const void *vptr; // +0x4
    void *owner;      // +0x8
    Pmf name;         // +0xC
    Name *result;     // +0x14
    LinkImplB(void *owner, const int *name);
    Name *getResult();
    void invoke();
};

LinkImplB::LinkImplB(register void *owner, register const int *name)
    : vptr(lbl_804F31A8), owner(owner), name(*(const Pmf *)name),
      result((Name *)Handle_MakeKey(this, owner, ((const Name *)name)->a))
{
}

class CueBase
{
public:
    int x; // +0x0; the real constructor also stores its own vptr at +0x4
    CueBase();
};

class CueImpl : public CueBase
{
public:
    const void *vptr; // +0x4
    int name;         // +0x8
    int *result;      // +0xC
    CueImpl(const int *name);
    int *getResult();
    void invoke(int arg);
};

CueImpl::CueImpl(register const int *name)
    : vptr(lbl_804F3180), name(*name), result((int *)Handle_MakeKey(this, 0, *name))
{
}

class EntryBase
{
public:
    void *x[3]; // +0x0; the real constructor also stores its own vptr at +0xC
    EntryBase();
};

class ListEntry : public EntryBase
{
public:
    const void *vptr; // +0xC
    int value;        // +0x10
    ListEntry();
    void notify();
};

ListEntry::ListEntry() : vptr(lbl_804F3160) {}

class LinkFlagVT
{
public:
    int unk0; // +0x0, the vptr follows at +0x4
    virtual void v0();
    virtual int v1();
    virtual void v2(int flag);
};

struct LinkFlag
{
    LinkFlagVT *impl; // +0x0
};

extern "C" void fn_80433884(register LinkFlag *self, register int flag)
{
    self->impl->v2(flag);
}

extern "C" void fn_8043323C(void *list, int flag);

void ListEntry::notify()
{
    fn_8043323C(x[0], value);
}

extern "C" void fn_8042A5A0(void *self, int inChrg);

extern "C" void fn_8043392C(register CueImpl *self, register int inChrg)
{
    self->vptr = lbl_804F3180;
    fn_8042A5A0(self, inChrg);
}

int *CueImpl::getResult()
{
    return result;
}

void CueImpl::invoke(register int arg)
{
    ((void (*)(int))name)(arg);
    return;
}

extern "C" void fn_80433C30(void *self, int inChrg);

extern "C" void fn_804339F4(register LinkImplB *self, register int inChrg)
{
    self->vptr = lbl_804F31A8;
    fn_80433C30(self, inChrg);
}

Name *LinkImplB::getResult()
{
    return result;
}

void LinkImplB::invoke()
{
    ((void (*)(void *))name.pfn)((char *)owner + name.delta);
}

extern "C" void fn_80433AC4(register LinkImpl *self, register int inChrg)
{
    self->vptr = lbl_804F31D0;
    fn_80433C30(self, inChrg);
}

Name *LinkImpl::getResult()
{
    return result;
}

void LinkImpl::invoke()
{
    ((void (*)(void *))name.pfn)((char *)owner + name.delta);
}

extern "C" void fn_80433CF0(register void *self, register int inChrg);

extern "C" void fn_80433B94(register void *self, register int inChrg)
{
    fn_80433CF0(self, 0);
}

extern "C" void fn_8023E144(void *self);
extern "C" void fn_8023E2FC(void *self, void *sub, int a, int b);

class LoadList
{
public:
    char pad[0x1C]; // +0x0
    LoadList();
};

LoadList::LoadList()
{
    fn_8023E144((char *)this + 0x1C);
    fn_8023E2FC(this, (char *)this + 0x1C, 0, 0);
}

extern "C" void RefBase_Destroy(void *self, int inChrg);

extern "C" void fn_80433C30(register void *self, register int inChrg)
{
    RefBase_Destroy(self, inChrg);
}

extern "C" char lbl_804F3218[];
extern "C" char lbl_804F31F8[];
extern "C" void RefBase_Init(void *self);

LinkBase::LinkBase()
{
    RefBase_Init(this);
    *(const void **)((char *)this + 0x4) = lbl_804F3218;
}

EntryBase::EntryBase()
{
    *(const void **)((char *)this + 0xC) = lbl_804F31F8;
}

extern "C" void fn_80433CF0(register void *self, register int inChrg)
{
    *(const void **)((char *)self + 0xC) = lbl_804F31F8;
}
