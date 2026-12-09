// Tuning init (loads Misc/defaults.ndb, the NVB registry, GLOBALS) and the class lookup fn_801B2F6C; docs/characters.md section 4.

#define SWAP32(x) (((unsigned)(x) >> 24) | (((unsigned)(x) >> 8) & 0xFF00) | (((x) & 0xFF00) << 8) | ((x) << 24))

struct NdbField
{
    int type;                // +0x0
    char pad[0x1C];
    unsigned int *data;      // +0x20
};

struct NdbClass
{
    char pad[0x40];
    int nfields; // +0x40
    char pad2[8];
    int fileSize; // +0x4C
};

extern "C" {
extern char lbl_8049E4E8[]; // "defaults.ndb"
extern char lbl_8049E4F8[]; // "rb"
extern char lbl_8049E4FC[]; // "externals"
extern char lbl_8049E508[]; // "GLOBALS"
extern char lbl_8049E510[]; // "Globals"
extern char lbl_80593CF0[]; // pool
extern int lbl_8066C6CC;
extern void *lbl_8066C6D0;  // the NVB registry
extern void *lbl_8066C6C8;  // the GLOBALS record
extern void *stdFile_OpenByType(char *name, char *mode, int flags);
extern void fn_801A953C(void *file);
extern int stdFile_Read(void *dst, int size, int nclasses, void *file);
extern void stdFile_Close(void *file);
extern void fn_801B3168(void *pool, int size);
extern unsigned int *fn_801B31E4(void *pool, int size);
extern void fn_801B33EC(NdbClass *cls, char *name, int a, int b);
extern NdbField *fn_801B346C(NdbClass *cls, int idx);
extern void fn_801B2674(NdbClass *cls);
extern void ByteSwap32x4(unsigned int *elem);
extern void fn_801B3C4C(void);
extern void *Hashtable_Create(int size, char *tag);
extern void *fn_801B301C(char *a, char *b);
extern char *lbl_80593C70[]; // class table, lbl_8066C6CC entries
extern int strcmp(const char *a, const char *b);
}

extern "C" int fn_801B26DC(void)
{
    void *file;
    int magic;
    int version;
    int fileSize;
    int nclasses;
    int i;
    char name[0x40];
    int a;
    int b;
    NdbClass *cls;
    int j;
    NdbField *fld;
    int size;

    lbl_8066C6CC = 0;
    file = stdFile_OpenByType(lbl_8049E4E8, lbl_8049E4F8, 9);
    if (file == 0) {
        return 0;
    }
    fn_801A953C(file);
    stdFile_Read(&magic, 1, 4, file);
    magic = SWAP32(magic);
    stdFile_Read(&version, 1, 4, file);
    version = SWAP32(version);
    if (version != 0x10001) {
    }
    stdFile_Read(&fileSize, 1, 4, file);
    fileSize = SWAP32(fileSize);
    stdFile_Read(&nclasses, 1, 4, file);
    nclasses = SWAP32(nclasses);
    fn_801B3168(lbl_80593CF0, fileSize * 2 * nclasses);
    for (i = 0; i < nclasses; i++) {
        stdFile_Read(name, 1, 0x40, file);
        stdFile_Read(&a, 1, 4, file);
        a = SWAP32(a);
        stdFile_Read(&b, 1, 4, file);
        b = SWAP32(b);
        cls = (NdbClass *)fn_801B31E4(lbl_80593CF0, 0x50);
        fn_801B33EC(cls, name, a, b);
        cls->fileSize = fileSize;
        for (j = 0; j < cls->nfields; j++) {
            fld = fn_801B346C(cls, j);
            stdFile_Read(fld, 1, 4, file);
            fld->type = SWAP32(fld->type);
            switch (fld->type) {
            case -0x2775:
                stdFile_Read(&size, 1, 4, file);
                size = SWAP32(size);
                fld->data = fn_801B31E4(lbl_80593CF0, size);
                stdFile_Read(fld->data, 1, size, file);
                *fld->data = SWAP32(*fld->data);
                break;
            case -0x2776:
                stdFile_Read(&size, 1, 4, file);
                size = SWAP32(size);
                fld->data = fn_801B31E4(lbl_80593CF0, size);
                stdFile_Read(fld->data, 1, size, file);
                *fld->data = SWAP32(*fld->data);
                break;
            case -0x277C:
            case -0x277B:
            case -0x2777:
                stdFile_Read(&size, 1, 4, file);
                size = SWAP32(size);
                fld->data = fn_801B31E4(lbl_80593CF0, size);
                stdFile_Read(fld->data, 1, size, file);
                break;
            case -0x2778:
                fld->data = fn_801B31E4(lbl_80593CF0, 4);
                stdFile_Read(fld->data, 1, 4, file);
                *fld->data = SWAP32(*fld->data);
                break;
            case -0x2779:
                fld->data = fn_801B31E4(lbl_80593CF0, 0x10);
                stdFile_Read(fld->data, 1, 0x10, file);
                ByteSwap32x4(fld->data);
                break;
            case -0x277A:
                stdFile_Read(&size, 1, 4, file);
                size = SWAP32(size);
                fld->data = fn_801B31E4(lbl_80593CF0, size);
                stdFile_Read(fld->data, 1, size, file);
                *fld->data = SWAP32(*fld->data);
                break;
            default:
                break;
            }
        }
        fn_801B2674(cls);
    }
    stdFile_Close(file);
    lbl_8066C6D0 = Hashtable_Create(0x20, lbl_8049E4FC);
    fn_801B3C4C();
    lbl_8066C6C8 = fn_801B301C(lbl_8049E508, lbl_8049E510);
    return 1;
}

extern "C" char *fn_801B2F6C(char *name)
{
    char *found = 0;
    int i;
    char *cur;
    for (i = 0; i < lbl_8066C6CC; i++) {
        cur = lbl_80593C70[i];
        if (strcmp(name, cur) == 0) {
            found = cur;
            break;
        }
    }
    return found;
}
