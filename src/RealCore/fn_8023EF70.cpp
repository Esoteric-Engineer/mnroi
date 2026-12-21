// RealCore heap: the heap table's extra-size getter and the allocator (docs/core.md row 23).

struct Block
{
    unsigned short magic; // 'BS' heap edge, 'BF' free, 'BM' in use
    unsigned short flags;
    int size;
    Block *next;
    Block *prev;
};

struct FreeBlock : Block
{
    FreeBlock *fnext; // +0x10
    FreeBlock *fprev; // +0x14
};

struct Heap
{
    char name[8];
    Block *first;
    Block *last;
    FreeBlock free; // +0x10, the free list's sentinel
    int grain;      // +0x28
    int align;      // +0x2C
    int extra;      // +0x30, added to each allocation's size
    unsigned int flags;
    int hasMutex;   // +0x38
    char mutex[0x1C];
    void *firstBlock; // +0x58
    int fit;          // +0x5C, 0 first fit, 1 best fit, 2 fn_8023F928
};

extern "C" {

extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);

extern Heap *lbl_8062D7C0[64];

char *fn_8023F358(Block *blk, const char *name, int size, int extra, int magic, int flags, Block *prev, Block *next);
FreeBlock *fn_8023F804(Heap *heap, int size, int high, int offset, int mask, int *pad);
FreeBlock *fn_8023F870(Heap *heap, int size, int high, int offset, int mask, int *pad);
FreeBlock *fn_8023F928(Heap *heap, int size, int high, int offset, int mask, int *pad);
void fn_8023FAA0(Heap *heap, Block *blk);
void fn_8023FB24(Block *blk);

int fn_8023EF70(int unused, unsigned int flags)
{
    return lbl_8062D7C0[flags & 0x3F]->extra;
}

// Allocates from the heap flags & 0x3F names.
void *fn_8023EF88(const char *name, int size, int align, int offset, unsigned int flags, int wait)
{
    Heap *heap = lbl_8062D7C0[flags & 0x3F];
    char *p = 0;
    int retry = 0; // never set, but the loop tests it

    if (size <= 0)
        return 0;
    do
    {
        Block *blk;
        Block save;
        Block *hdr;
        Block *rest;
        int pad;
        int grain;
        int mask;
        int need;
        int total;
        int off;
        int blkSize;
        int left;

        if (heap->hasMutex)
            fn_8023E1A0(heap->mutex);
        grain = heap->grain - 1;
        if (align == 0)
        {
            if (flags & 0x400)
                mask = heap->align - 1;
            else
                mask = grain;
        }
        else
            mask = align - 1;
        need = size + fn_8023EF70(0, flags);
        need = need >= 8 ? need : 8;
        if (mask <= 2)
            mask = 3;
        if (flags & 0x100)
            mask = grain >= mask ? grain : mask;
        total = need + 0x10;
        pad = mask;
        off = offset + 0x10;
        if (flags & 0x100)
            off = offset - need;
        switch (heap->fit)
        {
        case 0:
        default:
            blk = fn_8023F804(heap, total, flags & 0x100, off, mask, &pad);
            break;
        case 1:
            blk = fn_8023F870(heap, total, flags & 0x100, off, mask, &pad);
            break;
        case 2:
            blk = fn_8023F928(heap, total, flags & 0x100, off, mask, &pad);
            break;
        }
        total += pad;
        if (blk)
        {
            blkSize = blk->size;
            fn_8023FB24(blk);
            save.next = blk->next;
            save.prev = blk->prev;
            if (flags & 0x100)
            {
                p = (char *)((((int)blk + blkSize - need + offset) & ~mask) - offset);
                rest = (Block *)(((int)blk + 3) & ~3);
            }
            else
            {
                p = (char *)((((int)((char *)blk + (mask + 0x10)) + offset) & ~mask) - offset);
                rest = (Block *)(((int)blk + total + 3) & ~3);
            }
            hdr = (Block *)p - 1;
            hdr->next = save.next;
            hdr->prev = save.prev;
            if (flags & 0x100)
                left = (((int)hdr + blkSize - total) & ~grain) - (((int)hdr + grain) & ~grain);
            else
                left = (((int)hdr + blkSize) & ~grain) - (((int)hdr + total + grain) & ~grain);
            if (left > 0x17)
            {
                if (flags & 0x100)
                {
                    rest->next->prev = hdr;
                    hdr->next = rest->next;
                    hdr->prev = rest;
                    fn_8023F358(rest, 0, 0, 0, 0x4246, 0, rest->prev, hdr);
                    fn_8023FAA0(heap, rest);
                }
                else
                {
                    hdr->next->prev = rest;
                    hdr->prev->next = hdr;
                    fn_8023F358(rest, 0, 0, 0, 0x4246, 0, hdr, hdr->next);
                    fn_8023FAA0(heap, rest);
                    hdr->next = rest;
                }
            }
            else
            {
                hdr->next->prev = hdr;
                hdr->prev->next = hdr;
            }
            // not hdr: the DOL computes the header again here
            fn_8023F358((Block *)p - 1, 0, size, heap->extra, 0x424D, flags, hdr->prev, hdr->next);
        }
        if (heap->hasMutex)
            fn_8023E1C4(heap->mutex);
    } while (retry == 1);
    return p;
}

}
