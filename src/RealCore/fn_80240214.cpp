// RealCore in-memory BIG reader: name compare, header type and directory lookup (docs/core.md row 23).

extern "C" {

extern const char _ctype_[];
unsigned long strlen(const char *s);

static inline int lower(int c)
{
    return ((_ctype_ + 1)[c] & 1) ? c + 0x20 : c;
}

int fn_80240214(const char *a, const char *b)
{
    int d = lower(*a) - lower(*b);
    while (d == 0 && *a != 0)
    {
        a++;
        b++;
        d = lower(*a) - lower(*b);
    }
    return d;
}

int fn_802402B0(const char *big)
{
    int type = 0;
    if (*(const unsigned short *)big == 0xC0FB)
        type = 1;
    else
    {
        int magic = *(const int *)big;
        if (magic == 0x42494746)
            type = 2;
        else if ((magic & 0xFFFFFF00) == 0x42494700)
            type = 3;
        else if ((magic & 0xFFFFFF00) == 0x53687000)
            type = 2;
    }
    return type;
}

int fn_8024031C(const char *big)
{
    int size = 0;
    switch (fn_802402B0(big))
    {
    case 1:
        size = *(const unsigned short *)(big + 2) + 4;
        break;
    case 2:
    case 3:
        size = *(const int *)(big + 0xC);
        break;
    }
    return size;
}

static inline int isDigit(unsigned char c)
{
    return c >= '0' && c <= '9';
}

int fn_80240374(const char *big, int *version, int *stamp)
{
    int size = 0;
    const char *end = big + fn_8024031C(big);
    const char *t = end - 8;
    if ((((unsigned char)t[0] >= 'A' && (unsigned char)t[0] <= 'Z') ||
         ((unsigned char)t[0] >= 'a' && (unsigned char)t[0] <= 'z')) &&
         isDigit(t[1]) && isDigit(t[2]) && isDigit(t[3]))
    {
        size = 8;
        if (version != 0)
            *version = (t[1] - '0') * 100 + (t[2] - '0') * 10 + (t[3] - '0');
        if (stamp != 0)
            *stamp = *(const int *)(end - 4);
    }
    return size;
}

static inline unsigned long long readBE(const char *p, int n)
{
    unsigned long long v = 0;
    for (int i = 0; i < n; i++)
    {
        v <<= 8;
        v |= *(const unsigned char *)(p + i);
    }
    return v;
}

static inline unsigned int readSize(const char *p, int n)
{
    if (n == 1)
        return *(const unsigned char *)p;
    if (n == 2)
        return *(const unsigned short *)p;
    if (n == 3)
        return *(const unsigned int *)p >> 8;
    if (n == 4)
        return *(const unsigned int *)p;
    return 0;
}

const char *fn_8024044C(const char *big, const char *name, int index, unsigned int *offset, unsigned int *size)
{
    int trailer = fn_80240374(big, 0, 0);
    int i = 0;
    const char *p = big + 0x10;
    int offLen = 4;
    int sizeLen = 4;
    const char *end = big + fn_8024031C(big) - trailer;

    switch (fn_802402B0(big))
    {
    case 3:
        offLen = big[3] - '0';
        sizeLen = offLen;
        if (sizeLen > 4)
            sizeLen = 4;
        break;
    case 1:
        p = big + 6;
        offLen = 3;
        sizeLen = 3;
        break;
    case 2:
        break;
    }

    if (name != 0)
    {
        while (p < end)
        {
            const char *entry = p + offLen + sizeLen;
            if (fn_80240214(entry, name) == 0)
            {
                if (offset != 0)
                    *offset = readBE(p, offLen);
                if (size != 0)
                    *size = readSize(p + offLen, sizeLen);
                return entry;
            }
            p = entry + strlen(entry) + 1;
        }
    }
    else
    {
        while (p < end)
        {
            const char *entry = p + offLen + sizeLen;
            if (i == index)
            {
                if (offset != 0)
                    *offset = readBE(p, offLen);
                if (size != 0)
                    *size = readSize(p + offLen, sizeLen);
                return entry;
            }
            i++;
            p = entry + strlen(entry) + 1;
        }
    }

    if (offset != 0)
        *offset = 0;
    if (size != 0)
        *size = 0;
    return 0;
}

unsigned int fn_80240728(const char *big, const char *name)
{
    unsigned int offset = 0;
    if (name != 0)
        fn_8024044C(big, name, 0, &offset, 0);
    return offset;
}

const char *fn_80240768(const char *big, const char *name)
{
    const char *data = 0;
    unsigned int offset = fn_80240728(big, name);
    if (offset != 0)
        data = big + offset;
    return data;
}

}
