// RealCore glue: the stream module from fn_8041301C, after fn_80412E7C (docs/core.md row 24).
// rd, head and cur are plain fields in fn_80411B7C.c, which doesn't match with them volatile.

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
    unsigned char *volatile rd; // volatile, like head and cur, for fn_804132E0's re-reads only
    unsigned char *wr;
    Req *volatile head; // +0x68
    Req *volatile cur;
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
int fn_80411BBC(unsigned int start, unsigned int end, unsigned int p);
void fn_80411BFC(Stream *s, int n);
Req *fn_80411D7C(Stream *s, int h);
void fn_80411DCC(Stream *s, Req *r);
void fn_8023E1A0(Mutex *m);
void fn_8023E1C4(Mutex *m);
unsigned char *fn_80413528(Kind *k);
void fn_804136A8(Kind *k, unsigned char *p);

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

void fn_8041301C(Kind *h, int id)
{
    Stream *s;
    Kind *k;
    Req *r;
    Req *nx;
    unsigned char *consumed = 0;
    unsigned char *from = 0;
    unsigned char *to = 0;
    unsigned int size;
    unsigned char *p;
    unsigned int v;
    unsigned int tag;
    int done;
    int i;

    if (fn_80411B7C(h, &s, &k)) {
        return;
    }
    fn_8023E1A0(&s->mutex);
    r = fn_80411D7C(s, id);
    if (r == 0 || r->state == 4) {
        done = 1;
    } else if (r->state == 1) {
        fn_80411DCC(s, r);
        done = 1;
    } else {
        r->state = 4;
        consumed = s->consumed;
        if (r == s->head) {
            from = consumed;
        } else {
            from = r->start;
        }
        nx = r->next;
        if (nx == 0 || nx->state == 1) {
            to = s->rd;
        } else {
            to = nx->start;
        }
        done = 0;
    }
    fn_8023E1C4(&s->mutex);
    if (done) {
        return;
    }
    for (i = 0; i < s->nkinds; i++) {
        k = &s->kinds[i];
        if (k->bytes <= 0) {
            continue;
        }
        if (fn_80411BBC((unsigned int)consumed, (unsigned int)from, (unsigned int)k->first)) {
            p = from;
            tag = k->index << 24;
            while (p != to) {
                if (get32(p) == -1) {
                    p = s->start;
                } else {
                    v = get32(p + 4);
                    size = v & 0xFFFFFF;
                    if ((v & 0xFF000000) == tag) {
                        fn_8023E1A0(&s->mutex);
                        k->bytes -= size;
                        fn_8023E1C4(&s->mutex);
                        fn_80411BFC(s, size);
                        put32(p, -2);
                        put32(p + 4, size);
                    }
                    p += size;
                }
            }
        } else if (fn_80411BBC((unsigned int)from, (unsigned int)to, (unsigned int)k->first)) {
            do {
                p = fn_80413528(k);
                fn_804136A8(k, p);
            } while (k->bytes > 0 && fn_80411BBC((unsigned int)from, (unsigned int)to, (unsigned int)k->first));
        }
    }
}

// Flush: finish the pending requests, drop the queue and mark every unread chunk consumed.
void fn_804132E0(Kind *h)
{
    unsigned int size = 0;
    Stream *s;
    Kind *k;
    Req *r;
    unsigned char *p;
    int i;
    int pad;

    if (fn_80411B7C(h, &s, &k)) {
        return;
    }
    r = s->tail;
    if (r == 0) {
        return;
    }
    while (r->state == 1 || r->state == 2) {
        fn_8041301C(h, r->id);
        r = s->tail;
    }
    while (s->head != s->cur) {
        fn_80411DCC(s, s->head);
    }
    s->cur->state = 4;
    for (i = 0; i < s->nkinds; i++) {
        s->kinds[i].bytes = 0;
    }
    fn_80411BFC(s, s->level);
    p = s->consumed;
    while (p != s->rd) {
        if (get32(p) == -1) {
            p = s->start;
        } else {
            size = get32(p + 4) & 0xFFFFFF;
            put32(p, -2);
            put32(p + 4, size);
            p += size;
        }
    }
    if (s->mode == 2) {
        if (p == s->start) {
            s->start = s->rd = s->base;
        } else {
            pad = 0x20 - ((int)s->rd & 0x1F);
            if (pad == 0x20) {
                pad = 0;
            }
            p = s->rd - size;
            size += pad;
            put32(p + 4, size);
            s->rd += pad;
        }
        s->mode = 0;
    }
}
