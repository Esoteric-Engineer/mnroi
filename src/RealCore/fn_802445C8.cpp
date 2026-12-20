// RealCore DVD device ("dvd:"), the file system's disc back end (docs/core.md row 23).

struct Node {
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int count;

    void pushFront(Node *n)
    {
        n->next = head;
        head = n;
        count++;
        if (n->next == 0) {
            tail = n;
        }
    }

    Node *popFront()
    {
        Node *n = head;
        if (n) {
            if (n == tail) {
                tail = 0;
                head = 0;
            } else {
                head = n->next;
            }
            count--;
            n->next = 0;
        }
        return n;
    }

    void init()
    {
        head = 0;
        tail = 0;
        count = 0;
    }

    void clear()
    {
        Node *n = head;
        Node *p = n;
        while (p && p->next) {
            n = p->next;
            p->next = 0;
            p = n;
        }
        tail = 0;
        head = 0;
        count = 0;
    }
};

struct Attr {
    int key;
    const void *value;
    mutable const Attr *link;
    Attr(int k, int v) : key(k), value((const void *)v), link(0) {}
    Attr(int k, const char *v) : key(k), value(v), link(0) {}
    const Attr &chain(const Attr &n) const
    {
        n.link = this;
        return n;
    }
};

class Sink {
public:
    virtual void *alloc(unsigned int size, const Attr &attrs);
    virtual void free(void *p, const Attr *attrs);
};

struct Config {
    int f0;
    Sink *sink;
    int nFiles;
};

struct DVDFileInfo {
    char block[0x30];
    unsigned int startAddr;
    unsigned int length; // +0x34
    void *callback;
};

struct Rec : Node {
    DVDFileInfo fi;
    int pos; // +0x40
    int size;
};

struct OSMessageQueue {
    char data[0x20];
};

class Device {
public:
    char name[0x10];
    virtual ~Device();
    virtual int start();
    virtual void stop();
    virtual int open(const char *path, int mode, void **root);
    virtual void close(Rec *r);
    virtual int read(Rec *r, char *buf, int size, void *dev, int devh);
    virtual int write(Rec *r, const char *buf, int size, void *dev, int devh);
    virtual long long seek(Rec *r, long long off, int whence, void *dev, int devh);
    virtual long long size(Rec *r);
};

class DvdDev : public Device {
public:
    Rec *recs;
    List free;
};

struct DvdBase {
    char name[0x10];
    const void *vptr;
    Rec *recs;
    List free;
};

struct Bounce {
    char data[0x8000];
    char *at(int i)
    {
        return data + i;
    }
};

struct ReadState {
    int state;
    int dst;
    int off;
    int size;
    int dstDn;
    int dstUp;
    int dstEnd;
    int dstEndDn;
    int offDn;
    int offUp;
    int offEnd;
    int offEndDn;
    int skew;
    int skewInv;
    int issued;
    char pad[0x24];
    Bounce buf;
};

extern "C" {

int strncmp(const char *a, const char *b, unsigned int n);
void DCInvalidateRange(void *p, unsigned int n);
int DVDReadAsyncPrio(DVDFileInfo *fi, void *addr, int length, int offset, void (*cb)(int, DVDFileInfo *), int prio);
int DVDConvertPathToEntrynum(const char *path);
int DVDFastOpen(int entry, DVDFileInfo *fi);
int DVDClose(DVDFileInfo *fi);
int DVDGetDriveStatus(void);
void OSInitMessageQueue(OSMessageQueue *q, void **msgs, int n);
int OSSendMessage(OSMessageQueue *q, void *msg, int flags);
int OSReceiveMessage(OSMessageQueue *q, void **msg, int flags);
void __builtin_delete(void *p);

void fn_8023DD7C(int ms);
void fn_802407A8(void *self, const char *name);
void fn_8024538C(void *dst, const void *src, int n);
void fn_80245AEC(void *p, unsigned int n);

extern const char lbl_804A3BD8[]; // "DVD File Handles"
extern const char lbl_804A3BEC[]; // "dvd:"
extern const char lbl_804A3BF8[];
extern const char lbl_804F6888[];
extern Config lbl_804D80F0;

void fn_80244968(int result, DVDFileInfo *fi);

DvdBase lbl_8062D900;
OSMessageQueue lbl_8062D924;
void *lbl_8062D944[32];
ReadState lbl_8062D9E0 __attribute__((aligned(32)));

void fn_802445C8(void)
{
    lbl_8062D9E0.state = 5;
    fn_80244968(0, 0);
}

int fn_802445FC(DVDFileInfo *fi)
{
    ReadState *s = &lbl_8062D9E0;
    int state = s->state;
    int n = 0;

    if (state == 2) {
        n = s->skewInv;
        fn_8024538C((void *)s->dst, s->buf.at(s->skew), n);
        s->off += n;
        s->dst += n;
    } else if (state == 3) {
        n = s->dstEndDn - s->dst;
        DCInvalidateRange((void *)s->dst, n);
        s->off += n;
        s->dst += n;
    } else if (state == 4) {
        n = s->dstEnd - s->dst;
        if (n > 0x4000) {
            n = 0x4000;
        }
        fn_8024538C((void *)s->dst, s->buf.data, n);
        s->off += n;
        s->dst += n;
    } else if (state == 1) {
        n = s->size;
        fn_8024538C((void *)s->dst, s->buf.at(s->skew), n);
        lbl_8062D9E0.state = state;
        fn_802445C8();
        return n;
    }
    {
        ReadState *t = &lbl_8062D9E0;
        if (t->dst == t->dstUp && t->dst < t->dstEndDn) {
            lbl_8062D9E0.state = 3;
            t->issued = DVDReadAsyncPrio(fi, (void *)t->dst, t->dstEndDn - t->dst, t->off, fn_80244968, 2);
            return n;
        }
    }
    {
        ReadState *t = &lbl_8062D9E0;
        if (t->dstEnd > t->dst) {
            int m = (t->dstEnd - t->dst + 31) & ~31;
            if (m > 0x4000) {
                m = 0x4000;
            }
            lbl_8062D9E0.state = 4;
            t->issued += DVDReadAsyncPrio(fi, t->buf.data, m, t->off, fn_80244968, 2);
            return n;
        }
    }
    fn_802445C8();
    return n;
}

void fn_802447B0(DVDFileInfo *fi, int dst, int off, int size)
{
    ReadState *s;

    if (size == 0) {
        fn_802445C8();
        return;
    }
    s = &lbl_8062D9E0;
    s->size = size;
    s->off = off;
    s->dst = dst;
    s->dstDn = s->dst & ~31;
    s->dstUp = (s->dst + 31) & ~31;
    s->dstEnd = s->dst + s->size;
    s->dstEndDn = (s->dst + s->size) & ~31;
    s->offDn = s->off & ~31;
    s->offUp = (s->off + 31) & ~31;
    s->offEnd = s->off + s->size;
    s->offEndDn = (s->off + s->size) & ~31;
    s->skew = s->off - s->offDn;
    s->skewInv = 32 - s->skew;
    s->issued = 0;
    if (size <= 31) {
        lbl_8062D9E0.state = 1;
        s->issued = DVDReadAsyncPrio(fi, s->buf.data, (s->offEnd - s->offDn + 31) & ~31, s->offDn, fn_80244968, 2);
        return;
    }
    if (s->skew) {
        lbl_8062D9E0.state = 2;
        s->issued += DVDReadAsyncPrio(fi, s->buf.data, (s->skewInv + 31) & ~31, s->offDn, fn_80244968, 2);
        return;
    }
    {
        ReadState *t = &lbl_8062D9E0;
        if (t->dst == t->dstUp && t->dst < t->dstEndDn) {
            lbl_8062D9E0.state = 3;
            t->issued = DVDReadAsyncPrio(fi, (void *)t->dst, t->dstEndDn - t->dst, t->off, fn_80244968, 2);
            return;
        }
    }
    {
        ReadState *t = &lbl_8062D9E0;
        if (t->dstEnd > t->dst) {
            int m = (t->dstEnd - t->dst + 31) & ~31;
            if (m > 0x4000) {
                m = 0x4000;
            }
            lbl_8062D9E0.state = 4;
            t->issued += DVDReadAsyncPrio(fi, t->buf.data, m, t->off, fn_80244968, 2);
            return;
        }
    }
}

void fn_80244968(int result, DVDFileInfo *fi)
{
    OSSendMessage(&lbl_8062D924, (void *)1, 1);
}

Rec *fn_80244998(DvdBase *self)
{
    return (Rec *)self->free.popFront();
}

void fn_802449E4(DvdBase *self, Rec *r)
{
    fn_80245AEC(r, sizeof(Rec));
    self->free.pushFront(r);
}

int fn_80244A48(DvdBase *self)
{
    Rec *r;
    int i;

    self->recs = (Rec *)lbl_804D80F0.sink->alloc(lbl_804D80F0.nFiles * sizeof(Rec), Attr(1, lbl_804A3BD8).chain(Attr(4, 1)));
    fn_80245AEC(self->recs, lbl_804D80F0.nFiles * sizeof(Rec));
    r = self->recs;
    for (i = 0; i < lbl_804D80F0.nFiles; i++) {
        self->free.pushFront(r);
        r++;
    }
    OSInitMessageQueue(&lbl_8062D924, lbl_8062D944, 32);
    return 1;
}

void fn_80244B5C(DvdBase *self)
{
    lbl_804D80F0.sink->free(self->recs, 0);
}

int fn_80244BA0(DvdDev *self, const char *path, int mode, void **root)
{
    char buf[0x100];
    char *d = buf;
    Rec *r = fn_80244998((DvdBase *)self);
    int ok;
    int e;

    for (; *path; path++) {
        if (*path == '\\') {
            *d++ = '/';
        } else {
            *d++ = *path;
        }
    }
    *d = 0;
    d = buf;
    if (strncmp(d, lbl_804A3BEC, 4) == 0) {
        d = buf + 4;
    }
    ok = 0;
    e = DVDConvertPathToEntrynum(d + 1);
    if (e != -1) {
        ok = DVDFastOpen(e, &r->fi);
    }
    if (!ok) {
        self->close(r);
        return -1;
    }
    r->size = r->fi.length;
    return (int)r;
}

void fn_80244C94(DvdBase *self, Rec *r)
{
    DVDClose(&r->fi);
    fn_802449E4(self, r);
}

int fn_80244CD4(DvdBase *self, Rec *r, char *buf, int size)
{
    void *msg;
    int st;
    int n;

    if (size > r->size - r->pos) {
        size = r->size - r->pos;
        if (r->pos >= r->size) {
            size = 0;
        }
    }
    n = 0;
    fn_802447B0(&r->fi, (int)buf, r->pos, size);
    OSReceiveMessage(&lbl_8062D924, &msg, 1);
    while (lbl_8062D9E0.state != 5) {
        n += fn_802445FC(&r->fi);
        OSReceiveMessage(&lbl_8062D924, &msg, 1);
    }
    while ((st = DVDGetDriveStatus()) != 0 && st != 8 && st != 1) {
        fn_8023DD7C(100);
    }
    r->pos += n;
    return n;
}

long long fn_80244DC8(DvdDev *self, Rec *r, long long off, int whence)
{
    switch (whence) {
    case 0:
        r->pos = off;
        break;
    case 1:
        r->pos += off;
        break;
    case 2:
        r->pos = self->size(r) - off;
        break;
    }
    return off;
}

long long fn_80244E64(DvdBase *self, Rec *r)
{
    return r->size;
}

long long fn_80244E74(DvdBase *self, Rec *r)
{
    return 0;
}

void fn_80244E80(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            DvdBase *p = &lbl_8062D900;
            fn_802407A8(p, lbl_804A3BEC);
            p->vptr = lbl_804A3BF8;
            p->free.init();
        } else {
            DvdBase *p = &lbl_8062D900;
            p->vptr = lbl_804A3BF8;
            p->free.clear();
            p->vptr = lbl_804F6888;
        }
    }
}

void fn_80244F6C(DvdBase *self, int inChrg)
{
    self->vptr = lbl_804A3BF8;
    self->free.clear();
    self->vptr = lbl_804F6888;
    if (inChrg & 1) {
        __builtin_delete(self);
    }
}

void fn_80245000(void)
{
    fn_80244E80(1, 65535);
}

void fn_8024502C(void)
{
    fn_80244E80(0, 65535);
}

extern void (*const lbl_80482700)(void);
extern void (*const lbl_804828C4)(void);
void (*const lbl_80482700)(void) __attribute__((section(".ctors"))) = fn_80245000;
void (*const lbl_804828C4)(void) __attribute__((section(".dtors"))) = fn_8024502C;
}
