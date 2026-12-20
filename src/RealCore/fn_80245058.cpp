// RealCore host device ("hd:") over SN's host-I/O stubs (docs/core.md row 23).

struct HostBase {
    char name[0x10];
    const void *vptr;
};

extern "C" {

int strncmp(const char *a, const char *b, unsigned int n);
void __builtin_delete(void *p);

void fn_8016AAD0(void);
int fn_8016AAD8(const char *path, int mode);
int fn_8016AAE0(const char *path, int flags, int mode);
int fn_8016AAE8(int fd);
int fn_8016AAF0(int fd, char *buf, int size);
int fn_8016AAF8(int fd, const char *buf, int size);
int fn_8016AB00(int fd, int off, int whence);

void fn_802407A8(void *self, const char *name);

extern const char lbl_804A3C78[]; // "hd:"
extern const char lbl_804A3C80[];
extern const char lbl_804F6888[];

HostBase lbl_80635A40;

int fn_80245058(HostBase *self)
{
    fn_8016AAD0();
    return 1;
}

int fn_8024507C(HostBase *self, const char *path, int mode, void **root)
{
    int fd = -1;

    if (strncmp(path, lbl_804A3C78, 3) == 0) {
        path += 3;
    }
    path++;
    switch (mode & 7) {
    case 0:
        fd = fn_8016AAE0(path, 2, 0);
        break;
    case 1:
        fd = fn_8016AAE0(path, 0, 0);
        break;
    case 6:
        fd = fn_8016AAD8(path, 0);
        break;
    }
    return fd;
}

void fn_80245134(HostBase *self, int fd)
{
    fn_8016AAE8(fd);
}

int fn_80245158(HostBase *self, int fd, char *buf, int size)
{
    return fn_8016AAF0(fd, buf, size);
}

int fn_80245184(HostBase *self, int fd, const char *buf, int size)
{
    return fn_8016AAF8(fd, buf, size);
}

long long fn_802451B0(HostBase *self, int fd, long long off, int whence)
{
    int w = 0;

    switch (whence) {
    case 0:
        w = 0;
        break;
    case 1:
        w = 1;
        break;
    case 2:
        w = 2;
        break;
    }
    return fn_8016AB00(fd, off, w);
}

long long fn_8024520C(HostBase *self, int fd)
{
    int cur = fn_8016AB00(fd, 0, 1);
    int end = fn_8016AB00(fd, 0, 2);

    fn_8016AB00(fd, cur, 0);
    return end;
}

void fn_8024527C(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            HostBase *p = &lbl_80635A40;
            fn_802407A8(p, lbl_804A3C78);
            p->vptr = lbl_804A3C80;
        } else {
            HostBase *p = &lbl_80635A40;
            p->vptr = lbl_804A3C80;
            p->vptr = lbl_804F6888;
        }
    }
}

void fn_802452F0(HostBase *self, int inChrg)
{
    self->vptr = lbl_804A3C80;
    self->vptr = lbl_804F6888;
    if (inChrg & 1) {
        __builtin_delete(self);
    }
}

void fn_80245324(HostBase *self)
{
}

long long fn_80245328(HostBase *self, int fd)
{
    return 0;
}

void fn_80245334(void)
{
    fn_8024527C(1, 65535);
}

void fn_80245360(void)
{
    fn_8024527C(0, 65535);
}

extern void (*const lbl_80482704)(void);
extern void (*const lbl_804828C8)(void);
void (*const lbl_80482704)(void) __attribute__((section(".ctors"))) = fn_80245334;
void (*const lbl_804828C8)(void) __attribute__((section(".dtors"))) = fn_80245360;
}
