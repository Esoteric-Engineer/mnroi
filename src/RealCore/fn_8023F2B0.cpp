// RealCore heap: allocation wrappers, heap create and destroy, free and the largest-block search (docs/core.md row 23).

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
    int fit;          // +0x5C
};

extern "C" {

extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern unsigned int strlen(const char *s);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void fn_80245584(void *dst, int c, unsigned int n);
extern void fn_8023E178(void *mutex);
extern void fn_8023E19C(void *mutex);
extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);

extern Heap *lbl_8062D7C0[64];

void *fn_8023EF88(const char *name, int size, int align, int offset, unsigned int flags, int wait);
int fn_8023EF70(int unused, unsigned int flags);
void fn_8023FAA0(Heap *heap, Block *blk);
void fn_8023FB24(Block *blk);
void fn_8023F63C(void *ptr);

void *fn_8023F2B0(const char *name, int size, int align, int offset, unsigned int flags)
{
    return fn_8023EF88(name, size, align, offset, flags, 1);
}

void *fn_8023F2D4(const char *name, int size, int align, int offset, unsigned int flags)
{
    return fn_8023EF88(name, size, align, offset, flags, 0);
}

void *fn_8023F2F8(const char *name, int size, unsigned int flags)
{
    return fn_8023EF88(name, size, 0, 0, flags, 1);
}

void *fn_8023F328(const char *name, int size, unsigned int flags)
{
    return fn_8023EF88(name, size, 0, 0, flags, 0);
}

char *fn_8023F358(Block *blk, const char *name, int size, int extra, int magic, int flags, Block *prev, Block *next)
{
    blk->prev = prev;
    blk->magic = magic;
    blk->flags = flags;
    blk->next = next;
    blk->size = size;
    return (char *)size + 0x10;
}

int fn_8023F378(int id, const char *name, void *base, unsigned int size, int grain, int align, int extra, unsigned int flags)
{
    char buf[0x100];
    unsigned int bits = id;
    Block *low = (Block *)base;
    Heap *heap;
    Block *mid;
    Block *high;
    int ret;

    if (flags & 0x2000)
        bits |= 0x2000;
    if (flags & 0x1000)
        bits |= 0x1000;
    {
        int a = extra + 0x70;
        int b = align + 0x2F;
        mid = (Block *)((((int)base + a + b) & -align) - 0x10);
    }
    high = (Block *)((char *)base + size - (extra + 0x30));
    heap = (Heap *)(low + 1);
    strcpy(buf, name);
    strcat(buf, " LOW");
    fn_8023F358(low, buf, 0x60, extra, 0x4253, bits | 0x8000, 0, mid);
    fn_8023F358(mid, 0, (char *)high - (char *)mid - 0x10, extra, 0x4246, bits, low, high);
    strcpy(buf, name);
    strcat(buf, " HIGH");
    fn_8023F358(high, buf, 0, extra, 0x4253, bits | 0x8100, mid, 0);
    lbl_8062D7C0[id & 0x3F] = heap;
    fn_80245584(heap, 0, 0x60);
    if (strlen(name) > 7)
        memcpy(heap->name, name, 8);
    else
        strcpy(heap->name, name);
    heap->last = high;
    heap->fit = 0;
    heap->first = low;
    heap->first->magic = 0x4253;
    heap->last->magic = 0x4253;
    heap->grain = grain;
    heap->align = align;
    heap->extra = extra;
    heap->flags = bits;
    heap->free.magic = 0x4253;
    heap->free.fnext = &heap->free;
    heap->free.fprev = &heap->free;
    heap->free.size = 0x7FFFFFFF;
    heap->hasMutex = 0;
    fn_8023FAA0(heap, mid);
    if (flags & 0x800)
    {
        fn_8023E178(heap->mutex);
        heap->hasMutex = 1;
    }
    ret = mid->size;
    heap->firstBlock = fn_8023F2F8("FIRST BLOCK", 1, id);
    return ret;
}


int fn_8023F58C(int id)
{
    Heap *heap = lbl_8062D7C0[id & 0x3F];
    int ret = 0;

    if (heap)
    {
        fn_8023F63C(heap->firstBlock);
        if (heap->hasMutex)
            fn_8023E19C(heap->mutex);
        fn_80245584(heap, 0, 0x60);
        lbl_8062D7C0[id & 0x3F] = 0;
        ret = 1;
    }
    return ret;
}

int fn_8023F604(void)
{
    int i;

    for (i = 2; i < 0x40 && lbl_8062D7C0[i]; i++)
        ;
    return i;
}

void fn_8023F63C(void *ptr)
{
    Block *blk;
    Heap *heap;
    Block *prev;
    Block *next;

    if (!ptr)
        return;
    blk = (Block *)ptr - 1;
    heap = lbl_8062D7C0[blk->flags & 0x3F];
    if (heap->hasMutex)
        fn_8023E1A0(heap->mutex);
    prev = blk->prev;
    next = blk->next;
    if (prev->flags & 0x4000)
    {
        fn_8023FB24(prev);
        blk = prev;
        prev = blk->prev;
        blk->next = next;
        prev->next = blk;
        next->prev = blk;
    }
    if (next->flags & 0x4000)
    {
        fn_8023FB24(next);
        next = next->next;
        blk->prev = prev;
        blk->next = next;
        next->prev = blk;
    }
    if ((prev->flags & 0xC000) == 0)
    {
        int n = prev->size + fn_8023EF70(0, prev->flags);
        Block *end;

        n = n >= 8 ? n : 8;
        end = (Block *)((char *)prev + ((n + 0x13) & ~3));
        if (blk != end)
        {
            end->flags = blk->flags;
            blk = end;
            blk->next = next;
            blk->prev = prev;
            prev->next = blk;
            next->prev = blk;
        }
    }
    fn_8023FAA0(heap, blk);
    if (heap->hasMutex)
        fn_8023E1C4(heap->mutex);
}

FreeBlock *fn_8023F764(Heap *heap, int size, int high)
{
    FreeBlock *f = &heap->free;
    FreeBlock *best = 0;

    if (--size < 0)
        size = 0;
    if (high == 0)
    {
        for (;;)
        {
            f = f->fnext;
            if (f->size - 0x10 > size)
            {
                if (f->magic == 0x4253)
                    break;
                best = f;
                size = best->size - 0x10;
            }
        }
    }
    else
    {
        for (;;)
        {
            f = f->fprev;
            if (f->size - 0x10 > size)
            {
                if (f->magic == 0x4253)
                    break;
                best = f;
                size = best->size - 0x10;
            }
        }
    }
    return best;
}

FreeBlock *fn_8023F804(Heap *heap, int size, int high, int offset, int mask, int *pad)
{
    FreeBlock *f = &heap->free;
    int n;
    int t;

    if (high == 0)
    {
        do
        {
            f = f->fnext;
            t = (int)f + offset;
            n = ((~t & mask) + 1) & mask;
        } while (size + n > f->size);
    }
    else
    {
        do
        {
            f = f->fprev;
            t = (int)f + (f->size + offset);
            n = t & mask;
        } while (size + n > f->size);
    }
    if (f->magic == 0x4253)
        f = 0;
    *pad = n;
    return f;
}

}
