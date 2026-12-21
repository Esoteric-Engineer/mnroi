// C helpers: copies, fills, a CRC-16 and the reader for the localization files loc/*.loc (docs/core.md row 25).

static inline int LE16(const unsigned char *p) {
    return (p[1] << 8) | p[0];
}

static inline int LE32(const unsigned char *p) {
    return (p[3] << 24) | (p[2] << 16) | (p[1] << 8) | p[0];
}

typedef struct {
    char magic[4]; // "LOCH"
    unsigned char index[4];
    unsigned char flags; // 1: strings are looked up by id
    char pad[3];
    unsigned char numLanguages[2];
    unsigned char language[2];
    unsigned char languages[1][4]; // +0x10
} LocHeader;

typedef struct {
    char magic[4]; // "LOCI"
    unsigned char size[4];
    unsigned char count[4];
    char pad[4];
    unsigned char entries[1][4]; // +0x10, u16 {id, string}, sorted by id
} LocIndex;

typedef struct {
    char magic[4]; // "LOCL"
    unsigned char size[4];
    char pad[4];
    unsigned char count[4];
    unsigned char strings[1][4]; // +0x10
} LocLanguage;

extern unsigned int lbl_804D8128[256];

extern void *bsearch(const void *key, const void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

// fn_8024538C
void fn_8024538C(unsigned char *dst, const unsigned char *src, int n) {
    int diff = src - dst;

    if (n == 0 || diff == 0) {
        return;
    }
    if (diff & 1) {
        while (n > 3) {
            unsigned char a = src[0];
            unsigned char b = src[1];
            unsigned char c = src[2];
            unsigned char d = src[3];

            dst[0] = a;
            dst[1] = b;
            dst[2] = c;
            dst[3] = d;
            src += 4;
            dst += 4;
            n -= 4;
        }
        while (n > 0) {
            *dst++ = *src++;
            n--;
        }
    } else if (diff & 2) {
        const short *s = (const short *)src;
        short *t = (short *)dst;

        if (((int)src & 1) && n > 0) {
            *dst = *src;
            t = (short *)(dst + 1);
            s = (const short *)(src + 1);
            n--;
        }
        while (n > 7) {
            short a = s[0];
            short b = s[1];
            short c = s[2];
            short d = s[3];

            t[0] = a;
            t[1] = b;
            t[2] = c;
            t[3] = d;
            s += 4;
            t += 4;
            n -= 8;
        }
        while (n > 1) {
            *t++ = *s++;
            n -= 2;
        }
        if (n > 0) {
            *(unsigned char *)t = *(const unsigned char *)s;
        }
    } else {
        if (((int)src & 1) && n > 0) {
            *dst++ = *src++;
            n--;
        }
        if (((int)src & 2) && n > 1) {
            *(short *)dst = *(const short *)src;
            src += 2;
            dst += 2;
            n -= 2;
        }
        while (n > 15) {
            int a = ((const int *)src)[0];
            int b = ((const int *)src)[1];
            int c = ((const int *)src)[2];
            int d = ((const int *)src)[3];

            ((int *)dst)[0] = a;
            ((int *)dst)[1] = b;
            ((int *)dst)[2] = c;
            ((int *)dst)[3] = d;
            src += 16;
            dst += 16;
            n -= 16;
        }
        while (n > 3) {
            *(int *)dst = *(const int *)src;
            src += 4;
            dst += 4;
            n -= 4;
        }
        if (n > 1) {
            *(short *)dst = *(const short *)src;
            src += 2;
            dst += 2;
            n -= 2;
        }
        if (n > 0) {
            *dst = *src;
        }
    }
}

// fn_80245584
void fn_80245584(unsigned char *p, unsigned int value, int n) {
    if (n > 0 && ((int)p & 1)) {
        *p = value;
        p += 1;
        n -= 1;
    }
    if (n > 1 && ((int)p & 2)) {
        *(unsigned short *)p = value;
        p += 2;
        n -= 2;
    }
    if (n > 3 && ((int)p & 4)) {
        *(unsigned int *)p = value;
        p += 4;
        n -= 4;
    }
    if (n > 7 && ((int)p & 8)) {
        ((unsigned int *)p)[0] = value;
        ((unsigned int *)p)[1] = value;
        p += 8;
        n -= 8;
    }
    if (n > 15 && ((int)p & 16)) {
        ((unsigned int *)p)[0] = value;
        ((unsigned int *)p)[1] = value;
        ((unsigned int *)p)[2] = value;
        ((unsigned int *)p)[3] = value;
        p += 16;
        n -= 16;
    }
    while (n > 31) {
        ((unsigned int *)p)[0] = value;
        ((unsigned int *)p)[1] = value;
        ((unsigned int *)p)[2] = value;
        ((unsigned int *)p)[3] = value;
        ((unsigned int *)p)[4] = value;
        ((unsigned int *)p)[5] = value;
        ((unsigned int *)p)[6] = value;
        ((unsigned int *)p)[7] = value;
        p += 32;
        n -= 32;
    }
    if (n > 15) {
        ((unsigned int *)p)[0] = value;
        ((unsigned int *)p)[1] = value;
        ((unsigned int *)p)[2] = value;
        ((unsigned int *)p)[3] = value;
        p += 16;
        n -= 16;
    }
    if (n > 7) {
        ((unsigned int *)p)[0] = value;
        ((unsigned int *)p)[1] = value;
        p += 8;
        n -= 8;
    }
    if (n > 3) {
        *(unsigned int *)p = value;
        p += 4;
        n -= 4;
    }
    if (n > 1) {
        *(unsigned short *)p = value;
        p += 2;
        n -= 2;
    }
    if (n > 0) {
        *p = value;
    }
}

// fn_802456C8
unsigned short fn_802456C8(const unsigned char *p, int n, unsigned int crc) {
    const unsigned char *end = p + n;

    while (p < end) {
        crc = lbl_804D8128[(*p++ ^ crc) & 0xFF] ^ (crc >> 8);
    }
    return crc;
}

// fn_80245708
int fn_80245708(LocHeader *loc, int what) {
    LocLanguage *lang;
    int value;

    switch (what) {
    case 0:
        value = LE16(loc->language);
        break;
    case 1:
        value = LE16(loc->numLanguages);
        break;
    case 2:
        lang = (LocLanguage *)((char *)loc + LE32(loc->languages[LE16(loc->language)]));
        value = LE32(lang->count);
        break;
    case 3:
        value = loc->flags & 1;
        break;
    default:
        value = 0;
        break;
    }
    return value;
}

// fn_802457E0
void fn_802457E0(LocHeader *loc, int what, int value) {
    switch (what) {
    case 0:
        loc->language[0] = value;
        loc->language[1] = (unsigned int)value >> 8;
        break;
    }
}

// fn_802457F8
int fn_802457F8(const void *key, const void *entry) {
    return *(const unsigned short *)key - LE16((const unsigned char *)entry);
}

// fn_80245814
int fn_80245814(unsigned short id, LocIndex *index) {
    unsigned char *entry = bsearch(&id, index->entries, LE32(index->count), 4, fn_802457F8);

    int string;

    if (entry != 0) {
        entry += 2;
        string = LE16(entry);
    } else {
        string = -1;
    }
    return string;
}

// fn_8024589C
void *fn_8024589C(LocHeader *loc, int id) {
    LocLanguage *lang;

    if (fn_80245708(loc, 3)) {
        id = fn_80245814(id, (LocIndex *)((char *)loc + LE32(loc->index)));
    }
    lang = (LocLanguage *)((char *)loc + LE32(loc->languages[LE16(loc->language)]));
    return id >= 0 && id < LE32(lang->count) ? (char *)lang + LE32(lang->strings[id]) : 0;
}

// fn_802459D8
void fn_802459D8(LocHeader *loc, int toNative) {
    int i;
    int j;

    if (toNative) {
        int numLanguages = LE16(loc->numLanguages);

        for (i = 0; i < numLanguages; i++) {
            LocLanguage *lang = (LocLanguage *)((char *)loc + LE32(loc->languages[i]));
            int count = LE32(lang->count);

            for (j = 0; j < count; j++) {
                unsigned short *s = (unsigned short *)((char *)lang + LE32(lang->strings[j]));

                while (*s != 0) {
                    *s = LE16((unsigned char *)s);
                    s++;
                }
            }
        }
    }
}

// fn_80245AEC
void fn_80245AEC(void *p, int n) {
    fn_80245584(p, 0, n);
}

// fn_80245B14
void fn_80245B14(unsigned char *dst, const unsigned char *src, int n) {
    if (dst <= src || dst >= src + n) {
        fn_8024538C(dst, src, n);
    } else {
        dst += n;
        src += n;
        while (n-- != 0) {
            *--dst = *--src;
        }
    }
}
