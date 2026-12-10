// RealCore heap from fn_8023F870 to the file's end, after the unmatched fn_8023F804 (docs/core.md row 23).
// Owns the dump's .rodata 0x804A3790-0x804A38C4 and the .sdata 0x8066C8A4-0x8066C8B0.

struct Block
{
    unsigned short magic;
    unsigned short flags;
    int size;
    Block *next;
    Block *prev;
};

struct FreeBlock : Block
{
    FreeBlock *fnext;
    FreeBlock *fprev;
};

struct Heap
{
    char name[8];
    Block *first;
    Block *last;
    FreeBlock free;
    int grain;
    int align;
    int extra;
    unsigned int flags;
    int hasMutex;
    char mutex[0x1C];
};

struct HeapIter
{
    const char *name;
    int size;
    int actual;
    int span;
    char *ptr;
    int status;
    unsigned int flags;
};

extern "C" {

extern void fn_8023EEA4(const char *fmt, ...);
extern int fn_802456C8(void *data, int len, int seed);
extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);
extern void fn_80245B14(void *dst, const void *src, unsigned int n);
extern int fn_804116D0(void *p, int size, int flag);

extern Heap *lbl_8062D7C0[64];

int fn_8023EF70(int unused, unsigned int flags);
char *fn_8023F358(Block *blk, const char *name, int size, int extra, int magic, int flags, Block *prev, Block *next);
FreeBlock *fn_8023F764(Heap *heap, int size, int high);
int fn_8023FF8C(HeapIter *it, int id);
int fn_80240038(HeapIter *it);
int fn_80240150(Block *blk);

extern const char *lbl_8066C8A4;
extern const char *lbl_8066C8A8;
extern int lbl_8066C8AC;

FreeBlock *fn_8023F870(Heap *heap, int size, int high, int offset, int mask, int *pad)
{
    FreeBlock *f = &heap->free;
    int bestPad = 0;
    FreeBlock *best = f;
    int n;

    if (high == 0)
    {
        do
        {
            f = f->fnext;
            n = ((~((int)f + offset) & mask) + 1) & mask;
            if (size + n <= f->size && f->size < best->size)
            {
                bestPad = n;
                best = f;
            }
        } while (f->magic != 0x4253);
    }
    else
    {
        do
        {
            f = f->fprev;
            n = (int)f + (f->size + offset);
            n &= mask;
            if (size + n <= f->size && f->size < best->size)
            {
                bestPad = n;
                best = f;
            }
        } while (f->magic != 0x4253);
    }
    if (best->magic == 0x4253)
        best = 0;
    *pad = bestPad;
    return best;
}

FreeBlock *fn_8023F928(Heap *heap, int size, int high, int offset, int mask, int *pad)
{
    FreeBlock *f = &heap->free;
    int bestPad = 0;
    FreeBlock *best = f;
    FreeBlock *ret = f;
    int max = 0;
    int n;

    if (high == 0)
    {
        do
        {
            f = f->fnext;
            n = ((~((int)f + offset) & mask) + 1) & mask;
            if (size + n <= f->size && f->size < best->size)
            {
                best = f;
                if (f->size > max && f->magic != 0x4253)
                {
                    max = f->size;
                    bestPad = n;
                    ret = f;
                }
            }
        } while (f->magic != 0x4253);
    }
    else
    {
        do
        {
            f = f->fprev;
            n = (int)f + (f->size + offset);
            n &= mask;
            if (size + n <= f->size && f->size < best->size)
            {
                best = f;
                if (f->size > max && f->magic != 0x4253)
                {
                    max = f->size;
                    bestPad = n;
                    ret = f;
                }
            }
        } while (f->magic != 0x4253);
    }
    if (ret->magic == 0x4253)
        ret = 0;
    *pad = bestPad;
    return ret;
}

int fn_8023FA34(Heap *heap, int high)
{
    FreeBlock *f = &heap->free;
    int total = 0;

    if (high == 0)
    {
        for (f = f->fnext; f->magic != 0x4253; f = f->fnext)
            total += f->size - 0x10;
    }
    else
    {
        for (f = f->fprev; f->magic != 0x4253; f = f->fprev)
            total += f->size - 0x10;
    }
    return total;
}

void fn_8023FAA0(Heap *heap, FreeBlock *blk)
{
    FreeBlock *next = &heap->free;
    int size = (char *)blk->next - (char *)blk;
    FreeBlock *prev = next;

    if (blk > (FreeBlock *)((char *)next->fnext + ((char *)next->fprev - (char *)next->fnext) / 2))
    {
        do
            prev = prev->fprev;
        while (blk < prev);
        next = prev->fnext;
    }
    else
    {
        do
            next = next->fnext;
        while (blk > next);
        prev = next->fprev;
    }
    blk->size = size;
    blk->fnext = next;
    blk->fprev = prev;
    prev->fnext = blk;
    next->fprev = blk;
    blk->magic = 0x4246;
    blk->flags |= 0x4000;
}

void fn_8023FB24(FreeBlock *f)
{
    FreeBlock *prev = f->fprev;
    FreeBlock *next = f->fnext;

    prev->fnext = next;
    next->fprev = prev;
    f->magic = 0x424F;
    f->flags &= ~0x4000;
}

void fn_8023FB4C(int id)
{
    const char *status[3] = { "BAD", "ok", "-" };
    static const char line[] = "----------------------------------------------------------------------------\n";
    static const char fmt[] = "%-24.24s %08lx %11lu %11lu %04x %04x %3s\n";
    HeapIter it;
    int total;
    int crc;

    if (fn_8023FF8C(&it, id))
    {
        fn_8023EEA4("Name                      Address        Size      Actual Type  CRC Sentinel\n");
        total = 0;
        fn_8023EEA4(line);
        do
        {
            if (it.flags & 0x4000)
            {
                int size = it.size;

                crc = 0;
                if (it.span > 0 && !(it.flags & 0x8000))
                    crc = fn_802456C8(it.ptr + 8, it.actual - 8, 0xFBEA);
                total += size;
                fn_8023EEA4(fmt, "   SPACE ", it.ptr, size, it.span, it.flags, crc, status[it.status]);
            }
            else
            {
                crc = 0;
                if (it.size != 0 && !(it.flags & 0x8000))
                    crc = fn_802456C8(it.ptr, it.size, 0xFBEA);
                fn_8023EEA4(fmt, it.name, it.ptr, it.size, it.span, it.flags, crc, status[it.status]);
            }
        } while (fn_80240038(&it));
        fn_8023EEA4("\nTOTAL FREE MEMORY: %ld ($%08lx)\n", total, total);
        fn_8023EEA4(line);
    }
}

int fn_8023FCE8(char *ptr)
{
    return ((Block *)ptr - 1)->size;
}

unsigned short fn_8023FCF0(char *ptr)
{
    return ((Block *)ptr - 1)->flags;
}

const char *fn_8023FCF8(char *ptr)
{
    Block *blk = (Block *)ptr - 1;
    const char *name = 0;

    if (blk->flags & 0x1000)
        name = ptr + blk->size + lbl_8062D7C0[blk->flags & 0x3F]->extra;
    return name;
}

int fn_8023FD34(int id)
{
    Heap *heap = lbl_8062D7C0[id & 0x3F];
    FreeBlock *f;

    if (heap->hasMutex)
        fn_8023E1A0(heap->mutex);
    f = fn_8023F764(heap, 0, 0);
    if (heap->hasMutex)
        fn_8023E1C4(heap->mutex);
    return f ? f->size - 0x10 : 0;
}

int fn_8023FDBC(int id)
{
    Heap *heap = lbl_8062D7C0[id & 0x3F];
    int total;

    if (heap->hasMutex)
        fn_8023E1A0(heap->mutex);
    total = fn_8023FA34(heap, 0);
    if (heap->hasMutex)
        fn_8023E1C4(heap->mutex);
    return total;
}

char *fn_8023FE2C(char *ptr, int size)
{
    Block *blk = (Block *)ptr - 1;
    unsigned short flags = blk->flags;
    Heap *heap = lbl_8062D7C0[flags & 0x3F];
    Block *next;
    Block *split;
    int need;
    int extra;
    int mask;
    int avail;

    if (heap->hasMutex)
        fn_8023E1A0(heap->mutex);
    next = blk->next;
    if (next->flags & 0x4000)
    {
        fn_8023FB24((FreeBlock *)next);
        next = next->next;
        blk->next = next;
        next->prev = blk;
    }
    need = size;
    if (size < 8)
    {
        if (size == -1)
            need = 0x40000000;
        else if (size >= 0)
            need = 8;
    }
    extra = fn_8023EF70(0, flags);
    mask = heap->grain - 1;
    avail = (char *)next - (char *)blk - 0x10;
    if (need + extra > avail)
    {
        size = avail - extra;
        need = size;
    }
    fn_80245B14(ptr + need, ptr + blk->size, extra);
    blk->size = size;
    split = (Block *)((int)(ptr + need + extra + mask) & ~mask);
    if (next - split > 0x30)
    {
        fn_8023F358(split, 0, 0, 0, 0x4246, 0, blk, next);
        fn_8023FAA0(heap, (FreeBlock *)split);
        next->prev = split;
        blk->next = split;
    }
    if (heap->hasMutex)
        fn_8023E1C4(heap->mutex);
    return ptr;
}

int fn_8023FF8C(HeapIter *it, int id)
{
    Block *blk = lbl_8062D7C0[id & 0x3F]->first;
    char *ptr = (char *)(blk + 1);

    if (blk->flags & 0x4000)
        it->name = lbl_8066C8A4;
    else if (!(it->name = fn_8023FCF8(ptr)))
        it->name = lbl_8066C8A8;
    it->ptr = ptr;
    it->size = blk->size;
    it->actual = blk->size + 0x10;
    it->span = (char *)blk->next - (char *)blk;
    it->flags = blk->flags;
    it->status = fn_80240150(blk);
    return 1;
}

int fn_80240038(HeapIter *it)
{
    Block *blk = ((Block *)it->ptr - 1)->next;
    char *ptr;

    if (blk)
    {
        ptr = (char *)(blk + 1);
        if (blk->flags & 0x4000)
            it->name = lbl_8066C8A4;
        else if (!(it->name = fn_8023FCF8(ptr)))
            it->name = lbl_8066C8A8;
        it->ptr = ptr;
        it->size = blk->size;
        it->actual = blk->size + 0x10;
        it->span = (char *)blk->next - (char *)blk;
        it->flags = blk->flags;
        it->status = fn_80240150(blk);
        return 1;
    }
    return 0;
}

int fn_802400E8(Block *p)
{
    int ok = 0;

    if (fn_804116D0(p, 0x18, 0) && (p->magic == 0x4246 || p->magic == 0x4253))
        ok = 1;
    else
        lbl_8066C8AC = 1;
    return ok;
}

int fn_80240150(Block *blk)
{
    int ok = 0;

    if (blk->magic == 0x4253)
    {
        if (!(blk->flags & 0x8000))
            lbl_8066C8AC = 2;
        else
            ok = 1;
    }
    else if (blk->magic == 0x4246)
    {
        if (blk->flags & 0x4000)
        {
            ok = fn_802400E8(((FreeBlock *)blk)->fnext);
            if (ok)
                ok = fn_802400E8(((FreeBlock *)blk)->fprev);
        }
    }
    else if (blk->magic == 0x424D)
    {
        if ((blk->flags & 0x2000) && *(int *)((char *)(blk + 1) + blk->size) != 0x42454E44)
            lbl_8066C8AC = 3;
        else
            ok = 1;
    }
    else
        lbl_8066C8AC = 4;
    return ok;
}

const char *lbl_8066C8A4 = "SPACE";
const char *lbl_8066C8A8 = "No name";
int lbl_8066C8AC = 0;

// uncalled; their literals end .rodata (matching_notes.md)
inline const char *sn_empty() { return ""; }
inline const char *sn_bad_alloc() { return "bad_alloc"; }

}
