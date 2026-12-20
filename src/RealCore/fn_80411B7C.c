// RealCore glue: the stream module, handles tagged 'MRTS' (docs/core.md row 24).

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

void fn_8023E178(Mutex *m);
void fn_8023E1A0(Mutex *m);
void fn_8023E1C4(Mutex *m);
long long fn_80241B8C(int id);
void fn_80241C58(int id, void (*cb)(int id, int status, Stream *s));
void fn_80241CDC(int id, int prio);
int fn_80241DD0(const char *path, unsigned int mode, int prio, void *user);
int fn_80241E60(void *f, int prio, void *user);
int fn_80241EC8(void *f, int pos, void *buf, int count, int prio, void *user);
void fn_8024538C(void *dst, const void *src, int n);
void fn_80245AEC(void *p, unsigned int n);
int strcmp(const char *a, const char *b);
char *strcpy(char *d, const char *s);

extern int lbl_8066FB24;

void fn_80412388(Stream *s, int prio);
void fn_804124EC(Stream *s, int prio);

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

int fn_80411B7C(Kind *h, Stream **ps, Kind **ph)
{
    Stream *s;

    if (h == 0) {
        return 1;
    }
    s = h->stream;
    if (s->tag != 0x4D525453) {
        return 1;
    }
    *ph = h;
    *ps = s;
    return 0;
}

int fn_80411BBC(unsigned int start, unsigned int end, unsigned int p)
{
    if (start <= end) {
        return p >= start && p < end;
    }
    return p >= start || p < end;
}

void fn_80411BFC(Stream *s, int n)
{
    int old;
    int level;

    fn_8023E1A0(&s->mutex);
    old = s->level;
    level = old - n;
    s->level = level;
    fn_8023E1C4(&s->mutex);
    if (old >= s->low && level < s->low) {
        s->below = 1;
        if (s->mode == 1) {
            fn_80241CDC(s->file, s->prio);
        }
    }
}

Req *fn_80411C7C(Stream *s)
{
    Req *r = 0;

    fn_8023E1A0(&s->mutex);
    if (s->free) {
        r = s->free;
        s->free = r->next;
        lbl_8066FB24 += 0x100;
        if (lbl_8066FB24 == 0) {
            lbl_8066FB24 = 0x100;
        }
        r->id = ((unsigned char *)r)[3] | lbl_8066FB24;
    }
    fn_8023E1C4(&s->mutex);
    return r;
}

void fn_80411D00(Stream *s, Req *r)
{
    r->state = 1;
    r->next = 0;
    fn_8023E1A0(&s->mutex);
    if (s->tail == 0) {
        r->prev = 0;
        s->head = r;
        s->cur = r;
        s->tail = r;
    } else {
        r->prev = s->tail;
        s->tail->next = r;
        s->tail = r;
    }
    fn_8023E1C4(&s->mutex);
}

Req *fn_80411D7C(Stream *s, int h)
{
    int i = h & 0xFF;
    Req *e;

    if (i >= s->nslots) {
        return 0;
    }
    e = &s->slots[i];
    if (h == e->id) {
        return e->state ? e : 0;
    }
    return 0;
}

void fn_80411DCC(Stream *s, Req *r)
{
    if (r == s->head) {
        s->head = r->next;
    } else {
        r->prev->next = r->next;
    }
    if (r == s->tail) {
        s->tail = r->prev;
    } else {
        r->next->prev = r->prev;
    }
    if (r == s->cur) {
        s->cur = r->next ? r->next : r->prev;
    }
    r->state = 0;
    r->next = s->free;
    s->free = r;
}

int fn_80411E4C(Stream *s, unsigned char *p)
{
    int v = p[3] << 24 | p[2] << 16 | p[1] << 8 | p[0];
    int i;
    Match *m;

    for (i = 0; i < s->nmatches; i++) {
        m = &s->matches[i];
        if ((v & m->mask) == m->value) {
            return m->result;
        }
    }
    return -2;
}

int fn_80411EC0(Stream *s)
{
    unsigned char *p;
    Req *r = s->cur;
    int size;
    int kind;
    int stop;
    int old;
    Kind *k;

    while (s->wr - s->rd > 7) {
        p = s->rd;
        size = get32(p + 4);
        if (size & 0xFF000000) {
            size = 8;
            put32(p, r->marker);
            put32(p + 4, 8);
        }
        if (s->rd + size > s->wr) {
            break;
        }
        if (get32(p) == r->marker) {
            size = ((size + ((unsigned int)s->rd & 0x1F) + 0x1F) & ~0x1F) - ((unsigned int)s->rd & 0x1F);
        }
        kind = fn_80411E4C(s, p);
        if (kind < 0) {
            fn_8023E1A0(&s->mutex);
            stop = r->state == 4;
            if (!stop) {
                put32(p, -2);
                s->rd += size;
            }
            fn_8023E1C4(&s->mutex);
        } else {
            int clear = 0;

            put32(p + 4, size | kind << 24);
            fn_8023E1A0(&s->mutex);
            stop = r->state == 4;
            if (!stop) {
                k = &s->kinds[kind - 1];
                k->bytes += size;
                if (k->bytes == size) {
                    k->first = p;
                }
                old = s->level;
                s->level += size;
                s->rd += size;
                if (old < s->low && s->level >= s->low) {
                    s->below = clear;
                }
            }
            fn_8023E1C4(&s->mutex);
        }
        if (stop) {
            if (get32(p) != r->marker) {
                size = ((size + ((unsigned int)s->rd & 0x1F) + 0x1F) & ~0x1F) - ((unsigned int)s->rd & 0x1F);
                put32(p + 4, size | kind << 24);
            }
            break;
        }
        if (get32(p) == r->marker) {
            return 1;
        }
    }
    return 0;
}

void fn_804121A4(int id, int status, Stream *s)
{
    s->handle = (void *)(int)fn_80241B8C(s->file);
    if (s->handle == 0) {
        s->name[0] = 0;
        s->mode = 0;
        fn_80411DCC(s, s->head);
        if (s->below) {
            fn_80412388(s, s->prio);
        } else {
            fn_80412388(s, s->prio2);
        }
    } else {
        fn_804124EC(s, s->prio);
    }
}

void fn_80412234(int id, int status, Stream *s)
{
    fn_80241B8C(s->file);
    s->file = fn_80241DD0(s->name, 1, s->prio, s);
    if (s->file) {
        fn_80241C58(s->file, fn_804121A4);
    }
}

void fn_80412290(int id, int status, Stream *s)
{
    Req *r = s->cur;
    int n;
    int done;
    int more;

    if (r->type == 1) {
        n = s->chunk;
        done = s->pos + n >= r->offset;
    } else {
        n = fn_80241B8C(s->file);
        done = n < s->chunk;
    }
    s->pos += n;
    s->wr += n;
    more = fn_80411EC0(s);
    if (r->state == 4) {
        fn_80412388(s, s->prio);
    } else if (done || more) {
        fn_8023E1A0(&s->mutex);
        if (r->state != 4) {
            r->state = 3;
        }
        fn_8023E1C4(&s->mutex);
        fn_80412388(s, s->prio);
    } else {
        fn_804124EC(s, s->prio - 1);
    }
}

static inline int next_req(Stream *s)
{
    Req *c = s->cur;

    if (c == 0) {
        return 1;
    }
    if (c->state == 1) {
        return 0;
    }
    if (c->next == 0) {
        return 1;
    }
    s->cur = c->next;
    return 0;
}

void fn_80412388(Stream *s, int prio)
{
    Req *r = 0;
    int idle;

    fn_8023E1A0(&s->mutex);
    idle = next_req(s);
    if (idle) {
        s->mode = 0;
    } else {
        r = s->cur;
        r->start = s->rd;
        r->state = 2;
    }
    fn_8023E1C4(&s->mutex);
    if (idle) {
        return;
    }
    s->wr = s->rd;
    if (r->type == 1) {
        s->pos = 0;
    } else {
        char *src = r->name;
        char *dst = s->name;

        s->pos = r->offset;
        if (strcmp(src, dst)) {
            strcpy(dst, src);
            if (s->handle == 0) {
                s->file = fn_80241DD0(s->name, 1, prio, s);
                if (s->file) {
                    fn_80241C58(s->file, fn_804121A4);
                }
            } else {
                s->file = fn_80241E60(s->handle, prio, s);
                if (s->file) {
                    fn_80241C58(s->file, fn_80412234);
                }
            }
            return;
        }
    }
    fn_804124EC(s, prio);
}

void fn_804124EC(Stream *s, int prio)
{
    unsigned char *p;
    unsigned int v;
    Req *h;
    Req *nx;
    Req *r;
    int n;
    int used;

    while (s->consumed != s->rd) {
        p = s->consumed;
        v = get32(p);
        if (v == -1) {
            s->consumed = s->start;
        } else if (v == -2) {
            s->consumed = p + get32(p + 4);
        } else {
            break;
        }
    }
    fn_8023E1A0(&s->mutex);
    while ((nx = (h = s->head)->next) != 0 && nx->state != 1
           && !fn_80411BBC((unsigned int)s->consumed, (unsigned int)s->wr, (unsigned int)(nx->start - 1))) {
        fn_80411DCC(s, h);
    }
    fn_8023E1C4(&s->mutex);
    if (s->consumed > s->wr) {
        n = s->consumed - s->wr - 0x21;
    } else if ((n = s->end - s->wr - 0x20) >= s->min) {
        goto issue;
    } else {
        used = s->wr - s->rd;
        if (s->cur->type == 1) {
            if (s->consumed - s->start >= used + 1) {
                goto wrap;
            }
            goto full;
        }
        if (s->consumed - s->start - 0x20 < used + 1) {
            goto full;
        }
    wrap:
        if ((used & 0x1F) == 0 || s->cur->type == 1) {
            s->start = s->base;
        } else {
            s->start = s->base - (used % 32 - 0x20);
        }
        fn_8024538C(s->start, s->rd, used);
        p = s->rd;
        put32(p, -1);
        put32(p + 4, 8);
        s->rd = s->start;
        s->wr = s->start + used;
        if (get32(s->consumed) == -1) {
            s->consumed = s->rd;
            n = s->end - s->wr - 0x20;
        } else {
            n = s->consumed - s->wr - 1;
        }
    }
    if (n < s->min) {
    full:
        s->mode = 2;
        return;
    }
issue:
    r = s->cur;
    if (r->type == 1) {
        if (s->pos + n > r->offset) {
            s->chunk = r->offset - s->pos;
        } else {
            s->chunk = n;
        }
        fn_8024538C(s->wr, r->mem, s->chunk);
        r->mem += s->chunk;
        fn_80412290(0, 0, s);
    } else {
        s->chunk = s->min;
        s->file = fn_80241EC8(s->handle, s->pos, s->wr, s->chunk, prio, s);
        if (s->file) {
            fn_80241C58(s->file, fn_80412290);
        }
    }
}

int fn_80412838(int nslots, int nmatches, int nkinds)
{
    return sizeof(Stream) + nslots * sizeof(Req) + nmatches * sizeof(Match) + nkinds * sizeof(Kind) + 0x20;
}

Kind *fn_80412858(int nslots, int nmatches, int nkinds, Stream *s, int size)
{
    int avail = size - fn_80412838(nslots, nmatches, nkinds);
    unsigned char *base;
    Req *r;
    Match *m;
    Kind *k;
    int i;

    if (avail < 0x1800 || nslots < 2 || nslots > 0x100 || (unsigned int)(nmatches - 1) > 15 || nkinds < 1
        || nkinds > nmatches) {
        return 0;
    }
    s->tag = 0x4D525453;
    fn_8023E178(&s->mutex);
    s->nslots = nslots;
    s->slots = (Req *)(s + 1);
    s->nmatches = nmatches;
    s->matches = (Match *)(s->slots + nslots);
    s->nkinds = nkinds;
    s->kinds = (Kind *)(s->matches + nmatches);
    base = (unsigned char *)((unsigned int)(s->kinds + nkinds) & ~0x1F) + 0x20;
    s->base = base;
    s->start = base;
    s->end = (unsigned char *)s + size;
    s->mode = 0;
    s->prio2 = 0x96;
    s->prio = 0x32;
    s->low = 0;
    s->below = 0;
    s->level = 0;
    s->consumed = base;
    s->rd = base;
    s->wr = base;
    s->head = 0;
    s->cur = 0;
    s->tail = 0;
    s->free = s->slots;
    fn_80245AEC(s->name, 0xFF);
    s->handle = 0;
    if (avail < 0x4000) {
        s->min = 0x800;
    } else if (avail < 0x8000) {
        s->min = 0x1000;
    } else if (avail < 0x10000) {
        s->min = 0x2000;
    } else if (avail < 0x20000) {
        s->min = 0x4000;
    } else {
        s->min = 0x8000;
    }
    for (i = 0; i < nslots; i++) {
        r = &s->slots[i];
        r->id = i;
        r->state = 0;
        r->next = &s->slots[i + 1];
    }
    s->slots[nslots - 1].next = 0;
    for (i = 0; i < nmatches; i++) {
        m = &s->matches[i];
        m->mask = 0;
        m->value = 0;
        m->result = 1;
    }
    for (i = 0; i < nkinds; i++) {
        k = &s->kinds[i];
        k->stream = s;
        k->index = i + 1;
        k->bytes = 0;
    }
    return s->kinds;
}
