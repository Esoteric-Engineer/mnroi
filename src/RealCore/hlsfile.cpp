// RealCore hlsfile.cpp: blocking wrappers over the file system's requests (docs/core.md row 23).
// .rodata 0x804A3B88-0x804A3BD8 comes from hls_header_name alone.

struct File;
struct Dev;

struct Job {
    const char *path;
    char *buf;
    int count;
    int whole;
    int arg;
};

extern "C" {

int fn_80241AAC(int id);
long long fn_80241B8C(int id);
int fn_80241D54(const char *path, int kind, void *user);
int fn_80241DD0(const char *path, unsigned int mode, int kind, void *user);
int fn_80241E60(File *f, int kind, void *user);
int fn_80241F70(File *f, long long off, char *buf, long long count, int kind, void *user);
int fn_80242010(File *f, int size, char *buf, int count, int kind, void *user);
int fn_802420A8(File *f, int kind, void *user);
int fn_80242110(int (*func)(int, Job *), Dev *d, int a, Job *b);
Dev *fn_802422AC(const char *path);

int fn_80244404(const char *path, unsigned int mode, int kind);
int fn_80244444(File *f, int off, char *buf, int count, int kind);
int fn_802444E8(File *f, int kind);
int fn_80244538(File *f, int kind);
int fn_80244578(const char *path, int kind);

inline const char *hls_header_name(int i)
{
    return i ? "C:/packages/realcore/6.27.00/source/file/cmn/hlsfile.cpp" : "BigFile Header (%s)";
}

int fn_80244258(const char *path)
{
    return fn_80244578(path, 100);
}

int fn_8024427C(int kind, Job *j)
{
    File *f = (File *)fn_80244404(j->path, 1, kind);

    if (f) {
        int k = kind - 1;
        int size = fn_80244538(f, k);
        fn_802444E8(f, k);
        return size;
    }
    return 0;
}

int fn_802442E8(const char *path)
{
    Job j;

    j.whole = 1;
    j.path = path;
    return fn_80242110(fn_8024427C, fn_802422AC(path), 100, &j);
}

int fn_80244330(int kind, Job *j)
{
    int n = j->count;
    File *f = (File *)fn_80244404(j->path, 1, kind);

    if (f) {
        int k = kind - 1;
        n = fn_80244444(f, 0, j->buf, n, k);
        fn_802444E8(f, k);
        return n;
    }
    return 0;
}

int fn_802443B0(const char *path, char *buf, int count, int arg)
{
    Job j;

    j.path = path;
    j.buf = buf;
    j.count = count;
    j.whole = 0;
    j.arg = arg;
    return fn_80242110(fn_80244330, fn_802422AC(path), 100, &j);
}

int fn_80244404(const char *path, unsigned int mode, int kind)
{
    int id = fn_80241DD0(path, mode, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id);
}

int fn_80244444(File *f, int off, char *buf, int count, int kind)
{
    int id = fn_80241F70(f, off, buf, count, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id);
}

int fn_802444A8(File *f, int size, char *buf, int count, int kind)
{
    int id = fn_80242010(f, size, buf, count, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id);
}

int fn_802444E8(File *f, int kind)
{
    int id = fn_80241E60(f, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id) != 0;
}

int fn_80244538(File *f, int kind)
{
    int id = fn_802420A8(f, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id);
}

int fn_80244578(const char *path, int kind)
{
    int id = fn_80241D54(path, kind, 0);

    fn_80241AAC(id);
    return fn_80241B8C(id) != 0;
}
}
