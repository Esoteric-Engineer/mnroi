// RealCore heap: the heap table's extra-size getter; fn_8023EF88 follows unmatched (docs/core.md row 23).

struct Heap
{
    char pad[0x30];
    int extra;
};

extern "C" {

extern Heap *lbl_8062D7C0[64];

int fn_8023EF70(int unused, unsigned int flags)
{
    return lbl_8062D7C0[flags & 0x3F]->extra;
}

}
