// RealCore filesys.cpp from fn_80241888 to its end, after the unmatched fn_80241548 (docs/core.md row 23).

struct Node {
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int count;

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

struct Attr;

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
};

struct Mutex {
    char data[0x1C];
};

struct File;

class Request : public Node {
public:
    int id;
    int done;
    signed char fC;
    unsigned char fD;
    int f10;
    void *user;
    void (*callback)(int id, int status, void *user);
    long long f20;
    long long f28;
    char *f30;
    int f34;
    long long f38;
    File *file() { return (File *)f10; }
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

class FileSystem {
public:
    char name[0x10];
    virtual ~FileSystem();
    virtual int start();
    virtual void v18();
    virtual int open(const char *path, int mode, void **root);
    virtual void close(int h);
    virtual unsigned int read(int h, void *buf, unsigned int size, FileSystem *dev, int devh);
    virtual unsigned int write(int h, const void *buf, unsigned int size, FileSystem *dev, int devh);
    virtual long long seek(int h, long long off, int whence, FileSystem *dev, int devh);
    virtual long long size(int h);
    virtual long long discPos(int h);
    virtual void v58();
    virtual void v60();
    virtual const char *prefix();   // +0x68
    virtual unsigned int maxRead(); // +0x70
};

struct FsBase {
    char name[0x10];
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
    char thread[0x318];
    char *stack;
    char sync3A4[0x28];     // +0x3A4
    int f3CC;
    int shared;
    FileSystem *fs;
};

struct File : Node {
    File *root;
    int h;
    Dev *dev;
    FileSystem *fs;
    int f14;
    long long size;
    long long f20;
};

struct Manager {
    List freeReqs;
    Mutex lock;             // +0x0C
    List freeFiles;
    Mutex fileLock;         // +0x34
    int counter;
    Mutex counterLock;      // +0x54
    List freeDevs;
    List list7C;
    char **names;           // +0x88
    char *strings;
    Request *reqs;
    File *files;
    Dev *devs;              // +0x98
};

extern "C" {

char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
char *strncpy(char *dst, const char *src, unsigned int n);
char *strchr(const char *s, int c);
unsigned int strlen(const char *s);
int stricmp(const char *a, const char *b);

extern void fn_8023E19C(void *mutex);
extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);
extern void fn_8023EB4C(void *sync);
extern int fn_8023DDDC(int);
extern void fn_8023DD7C(int);
extern void fn_8023E98C(void);
extern void fn_8023EB20(void *sync);
extern void fn_8023EB78(void *sync);
extern void fn_80245AEC(void *p, unsigned int n);

extern const char lbl_804A3920[]; // ";"
extern const char lbl_804A3928[];
extern const char lbl_804A3958[];
extern const char lbl_804A3988[];
extern const char lbl_804A39B8[];
extern const char lbl_804A39E8[];
extern const char lbl_804A3A18[];
extern const char lbl_804A3A48[];
extern const char lbl_804A3A78[];
extern const char lbl_804A3AA8[]; // "null:"
extern const char lbl_804A3AB0[];
extern const char lbl_804F6888[];

extern Config lbl_804D80F0;
extern Sink *lbl_804D80F4[]; // lbl_804D80F0.sink
extern int lbl_804D8104[];    // lbl_804D80F0.strSize
extern unsigned int lbl_804D8118[]; // lbl_804D80F0 +0x28, the read chunk size
extern Manager *lbl_8066F5E4;
extern Manager *lbl_8066C8B0; // the block fn_80241548 allocated
extern int lbl_8066C8B8;      // 1 once initialized

Dev *fn_802407E8(int id, int shared);
Request *fn_80240818(List *list, int id, int remove);
Request *fn_80241218(Dev *d, int id, int *status);
void fn_802426DC(int i);
void fn_8024093C(Dev *d);
Request *fn_80240B68(Request *self, int kind, void *user, Dev *d);
Request *fn_80240C14(unsigned int size);
void fn_80240D14(Request *self, const char *s);
File *fn_80240F3C(int a, const char *path, int mode, Dev *d);
void fn_8024117C(File *f);
void fn_802412BC(Request *req);
Dev *fn_802422AC(const char *name);
void fn_80242244(File *f, long long *pos, long long *size);
void fn_80242988(Manager *self, int inChrg); // ~Manager
FsBase *fn_802407A8(FsBase *self, const char *name);
void fn_80240C9C(Request *r);

unsigned int fn_80241888(void)
{
    return sizeof(Manager) + lbl_804D80F0.nFiles * sizeof(File) + lbl_804D80F0.nReqs * sizeof(Request)
        + lbl_804D80F0.nDevs * (sizeof(Dev) + 1) + lbl_804D80F0.nMounts * sizeof(char *) + lbl_804D80F0.strSize + 0x18;
}

void fn_802418D0(void)
{
    int i;

    for (i = 0; i < lbl_804D80F0.nDevs; i++) {
        fn_802426DC(i);
    }
    fn_8023E19C(&lbl_8066F5E4->counterLock);
    fn_8023E19C(&lbl_8066F5E4->fileLock);
    fn_8023E19C(&lbl_8066F5E4->lock);
    fn_80242988(lbl_8066F5E4, 2);
    lbl_8066F5E4 = 0;
    if (lbl_8066C8B0) {
        lbl_804D80F4[0]->free(lbl_8066C8B0, 0);
        lbl_8066C8B0 = 0;
    }
    lbl_8066C8B8 = 0;
}

int fn_80241998(int id)
{
    int st = 0;
    Dev *d = fn_802407E8(id, 1);
    int where;
    Request *r;

    fn_8023E1A0(d->mutex28);
    r = fn_80241218(d, id, &where);
    if (where == 0) {
        if (r) {
            st = r->status();
        } else {
            st = -3;
        }
    }
    fn_8023E1C4(d->mutex28);
    return st;
}

void fn_80241A2C(int id)
{
    Dev *d = fn_802407E8(id, 1);
    int where;
    Request *r;

    fn_8023E1A0(d->mutex28);
    r = fn_80241218(d, id, &where);
    if (r && where) {
        r->cancel();
    }
    fn_8023E1C4(d->mutex28);
}

int fn_80241AAC(int id)
{
    Dev *d;
    int where;

    if (id == 0) {
        return -3;
    }
    d = fn_802407E8(id, 1);
    if (d->started == 0) {
        return -3;
    }
    do {
        fn_8023E1A0(d->mutex28);
        if (fn_80241218(d, id, &where)) {
            where &= 1;
        } else {
            where = 0;
        }
        fn_8023E1C4(d->mutex28);
        if (where) {
            if (fn_8023DDDC(0)) {
                fn_8023E98C();
                fn_8023DD7C(1);
            } else {
                fn_8023EB4C(d->sync3A4);
            }
        }
    } while (where);
    return fn_80241998(id);
}

long long fn_80241B8C(int id)
{
    Dev *d = fn_802407E8(id, 1);
    Request *r;
    long long res;

    fn_8023E1A0(d->mutex28);
    r = fn_80240818(&d->done, id, 1);
    fn_8023E1C4(d->mutex28);
    res = r->result();
    delete r;
    return res;
}

int fn_80241C34(int id)
{
    return fn_80241B8C(id);
}

void fn_80241C58(int id, void (*cb)(int id, int status, void *user))
{
    Dev *d = fn_802407E8(id, 1);
    int where;
    Request *r;

    fn_8023E1A0(d->mutex28);
    r = fn_80241218(d, id, &where);
    if (where) {
        r->callback = cb;
    } else {
        cb(r->id, r->fC, r->user);
    }
    fn_8023E1C4(d->mutex28);
}

void fn_80241CDC(int id, unsigned char kind)
{
    Dev *d = fn_802407E8(id, 1);
    Request *r;

    if (d) {
        fn_8023E1A0(d->mutex28);
        r = fn_80240818(&d->pending, id, 1);
        fn_8023E1C4(d->mutex28);
        if (r) {
            r->fD = kind;
            fn_802412BC(r);
        }
    }
}

int fn_80241D54(const char *path, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, fn_802422AC(path));
    ((ReqVPtr *)r)->vptr = lbl_804A3A48;
    fn_80240D14(r, path);
    fn_802412BC(r);
    return r->id;
}

int fn_80241DD0(const char *path, unsigned int n, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, fn_802422AC(path));
    ((ReqVPtr *)r)->vptr = lbl_804A3A18;
    fn_80240D14(r, path);
    r->f20 = n;
    fn_802412BC(r);
    return r->id;
}

int fn_80241E60(File *f, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, f->dev);
    r->f10 = (int)f;
    ((ReqVPtr *)r)->vptr = lbl_804A39E8;
    fn_802412BC(r);
    return r->id;
}

int fn_80241EC8(File *f, int size, char *buf, int count, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, f->dev);
    r->f10 = (int)f;
    r->f30 = buf;
    ((ReqVPtr *)r)->vptr = lbl_804A39B8;
    r->f28 = count;
    r->f20 = size;
    r->f38 = 0;
    fn_802412BC(r);
    return r->id;
}

int fn_80241F70(File *f, long long off, char *buf, long long count, int kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, f->dev);
    r->f10 = (int)f;
    r->f28 = count;
    r->f20 = off;
    r->f30 = buf;
    ((ReqVPtr *)r)->vptr = lbl_804A3988;
    r->f38 = 0;
    fn_802412BC(r);
    return r->id;
}

int fn_80242010(File *f, int size, char *buf, int count, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, f->dev);
    r->f10 = (int)f;
    r->f30 = buf;
    ((ReqVPtr *)r)->vptr = lbl_804A3958;
    r->f28 = count;
    r->f20 = size;
    fn_802412BC(r);
    return r->id;
}

int fn_802420A8(File *f, unsigned char kind, void *user)
{
    Request *r = fn_80240C14(0x48);

    fn_80240B68(r, kind, user, f->dev);
    r->f10 = (int)f;
    ((ReqVPtr *)r)->vptr = lbl_804A3928;
    fn_802412BC(r);
    return r->id;
}

int fn_80242110(int (*func)(int, int), Dev *d, int a, int b)
{
    int old;
    int ret;

    if (d->started == 0) {
        fn_8024093C(d);
    }
    if (d->shared) {
        d = lbl_8066F5E4->devs;
    }
    fn_8023E1A0(d->mutex6C);
    old = d->f3CC;
    d->f3CC = a;
    ret = func(a, b);
    d->f3CC = old;
    fn_8023EB20(d->sync44);
    fn_8023E1C4(d->mutex6C);
    return ret;
}

int fn_802421AC(const char *path, int mode, long long *pos, long long *size)
{
    File *f = fn_80240F3C(0x28, path, mode | 0x20001, fn_802422AC(path));

    if (f != (File *)-1) {
        fn_80242244(f, pos, size);
        fn_8024117C(f);
        return 1;
    }
    *pos = 0;
    *size = 0;
    return 0;
}

void fn_80242244(File *f, long long *pos, long long *size)
{
    *pos = f->fs->discPos(f->h);
    *size = f->size;
}

Dev *fn_802422AC(const char *path)
{
    char buf[0x10];
    int found = 0;
    int n;
    Dev *d;

    if (strchr(path, ':')) {
        fn_80245AEC(buf, sizeof(buf));
        n = strchr(path, ':') - path + 1;
        strncpy(buf, path, n);
    } else if (path[0] == '/' || path[0] == '\\') {
        fn_80245AEC(buf, sizeof(buf));
        n = strchr(lbl_8066F5E4->names[0], ':') - lbl_8066F5E4->names[0] + 1;
        strncpy(buf, lbl_8066F5E4->names[0], n);
    } else {
        return lbl_8066F5E4->devs;
    }
    for (Iter it(lbl_8066F5E4->list7C.head); it.get() && !found; it.next()) {
        d = (Dev *)it.get();
        if (stricmp(d->fs->prefix(), buf) == 0) {
            return d;
        }
    }
    return 0;
}

void fn_802423E8(const char *paths)
{
    int n = 1;
    char *p;

    fn_80245AEC(lbl_8066F5E4->strings, lbl_804D80F0.strSize);
    fn_80245AEC(lbl_8066F5E4->names, lbl_804D80F0.nMounts * 4);
    strcpy(lbl_8066F5E4->strings, paths);
    p = lbl_8066F5E4->strings;
    lbl_8066F5E4->names[0] = p;
    while ((p = strchr(p, ';')) != 0) {
        *p = 0;
        if (p[-1] == '/' || p[-1] == '\\') {
            p[-1] = 0;
        }
        lbl_8066F5E4->names[n++] = ++p;
    }
    p = lbl_8066F5E4->names[n - 1];
    p += strlen(p);
    if (p[-1] == '/' || p[-1] == '\\') {
        p[-1] = 0;
    }
}

void fn_802424F8(const char *path, int prepend)
{
    char *p = lbl_8066F5E4->strings;
    char *buf;

    if (p[1]) {
        do {
            while (*p) {
                p++;
            }
            if (p[1] == 0 && p[2] != 0) {
                *++p = '/';
            }
            *p = ';';
        } while (p[1]);
    }
    *p = 0;
    buf = (char *)__builtin_alloca(lbl_804D8104[0]);
    fn_80245AEC(buf, lbl_804D8104[0]);
    if (prepend == 1) {
        strcpy(buf, path);
        strcat(buf, lbl_804A3920);
        strcat(buf, lbl_8066F5E4->strings);
    } else {
        strcpy(buf, lbl_8066F5E4->strings);
        strcat(buf, lbl_804A3920);
        strcat(buf, path);
    }
    fn_802423E8(buf);
}

int fn_80242628(FileSystem *fs, int flags)
{
    Dev *d = (Dev *)lbl_8066F5E4->freeDevs.popFront();

    d->fs = fs;
    if (flags & 1) {
        d->shared = 1;
    }
    lbl_8066F5E4->list7C.pushBack(d);
    return d - lbl_8066F5E4->devs;
}

void fn_802426DC(int i)
{
    Dev *d = &lbl_8066F5E4->devs[i];

    if (lbl_8066F5E4->list7C.remove(d, 0)) {
        if (d->started) {
            if (d->shared == 0) {
                d->quit = 1;
                fn_8023EB20(d->sync44);
                while (d->started) {
                    fn_8023DD7C(0);
                }
                fn_8023EB78(d->sync44);
                fn_8023EB20(d->sync3A4);
                fn_8023EB78(d->sync3A4);
                lbl_804D80F4[0]->free(d->stack, 0);
                d->stack = 0;
                fn_8023E19C(d->mutex28);
                fn_8023E19C(d->mutex6C);
            }
            d->fs->v18();
        }
        fn_80245AEC(d, sizeof(Node));
        lbl_8066F5E4->freeDevs.pushBack(d);
    }
}

FsBase lbl_8062D8C0; // the null device

void fn_802428E0(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            FsBase *p = &lbl_8062D8C0;
            fn_802407A8(p, lbl_804A3AA8);
            p->vptr = lbl_804A3AB0;
        } else {
            lbl_8062D8C0.vptr = lbl_804F6888;
        }
    }
}

#define REQ_DTOR(fn)                                \
    void fn(Request *self, int inChrg)              \
    {                                               \
        ((ReqVPtr *)self)->vptr = lbl_804A3A78;     \
        if (inChrg & 1) {                           \
            fn_80240C9C(self);                      \
        }                                           \
    }

REQ_DTOR(fn_80242954)

void fn_80242988(Manager *self, int inChrg)
{
    self->list7C.clear();
    self->freeDevs.clear();
    self->freeFiles.clear();
    self->freeReqs.clear();
    if (inChrg & 1) {
        operator delete(self);
    }
}

// vtable 0x804A3A48
REQ_DTOR(fn_80242AFC)

void fn_80242B30(Request *self)
{
    Dev *d = fn_802407E8(self->id, 0);
    File *f = fn_80240F3C(0x28, self->f30, 0x30001, d);

    self->f20 = f != (File *)-1;
    self->fC = 1;
}

long long fn_80242BA4(Request *self)
{
    lbl_804D80F4[0]->free(self->f30, 0);
    return self->f20;
}

// vtable 0x804A3A18
REQ_DTOR(fn_80242BFC)

void fn_80242C30(Request *self)
{
    Dev *d = fn_802407E8(self->id, 0);
    int f = (int)fn_80240F3C(0x28, self->f30, (int)self->f20, d);

    self->f10 = f;
    self->fC = f != -1 ? 1 : -2;
}

long long fn_80242C90(Request *self)
{
    lbl_804D80F4[0]->free(self->f30, 0);
    if (self->done == 1) {
        if (self->f10 != -1) {
            fn_8024117C((File *)self->f10);
        }
    } else if (self->f10 != -1) {
        return self->f10;
    } else {
        return 0;
    }
    return 0;
}

// vtable 0x804A39E8
REQ_DTOR(fn_80242D20)

void fn_80242D54(Request *self)
{
    self->fC = 1;
}

long long fn_80242D60(Request *self)
{
    fn_8024117C((File *)self->f10);
    return 1;
}

void fn_80242D8C(Request *self)
{
}

// vtable 0x804A39B8
REQ_DTOR(fn_80242D90)

void fn_80242DC4(Request *self)
{
    long long pos;
    unsigned int n;
    unsigned int max;
    unsigned int got;

    pos = self->file()->fs->seek(self->file()->h, self->f20, 0, self->file()->root->dev->fs, self->file()->root->h);
    self->file()->root->f20 = pos;
    n = self->f28;
    max = self->file()->fs->maxRead();
    if (max && n > max) {
        n = max;
    }
    got = self->file()->fs->read(self->file()->h, self->f30, n, self->file()->root->dev->fs, self->file()->root->h);
    self->f28 -= got;
    self->f20 += got;
    self->f38 += got;
    self->f30 += got;
    if (self->f28 > 0 && got == n) {
        fn_802412BC(self);
    } else {
        self->fC = 1;
    }
}

long long fn_80242F44(Request *self)
{
    return self->f38;
}

// vtable 0x804A3988
REQ_DTOR(fn_80242F50)

void fn_80242F84(Request *self)
{
    long long pos;
    unsigned int n;
    unsigned int max;
    unsigned int got;

    pos = self->file()->fs->seek(self->file()->h, self->f20, 0, self->file()->root->dev->fs, self->file()->root->h);
    self->file()->root->f20 = pos;
    n = lbl_804D8118[0];
    if (n > (unsigned int)self->f28) {
        n = self->f28;
    }
    max = self->file()->fs->maxRead();
    if (max && n > max) {
        n = max;
    }
    got = self->file()->fs->read(self->file()->h, self->f30, n, self->file()->root->dev->fs, self->file()->root->h);
    self->f28 -= got;
    self->f20 += got;
    self->f38 += got;
    self->f30 += got;
    if (self->f28 > 0 && got == n) {
        fn_802412BC(self);
    } else {
        self->fC = 1;
    }
}

long long fn_80243118(Request *self)
{
    return self->f38;
}

// vtable 0x804A3958
REQ_DTOR(fn_80243124)

void fn_80243158(Request *self)
{
    long long pos;
    unsigned int got;

    if (self->f20 != self->file()->root->f20) {
        pos = self->file()->fs->seek(self->file()->h, self->f20, 0, 0, 0);
        self->file()->root->f20 = pos;
    }
    got = self->file()->fs->write(self->file()->h, self->f30, self->f28, 0, 0);
    self->f28 = got;
    self->file()->root->f20 += got;
    self->fC = 1;
}

long long fn_80243258(Request *self)
{
    return self->f28;
}

// vtable 0x804A3928
REQ_DTOR(fn_80243264)

void fn_80243298(Request *self)
{
    self->f20 = ((File *)self->f10)->size;
    self->fC = 1;
}

long long fn_802432B8(Request *self)
{
    return self->f20;
}

// the null device, vtable 0x804A3AB0
void fn_802432C4(FsBase *self, int inChrg)
{
    self->vptr = lbl_804F6888;
    if (inChrg & 1) {
        operator delete(self);
    }
}

int fn_802432F8(FsBase *self, const char *path, int mode, File **root)
{
    return -1;
}

void fn_80243300(FsBase *self, int h)
{
}

unsigned int fn_80243304(FsBase *self, int h, void *buf, unsigned int size, FileSystem *dev, int devh)
{
    return 0;
}

long long fn_8024330C(FsBase *self, int h, long long off, int whence, FileSystem *dev, int devh)
{
    return 0;
}

long long fn_80243318(FsBase *self, int h)
{
    return 0;
}

void fn_80243324(void)
{
    fn_802428E0(1, 65535);
}

void fn_80243350(void)
{
    fn_802428E0(0, 65535);
}

extern void (*const lbl_804826F4)(void);
extern void (*const lbl_804828C0)(void);
void (*const lbl_804826F4)(void) __attribute__((section(".ctors"))) = fn_80243324;
void (*const lbl_804828C0)(void) __attribute__((section(".dtors"))) = fn_80243350;
}
