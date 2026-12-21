// RealCore filesys.cpp: the file system manager, its device threads and requests (docs/core.md row 23).

extern "C" void fn_8023E144(void *mutex);

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Node {
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int count;

    List() { tail = 0; head = 0; count = 0; }

    void pushBack(Node *n)
    {
        Node *t = tail;
        n->next = 0;
        tail = n;
        count++;
        if (t == 0) {
            head = n;
        } else {
            t->next = n;
        }
    }

    void pushFront(Node *n)
    {
        n->next = head;
        head = n;
        count++;
        if (n->next == 0) {
            tail = n;
        }
    }

    void insertAfter(Node *prev, Node *n)
    {
        if (prev->next == 0) {
            tail = n;
        }
        n->next = prev->next;
        prev->next = n;
        count++;
    }

    void insert(Node *prev, Node *n)
    {
        if (prev == 0) {
            pushFront(n);
        } else {
            insertAfter(prev, n);
        }
    }

    Node *first() { return head; }

    Node *popFront()
    {
        Node *n = head;
        if (n) {
            if (head == tail) {
                tail = 0;
                head = 0;
            } else {
                head = head->next;
            }
            count--;
            n->next = 0;
        }
        return n;
    }

    int remove(Node *node, Node *prev)
    {
        int found = 0;
        if (node == head) {
            found = 1;
            count--;
            if (node == tail) {
                head = 0;
                tail = 0;
            } else {
                head = node->next;
            }
        } else if (head) {
            if (prev == 0) {
                prev = head;
            }
            while (prev->next && prev->next != node) {
                prev = prev->next;
            }
            if (prev->next && prev->next == node) {
                found = 1;
                count--;
                prev->next = node->next;
                if (node == tail) {
                    tail = prev;
                }
            }
        }
        if (found) {
            node->next = 0;
        }
        return found;
    }
};

struct Iter {
    Node *p;
    Iter(Node *n) : p(n) {}
    Node *get() { return p; }
    void next()
    {
        if (p) {
            p = p->next;
        }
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
    int nReqs;
    int nMounts;
    int strSize;
    int nDevs;
    int stackSize;
    int pad20[4];
    int dvd;
};

class Mutex {
public:
    char data[0x1C];

    Mutex() { fn_8023E144(this); }
};

struct File;

class FileSystem {
public:
    char name[0x10];
    virtual ~FileSystem();
    virtual int start();
    virtual void v18();
    virtual int open(const char *path, int mode, File **root);
    virtual void close(int h);
    virtual unsigned int read(int h, void *buf, unsigned int size, FileSystem *dev, int devh);
    virtual int v38(int a, int b, int c);
    virtual long long seek(int h, long long off, int whence, FileSystem *dev, int devh);
    virtual long long size(int h);
};

struct FsBase {
    char name[0x10];
    const void *vptr;
};

class Request : public Node {
public:
    int id;
    int done;
    signed char fC;
    unsigned char fD;       // priority
    int f10;
    void *user;
    void (*callback)(int id, int status, void *user);
    long long f20;
    long long f28;
    char *f30;
    int pad34[3];
    int status()
    {
        if (done == 1) {
            return -1;
        }
        return fC;
    }
    virtual ~Request();
    virtual void run();
    virtual long long result();
    virtual void cancel();
};

struct ReqVPtr {
    char base[0x40];
    const void *vptr;
};

struct Dev : Node { // 0x3D8 bytes
    int started;
    int quit;
    Request *cur;
    List pending;           // +0x010
    List done;              // +0x01C
    char mutex28[0x1C];
    char sync44[0x28];
    char mutex6C[0x1C];
    char thread[0x318];     // +0x088
    char *stack;            // +0x3A0
    char sync3A4[0x28];
    int f3CC;               // highest priority served
    int shared;             // +0x3D0
    FileSystem *fs;         // +0x3D4
};

struct File : Node {
    File *root;
    int h;
    Dev *dev;
    FileSystem *fs;
    int f14;
    long long size;         // +0x18
    long long f20;
};

struct Manager {
    List freeReqs;
    Mutex lock;             // +0x0C
    List freeFiles;         // +0x28
    Mutex fileLock;         // +0x34
    int counter;            // +0x50
    Mutex counterLock;      // +0x54
    List freeDevs;          // +0x70
    List list7C;
    char **names;           // +0x88
    char *strings;          // +0x8C
    Request *reqs;          // +0x90
    File *files;            // +0x94
    Dev *devs;              // +0x98
};

extern "C" {

char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
unsigned int strlen(const char *s);

extern void fn_8023E178(void *mutex);
extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);
extern void fn_8023EAF0(void *sync);
extern void fn_8023EB20(void *sync);
extern void fn_8023EB4C(void *sync);
extern void fn_80245AEC(void *p, unsigned int n);
extern int fn_8023DC08(void *thread, void *(*func)(void *), void *param, char *stack, unsigned int stackSize, int priority);
extern void fn_8024538C(void *dst, const void *src, unsigned int n);

extern const char lbl_804F6888[];
extern const char lbl_804A3A78[];
extern const char lbl_804A38C4[]; // "File System"
extern const char lbl_804A38D0[]; // the source path
extern const char lbl_804A390C[]; // ""
extern const char lbl_804A3910[];

extern Config lbl_804D80F0;
extern Manager *lbl_8066F5E4;
extern Manager *lbl_8066C8B0; // the block fn_80241548 allocated
extern int lbl_8066C8B8;      // 1 once initialized
extern FileSystem *lbl_8066C8C0[2];
extern const char lbl_804A3914[];
extern const char lbl_804A391C[];
extern FsBase lbl_8062D8C0; // the null device
extern void fn_8023E0D8(void (*fn)(void));
unsigned int fn_80241888(void);
void fn_802418D0(void);
int fn_80242628(FileSystem *fs, int flags);
void fn_802423E8(const char *paths);
void *fn_802413BC(void *param);
Dev *fn_802422AC(const char *name);

FsBase *fn_802407A8(FsBase *self, const char *name)
{
    self->vptr = lbl_804F6888;
    strcpy(self->name, name);
    return self;
}

void fn_802407E4(int id, int status, void *user)
{
}

Dev *fn_802407E8(int id, int shared)
{
    Dev *d = &lbl_8066F5E4->devs[(unsigned char)id];
    if (d->shared && shared) {
        return lbl_8066F5E4->devs;
    }
    return d;
}

Request *fn_80240818(List *list, int id, int remove)
{
    Request *prev = 0;
    Request *r;

    for (Iter it(list->head); it.get(); it.next()) {
        r = (Request *)it.get();
        if (r->id == id) {
            if (remove) {
                list->remove(r, prev);
            }
            return r;
        }
        prev = r;
    }
    return 0;
}

void fn_8024093C(Dev *d)
{
    if (d->shared) {
        d->started = 1;
        d->fs->start();
        return;
    }
    fn_8023E1A0(&lbl_8066F5E4->lock);
    fn_8023E178(d->mutex28);
    d->cur = 0;
    fn_8023EAF0(d->sync44);
    fn_8023EAF0(d->sync3A4);
    fn_8023E178(d->mutex6C);
    d->f3CC = 0xFF;
    d->fs->start();
    d->stack = (char *)lbl_804D80F0.sink->alloc(lbl_804D80F0.stackSize, Attr(4, 1).chain(Attr(2, 0x20)).chain(Attr(1, lbl_804A38C4)).chain(Attr(5, lbl_804A38D0)).chain(Attr(6, 0x14F)));
    fn_8023DC08(d->thread, fn_802413BC, d, d->stack, lbl_804D80F0.stackSize, 1);
    fn_8023EB4C(d->sync3A4);
    fn_8023E1C4(&lbl_8066F5E4->lock);
}

int fn_80240AE0(Request *self, Dev *d)
{
    int n;

    fn_8023E1A0(&lbl_8066F5E4->counterLock);
    n = lbl_8066F5E4->counter++;
    if (lbl_8066F5E4->counter == 0x10000) {
        lbl_8066F5E4->counter = 1;
    }
    fn_8023E1C4(&lbl_8066F5E4->counterLock);
    return (n << 8) | (d - lbl_8066F5E4->devs);
}

Request *fn_80240B68(Request *self, unsigned char kind, void *user, Dev *d)
{
    ((ReqVPtr *)self)->vptr = lbl_804A3A78;
    if (d->started == 0) {
        fn_8024093C(d);
    }
    self->done = 0;
    self->fC = 0;
    self->fD = kind;
    self->f10 = -1;
    self->user = user;
    self->callback = fn_802407E4;
    self->f20 = 0;
    self->f28 = 0;
    self->f30 = 0;
    self->id = fn_80240AE0(self, d);
    return self;
}

Request *fn_80240C14(void)
{
    Request *r;

    fn_8023E1A0(&lbl_8066F5E4->lock);
    r = (Request *)lbl_8066F5E4->freeReqs.popFront();
    fn_8023E1C4(&lbl_8066F5E4->lock);
    return r;
}

void fn_80240C9C(Request *r)
{
    r->id = 0;
    fn_8023E1A0(&lbl_8066F5E4->lock);
    lbl_8066F5E4->freeReqs.pushBack(r);
    fn_8023E1C4(&lbl_8066F5E4->lock);
}

void fn_80240D14(Request *self, const char *s)
{
    unsigned int n;

    if (s == 0) {
        s = lbl_804A390C;
    }
    n = strlen(s) + 1;
    self->f30 = (char *)lbl_804D80F0.sink->alloc(n, Attr(4, 1).chain(Attr(1, s)).chain(Attr(5, lbl_804A38D0)).chain(Attr(6, 0x1CC)));
    fn_8024538C(self->f30, s, n);
}

void fn_80240DFC(Request *self)
{
    Dev *d;

    self->done = 1;
    d = fn_802407E8(self->id, 1);
    if (d->pending.remove(self, 0)) {
        d->done.pushFront(self);
        self->callback(self->id, -1, self->user);
    }
}

int fn_80240F3C(void *self, const char *path, int mode, Dev *d)
{
    int root;
    int h = -1;
    char buf[0x100];
    File *f;

    root = h;
    if (d == lbl_8066F5E4->devs) {
        int i;
        const char *name;
        for (i = 0; i < lbl_804D80F0.nMounts && (name = lbl_8066F5E4->names[i]) != 0; i++) {
            d = fn_802422AC(name);
            if (d->started == 0) {
                fn_8024093C(d);
            }
            strcpy(buf, name);
            strcat(buf, lbl_804A3910);
            strcat(buf, path);
            h = d->fs->open(buf, mode, (File **)&root);
            if (h != -1) {
                break;
            }
        }
    } else {
        h = d->fs->open(path, mode, (File **)&root);
    }
    if (h != -1) {
        if (mode & 0x10000) {
            d->fs->close(h);
            return 1;
        }
        fn_8023E1A0(&lbl_8066F5E4->fileLock);
        f = (File *)lbl_8066F5E4->freeFiles.popFront();
        fn_8023E1C4(&lbl_8066F5E4->fileLock);
        f->h = h;
        f->dev = d;
        f->fs = d->fs;
        f->size = d->fs->size(h);
        f->root = f;
        {
            File *r = (File *)root;
            if (r != (File *)-1) {
                f->root = r;
                f->dev = r->dev;
            }
        }
        return (int)f;
    }
    return -1;
}

void fn_8024117C(File *f)
{
    f->fs->close(f->h);
    fn_80245AEC(f, sizeof(File));
    fn_8023E1A0(&lbl_8066F5E4->fileLock);
    lbl_8066F5E4->freeFiles.pushFront(f);
    fn_8023E1C4(&lbl_8066F5E4->fileLock);
}

Request *fn_80241218(Dev *d, int id, int *status)
{
    Request *r = 0;

    *status = 0;
    if (d->started) {
        r = d->cur;
        if (r && r->id == id) {
            *status = -1;
        } else if ((r = fn_80240818(&d->pending, id, 0)) != 0) {
            *status = 1;
        } else {
            r = fn_80240818(&d->done, id, 0);
        }
    }
    return r;
}

void fn_802412BC(Request *req)
{
    Dev *d = fn_802407E8(req->id, 1);
    unsigned int key;
    Request *prev;
    Request *n;

    fn_8023E1A0(d->mutex28);
    prev = 0;
    key = (req->fD << 24) | (req->id & 0xFFFF00);
    n = (Request *)d->pending.head;
    while (n && key >= (unsigned int)((n->fD << 24) | (n->id & 0xFFFF00))) {
        prev = n;
        if (prev) {
            n = (Request *)prev->next;
        }
    }
    d->pending.insert(prev, req);
    fn_8023E1C4(d->mutex28);
    fn_8023EB20(d->sync44);
}

void *fn_802413BC(void *param)
{
    Dev *d = (Dev *)param;
    Request *r;

    d->started = 1;
    fn_8023EB20(d->sync3A4);
    while (d->quit == 0) {
        fn_8023E1A0(d->mutex28);
        d->cur = 0;
        r = (Request *)d->pending.first();
        if (r && r->fD <= d->f3CC) {
            d->pending.popFront();
            d->cur = r;
        }
        fn_8023E1C4(d->mutex28);
        if (d->cur == 0) {
            fn_8023EB4C(d->sync44);
            continue;
        }
        if (r->done != 1) {
            r->run();
        }
        if (r->fC) {
            fn_8023E1A0(d->mutex28);
            d->done.pushFront(r);
            d->cur = 0;
            fn_8023E1C4(d->mutex28);
            void (*cb)(int, int, void *) = r->callback;
            cb(r->id, r->status(), r->user);
            fn_8023EB20(d->sync3A4);
        }
    }
    d->started = 0;
    return 0;
}

int fn_80241548(Manager *m, unsigned int size)
{
    int i;
    int n;

    if (m == 0) {
        size = fn_80241888();
        m = lbl_8066C8B0 = (Manager *)lbl_804D80F0.sink->alloc(size, Attr(1, lbl_804A38C4));
    }
    fn_80245AEC(m, size);
    new (m) Manager;
    lbl_8066F5E4 = m;
    lbl_8066F5E4->names = (char **)(lbl_8066F5E4 + 1);
    lbl_8066F5E4->strings = (char *)(lbl_8066F5E4->names + lbl_804D80F0.nMounts);
    lbl_8066F5E4->reqs = (Request *)(((int)(lbl_8066F5E4->strings + lbl_804D80F0.strSize) + 7) & ~7);
    lbl_8066F5E4->files = (File *)(lbl_804D80F0.nReqs * sizeof(Request) + (int)lbl_8066F5E4->reqs);
    lbl_8066F5E4->devs = (Dev *)(lbl_8066F5E4->files + lbl_804D80F0.nFiles);
    fn_8023E178(&lbl_8066F5E4->lock);
    fn_8023E178(&lbl_8066F5E4->fileLock);
    {
        Request *p = lbl_8066F5E4->reqs;
        for (i = 0; i < lbl_804D80F0.nReqs; i++) {
            lbl_8066F5E4->freeReqs.pushBack(p);
            p++;
        }
    }
    {
        File *p = lbl_8066F5E4->files;
        for (i = 0; i < lbl_804D80F0.nFiles; i++) {
            lbl_8066F5E4->freeFiles.pushBack(p);
            p++;
        }
    }
    {
        Dev *p = lbl_8066F5E4->devs;
        for (i = 0; i < lbl_804D80F0.nDevs; i++) {
            lbl_8066F5E4->freeDevs.pushBack(p);
            p++;
        }
    }
    lbl_8066F5E4->counter = 1;
    fn_8023E178(&lbl_8066F5E4->counterLock);
    fn_80242628((FileSystem *)&lbl_8062D8C0, 0);
    n = 2;
    for (i = 0; i < n; i++) {
        fn_80242628(lbl_8066C8C0[i], 0);
    }
    fn_802423E8(lbl_804D80F0.dvd == 1 ? lbl_804A3914 : lbl_804A391C);
    fn_8024093C(fn_802422AC(lbl_8066F5E4->names[0]));
    fn_8023E0D8(fn_802418D0);
    lbl_8066C8B8 = 1;
    return 1;
}

}
