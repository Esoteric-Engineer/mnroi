// RealCore filesys.cpp from fn_80241888, after the unmatched fn_80241548 (docs/core.md row 23).

struct Node {
    Node *next;
};

struct List {
    Node *head;
    Node *tail;
    int count;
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
    void *fs;
};

struct File : Node {
    char pad[0x24];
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
    char pad88[0x14];
};

extern "C" {

extern void fn_8023E19C(void *mutex);
extern void fn_8023E1A0(void *mutex);
extern void fn_8023E1C4(void *mutex);
extern void fn_8023EB4C(void *sync);
extern int fn_8023DDDC(int);
extern void fn_8023DD7C(int);
extern void fn_8023E98C(void);

extern Config lbl_804D80F0;
extern Sink *lbl_804D80F4[]; // lbl_804D80F0.sink
extern Manager *lbl_8066F5E4;
extern Manager *lbl_8066C8B0; // the block fn_80241548 allocated
extern int lbl_8066C8B8;      // 1 once initialized

Dev *fn_802407E8(int id, int shared);
Request *fn_80240818(List *list, int id, int remove);
Request *fn_80241218(Dev *d, int id, int *status);
void fn_802426DC(int i);
void fn_80242988(Manager *self, int inChrg); // ~Manager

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

}
