// RealCore hlafile.cpp: async whole-file loads and reads over the file system's requests (docs/core.md row 23).

struct Attr {
    int key;
    const void *value;
    mutable const Attr *link;
    Attr(int k, int v) : key(k), value((const void *)v), link(0) {}
    Attr(int k, const char *v) : key(k), value(v), link(0) {}
    Attr(int k, const int *v) : key(k), value(v), link(0) {}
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
    int size;
    Sink *sink;
    int pad8[8];
    unsigned int chunk;
    int align;
};

struct Mutex {
    char data[0x1C];
};

struct File;

struct Rec {
    int id;
    Rec *next;
    int done;
    int waited;
    int cancel;
    char *mem;
    void (*cb)(int id);
    volatile int req;
    File *file;
    int pos;
    int left;
    char *buf;
};

struct RecList {
    Rec *head;
    Rec *tail;
};

typedef void (*ReqCb)(int id, int status, Rec *r);

extern "C" {

void fn_8023E144(Mutex *m);
void fn_8023E178(Mutex *m);
void fn_8023E1A0(Mutex *m);
void fn_8023E1C4(Mutex *m);
void fn_80241A2C(int id);
int fn_80241AAC(int id);
long long fn_80241B8C(int id);
void fn_80241C58(int id, ReqCb cb);
int fn_80241DD0(const char *path, unsigned int mode, unsigned char kind, void *user);
int fn_80241E60(File *f, unsigned char kind, void *user);
int fn_80241EC8(File *f, int pos, char *buf, int count, unsigned char kind, void *user);
int fn_802420A8(File *f, unsigned char kind, void *user);

extern Config lbl_804D80F0;

Mutex lbl_8062D8E0;
Rec *lbl_8066C8BC = 0; // the records
int lbl_8066F5E8;      // their count
RecList lbl_8066F5EC;  // the free list
int lbl_8066F5F4;      // the serial

void fn_802434A0(RecList *l, Rec *r)
{
    fn_8023E1A0(&lbl_8062D8E0);
    if (l->head == 0) {
        l->head = r;
    } else {
        l->tail->next = r;
    }
    l->tail = r;
    r->next = 0;
    fn_8023E1C4(&lbl_8062D8E0);
}

Rec *fn_8024350C(RecList *l)
{
    Rec *r = 0;
    fn_8023E1A0(&lbl_8062D8E0);
    if (l->head) {
        r = l->head;
        l->head = r->next;
    }
    fn_8023E1C4(&lbl_8062D8E0);
    return r;
}

void fn_80243568(Rec *r)
{
    lbl_8066F5F4 += 0x100;
    if (lbl_8066F5F4 == 0) {
        lbl_8066F5F4 = 0x100;
    }
    r->id = (r->id & 0xFF) | lbl_8066F5F4;
}

Rec *fn_80243598(int id)
{
    int i = id & 0xFF;
    Rec *r;
    if (id <= 0xFF || i >= lbl_8066F5E8) {
        return 0;
    }
    r = &lbl_8066C8BC[i];
    if (r->id != id) {
        return 0;
    }
    return r;
}

void fn_802435E0(Rec *r)
{
    if (r->cancel && r->mem > (char *)1) {
        lbl_804D80F0.sink->free(r->mem, 0);
    }
    r->req = 0;
    r->id = r->id & 0xFF;
    fn_802434A0(&lbl_8066F5EC, r);
}

void fn_80243660(Rec *r)
{
    int cancel;
    void (*cb)(int);
    int waited;

    fn_8023E1A0(&lbl_8062D8E0);
    cancel = r->cancel;
    cb = r->cb;
    waited = r->waited;
    r->req = 0;
    fn_8023E1C4(&lbl_8062D8E0);
    if (cancel) {
        if (waited == 0) {
            fn_802435E0(r);
        }
    } else if (cb) {
        cb(r->id);
    }
}

void fn_802436E0(int id, int status, Rec *r)
{
    fn_80241B8C(r->req);
    fn_80243660(r);
}

void fn_80243718(int id, int status, Rec *r)
{
    int n = fn_80241B8C(r->req);
    unsigned int c;

    r->done += n;
    r->buf += n;
    if ((unsigned int)n < lbl_804D80F0.chunk || r->cancel) {
        r->req = fn_80241E60(r->file, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_802436E0);
        }
    } else {
        r->pos += n;
        r->left -= n;
        c = r->left;
        if (c > lbl_804D80F0.chunk) {
            c = lbl_804D80F0.chunk;
        }
        r->req = fn_80241EC8(r->file, r->pos, r->buf, c, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_80243718);
        }
    }
}

void fn_80243814(int id, int status, Rec *r)
{
    long long size = fn_80241B8C(r->req);
    unsigned int c;

    if (r->cancel) {
        r->req = fn_80241E60(r->file, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_802436E0);
        }
    } else {
        int flags = r->left;
        char *mem;
        r->left = size;
        mem = (char *)lbl_804D80F0.sink->alloc(size, Attr(flags & 0x100 ? 4 : 0, 1).chain(Attr(flags & 0x400 ? 2 : 0, lbl_804D80F0.align)).chain(Attr(1, "ASYNCFILE BUF")).chain(Attr(7, &flags)).chain(Attr(5, "C:/packages/realcore/6.27.00/source/file/cmn/hlafile.cpp")).chain(Attr(6, 320)));
        r->mem = mem;
        r->buf = mem;
        c = r->left;
        if (c > lbl_804D80F0.chunk) {
            c = lbl_804D80F0.chunk;
        }
        r->req = fn_80241EC8(r->file, r->pos, mem, c, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_80243718);
        }
    }
}

void fn_802439E0(int id, int status, Rec *r)
{
    File *f = (File *)fn_80241B8C(r->req);
    unsigned int c;

    r->file = f;
    if (f == 0) {
        fn_80243660(r);
    } else if (r->cancel) {
        r->req = fn_80241E60(f, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_802436E0);
        }
    } else if (r->mem == 0) {
        c = r->left;
        if (c > lbl_804D80F0.chunk) {
            c = lbl_804D80F0.chunk;
        }
        r->req = fn_80241EC8(f, r->pos, r->buf, c, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_80243718);
        }
    } else {
        r->req = fn_802420A8(f, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_80243814);
        }
    }
}

void fn_80243B00(int id, int status, Rec *r)
{
    int n = fn_80241B8C(r->req);
    unsigned int c;

    r->done += n;
    r->buf += n;
    if ((unsigned int)n < lbl_804D80F0.chunk || r->cancel) {
        fn_80243660(r);
    } else {
        r->pos += n;
        r->left -= n;
        c = r->left;
        if (c > lbl_804D80F0.chunk) {
            c = lbl_804D80F0.chunk;
        }
        r->req = fn_80241EC8(r->file, r->pos, r->buf, c, 99, r);
        if (r->req) {
            fn_80241C58(r->req, fn_80243B00);
        }
    }
}

void fn_80243BD4(int n, int flags)
{
    if (lbl_8066C8BC == 0 && n <= 0x100) {
        Rec *recs;
        int i;
        lbl_8066F5E8 = n;
        recs = (Rec *)lbl_804D80F0.sink->alloc(n * sizeof(Rec), Attr(flags & 0x100 ? 4 : 0, 1).chain(Attr(flags & 0x400 ? 2 : 0, lbl_804D80F0.align)).chain(Attr(1, "ASYNCFILE")).chain(Attr(7, &flags)).chain(Attr(5, "C:/packages/realcore/6.27.00/source/file/cmn/hlafile.cpp")).chain(Attr(6, 504)));
        lbl_8066F5EC.tail = &recs[n - 1];
        lbl_8066F5EC.head = recs;
        lbl_8066C8BC = recs;
        fn_8023E178(&lbl_8062D8E0);
        for (i = 0; i < n; i++) {
            lbl_8066C8BC[i].id = i;
            lbl_8066C8BC[i].next = &lbl_8066C8BC[i + 1];
            lbl_8066C8BC[i].req = 0;
        }
        lbl_8066C8BC[n - 1].next = 0;
    }
}

int fn_80243D80(const char *path, int flags)
{
    Rec *r = fn_8024350C(&lbl_8066F5EC);
    if (r == 0) {
        return 0;
    }
    fn_80243568(r);
    r->left = flags;
    r->done = 0;
    r->waited = 0;
    r->cancel = 0;
    r->cb = 0;
    r->pos = 0;
    r->buf = 0;
    r->mem = (char *)1;
    r->req = fn_80241DD0(path, 1, 100, r);
    if (r->req == 0) {
        return 0;
    }
    fn_80241C58(r->req, fn_802439E0);
    return r->id;
}

int fn_80243E30(const char *path, char *buf, int size)
{
    Rec *r = fn_8024350C(&lbl_8066F5EC);
    fn_80243568(r);
    r->left = size;
    r->buf = buf;
    r->done = 0;
    r->waited = 0;
    r->cancel = 0;
    r->mem = 0;
    r->cb = 0;
    r->pos = 0;
    r->req = fn_80241DD0(path, 1, 100, r);
    fn_80241C58(r->req, fn_802439E0);
    return r->id;
}

int fn_80243EC0(File *f, int pos, char *buf, unsigned int size)
{
    Rec *r = fn_8024350C(&lbl_8066F5EC);
    if (r == 0) {
        return 0;
    }
    fn_80243568(r);
    r->file = f;
    r->done = 0;
    r->waited = 0;
    r->cancel = 0;
    r->mem = 0;
    r->cb = 0;
    r->pos = pos;
    r->left = size;
    r->buf = buf;
    if (size > lbl_804D80F0.chunk) {
        size = lbl_804D80F0.chunk;
    }
    r->req = fn_80241EC8(f, pos, buf, size, 100, r);
    if (r->req == 0) {
        return 0;
    }
    fn_80241C58(r->req, fn_80243B00);
    return r->id;
}

int fn_80243F94(int id)
{
    int ret;
    Rec *r;

    fn_8023E1A0(&lbl_8062D8E0);
    r = fn_80243598(id);
    if (r == 0) {
        ret = -1;
    } else {
        ret = r->req == 0;
    }
    fn_8023E1C4(&lbl_8062D8E0);
    return ret;
}

int fn_80243FFC(int id, char **outBuf, int *outSize)
{
    int cancel = 0;
    Rec *r;

    fn_8023E1A0(&lbl_8062D8E0);
    r = fn_80243598(id);
    if (r) {
        cancel = r->cancel;
        if (cancel == 0) {
            r->waited = 1;
        }
    }
    fn_8023E1C4(&lbl_8062D8E0);
    if (r == 0 || cancel) {
        return -1;
    }
    while (r->req) {
        fn_80241AAC(r->req);
    }
    if (r->cancel) {
        if (outBuf) {
            *outBuf = 0;
        }
        if (outSize) {
            *outSize = 0;
        }
        fn_802435E0(r);
        return -1;
    }
    if (outBuf) {
        *outBuf = r->buf - r->done;
    }
    if (outSize) {
        *outSize = r->done;
    }
    fn_802435E0(r);
    return 1;
}

int fn_80244120(int id)
{
    int req = 0;
    int cancel = 0;
    int waited = 0;
    Rec *r;

    fn_8023E1A0(&lbl_8062D8E0);
    r = fn_80243598(id);
    if (r) {
        req = r->req;
        cancel = r->cancel;
        waited = r->waited;
        if (req || waited == 0) {
            r->cancel = 1;
        }
    }
    fn_8023E1C4(&lbl_8062D8E0);
    if (r == 0 || cancel || r->cancel == 0) {
        return -1;
    }
    if (req) {
        fn_80241A2C(req);
    } else if (waited == 0) {
        fn_802435E0(r);
    }
    return 1;
}

void fn_802441EC(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            fn_8023E144(&lbl_8062D8E0);
        }
    }
}

void fn_8024422C(void)
{
    fn_802441EC(1, 65535);
}

extern void (*const lbl_804826FC)(void);
void (*const lbl_804826FC)(void) __attribute__((section(".ctors"))) = fn_8024422C;
}
