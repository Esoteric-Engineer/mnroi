// RealCore glue: the stream module from fn_80413528 (docs/core.md row 24).

typedef struct Mutex {
    char data[0x1C];
} Mutex;

typedef struct Req {
    int id;
    int state;
    struct Req *prev;
    struct Req *next;
    int type;
    char name[0x100];
    unsigned char *mem; // +0x114
    int offset;
    int marker;
    unsigned char *start;
} Req;

typedef struct Stream Stream;

typedef struct Kind {
    Stream *stream;
    int index;
    int bytes;
    unsigned char *first;
} Kind;

typedef struct Match {
    int mask;
    int value;
    int result;
} Match;

struct Stream {
    int tag;
    Mutex mutex;
    Req *slots; // +0x20
    int nslots;
    Match *matches;
    int nmatches;
    Kind *kinds;
    int nkinds;
    unsigned char *base;
    unsigned char *start;
    unsigned char *end;
    int mode; // +0x44
    int prio2;
    int prio;
    int low;
    int below;
    int level;
    unsigned char *consumed; // +0x5C
    unsigned char *rd;
    unsigned char *wr;
    Req *head; // +0x68
    Req *cur;
    Req *tail;
    Req *free;
    char name[0x100]; // +0x78
    void *handle;
    int pos;
    int file; // +0x180
    int chunk;
    int min; // +0x188
};

int fn_80411B7C(Kind *h, Stream **ps, Kind **ph);
void fn_80411BFC(Stream *s, int n);
void fn_804124EC(Stream *s, int prio);
void fn_8023E1A0(Mutex *m);
void fn_8023E1C4(Mutex *m);

static inline unsigned int get32(unsigned char *p)
{
    return p[3] << 24 | p[2] << 16 | p[1] << 8 | p[0];
}

static inline void put32(void *q, unsigned int v)
{
    unsigned char *p = q;

    p[0] = v;
    p[1] = v >> 8;
    p[2] = v >> 16;
    p[3] = v >> 24;
}

unsigned char *fn_80413528(Kind *h)
{
    Stream *s;
    Kind *k;
    unsigned char *p;
    unsigned char *q;
    unsigned int size;
    unsigned int tag;
    int left;

    if (fn_80411B7C(h, &s, &k)) {
        return 0;
    }
    if (k->bytes == 0) {
        return 0;
    }
    p = k->first;
    size = get32(p + 4) & 0xFFFFFF;
    put32(p + 4, size);
    fn_8023E1A0(&s->mutex);
    left = k->bytes - size;
    k->bytes = left;
    fn_8023E1C4(&s->mutex);
    if (left > 0) {
        q = p + size;
        tag = k->index << 24;
        while ((get32(q + 4) & 0xFF000000) != tag) {
            if (get32(q) == -1) {
                q = s->start;
            } else {
                size = get32(q + 4) & 0xFFFFFF;
                q += size;
            }
        }
        k->first = q;
    }
    return p;
}

void fn_804136A8(Kind *h, unsigned char *p)
{
    Stream *s;
    Kind *k;
    int mode;

    if (fn_80411B7C(h, &s, &k)) {
        return;
    }
    if (p < s->start || p > s->end - 8) {
        return;
    }
    if (get32(p) == -2) {
        return;
    }
    put32(p, -2);
    fn_80411BFC(s, get32(p + 4));
    fn_8023E1A0(&s->mutex);
    mode = s->mode;
    if (mode == 2) {
        s->mode = 1;
    }
    fn_8023E1C4(&s->mutex);
    if (mode == 2) {
        if (s->below) {
            fn_804124EC(s, s->prio);
        } else {
            fn_804124EC(s, s->prio2);
        }
    }
}

int fn_804137DC(Kind *h)
{
    Stream *s;
    Kind *k;

    if (fn_80411B7C(h, &s, &k)) {
        return 0;
    }
    return k->bytes;
}

int fn_8041381C(Kind *h)
{
    Stream *s;
    Kind *k;

    if (fn_80411B7C(h, &s, &k)) {
        return 0;
    }
    return s->mode;
}

int fn_8041385C(Kind *h)
{
    Stream *s;
    Kind *k;

    if (fn_80411B7C(h, &s, &k)) {
        return 0;
    }
    return s->mode == 0 && k->bytes == 0;
}

int fn_804138B8(Kind *h)
{
    Stream *s;
    Kind *k;

    if (fn_80411B7C(h, &s, &k)) {
        return 0;
    }
    return s->end - s->base;
}
