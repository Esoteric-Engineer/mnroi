// RealCore's file-system config: its get and set, and a static object (docs/core.md row 23).

struct Sink;

struct Config {
    int size;
    Sink *sink;
    int nFiles;
    int nReqs;
    int nMounts;
    int strSize;
    int nDevs;
    int stackSize;
    int pad20[2];
    unsigned int chunk;
    int f2C;
    int dvd;
    int f34;
};

struct Settings {
    int f0;
    int f4;
    int f8;
};

extern "C" {

void fn_80245AEC(void *p, unsigned int n);
void fn_8024538C(void *dst, const void *src, unsigned int n);

Config lbl_804D80F0 = {0x38, 0, 8, 0x80, 2, 0x400, 4, 0x1000, {0, 0}, 0x8000, 0x80, 1, 0};
Settings lbl_8062D8D4;

int fn_8024337C(Config *out)
{
    int n = out->size;
    if (n > 0x38) {
        fn_80245AEC(out, n);
    }
    fn_8024538C(out, &lbl_804D80F0, n);
    return 1;
}

int fn_802433D0(Config *in)
{
    if (in->size < 0x38) {
        fn_80245AEC(&lbl_804D80F0, 0x38);
    }
    fn_8024538C(&lbl_804D80F0, in, in->size);
    lbl_8062D8D4.f4 = in->f2C;
    return 1;
}

void fn_80243438(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            Settings *p = &lbl_8062D8D4;
            p->f0 = 2;
            p->f4 = 0x80;
            p->f8 = 0;
        }
    }
}

void fn_80243474(void)
{
    fn_80243438(1, 65535);
}

extern void (*const lbl_804826F8)(void);
void (*const lbl_804826F8)(void) __attribute__((section(".ctors"))) = fn_80243474;
}
