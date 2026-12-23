// The physics core: the Havok worlds and their stepping (docs/physics.md rows 6-12).

inline int sn_return_decl(int a) { return a; }

class Vector
{
public:
    float x, y, z, w;
    Vector();
} __attribute__((aligned(8)));

struct Ent;
struct Controller;
struct World;
struct Filter;
struct Body;

class MemorySystem
{
public:
    int f0;
    MemorySystem() __asm__("fn_8043DEE4");
};

class Memory
{
public:
    char d[0x340];
    Memory() __asm__("fn_80076568");
};

class ThreadMemory
{
public:
    char d[0x3C];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void SetStack(char *stack, int size); // +0x38
};

extern char lbl_80593BE8[]; // the game clock
extern int lbl_8066C660 __attribute__((section(".sbss")));
extern int lbl_8066D568 __attribute__((section(".sbss")));
extern float lbl_8066B830 __attribute__((section(".sdata")));
extern World *lbl_8066B834 __attribute__((section(".sdata")));
extern MemorySystem *lbl_8066B838 __attribute__((section(".sdata")));
extern Filter *lbl_8066B83C __attribute__((section(".sdata")));
extern World *lbl_8066B840 __attribute__((section(".sdata")));
extern Filter *lbl_8066B844 __attribute__((section(".sdata")));
extern float lbl_8066B848 __attribute__((section(".sdata")));
extern float lbl_8066B84C __attribute__((section(".sdata")));
extern int lbl_8066B854 __attribute__((section(".sdata")));
extern int lbl_8066B860 __attribute__((section(".sdata")));
extern int lbl_8066B864 __attribute__((section(".sdata")));
extern char *lbl_8066B868 __attribute__((section(".sdata")));

extern "C" {
typedef void ErrorCallback(const char *msg, void *arg);

char *strncpy(char *dst, const char *src, unsigned long n);
void *Mem_AllocVM(int size, const char *name, int line);
float Clock_GetGameDelta(void *clock);
float Clock_GetRealDelta(void *clock);
float Vector_Dot(void *a, void *b);
Controller *Actor_GetController(Ent *e);
int Controller_IsHolding(Controller *c);
int fn_800CE67C(Controller *c, float height, void *dir);
Body *fn_800B24AC(Ent *e);
void *fn_800B1750(Ent *e);

int fn_8003FD60(int a, int b);
int fn_8004B940(Ent *e, void *dir, float *height, float a, float b, float c, float d);
void fn_8006C4C4();
int fn_8006E100();
int fn_8006E250();
int fn_8006E334(World *world, Filter **filter);
void fn_800764BC();
void fn_80077380();
void fn_800773CC();
void fn_802E152C(Memory *memory, ErrorCallback *f, void *arg);
void fn_802E1708();
ThreadMemory *fn_802E29A8();
void *fn_80318EB4(Body *b);
void fn_80327EC4(World *world, float dt);
int fn_80433EE0(int *flag);
void fn_80434BA4(void *dst, void *src);
void fn_8043B878(void *object);

int fn_80061678()
{
    if (lbl_8066B860)
        return 0;
    lbl_8066B860 = 1;
    fn_80077380();
    lbl_8066B838 = new MemorySystem;
    lbl_8066B868 = (char *)Mem_AllocVM(0x40000, "Havok:Stack", 0x11A);
    return 1;
}

int fn_80061700()
{
    return lbl_8066B864;
}

void fn_80061728(const char *msg, void *arg)
{
    char buf[0x80];
    strncpy(buf, msg, 0x80);
    buf[0x7F] = 0;
}

void fn_80061778()
{
    fn_800764BC();
}

int fn_800617A8()
{
    lbl_8066C660 = 1;
    fn_802E152C(new Memory, fn_80061728, 0);
    lbl_8066C660 = 0;
    fn_802E29A8()->SetStack(lbl_8066B868, 0x40000);
    return 1;
}

int fn_8006185C(int a)
{
    lbl_8066B864 = 1;
    if (fn_80433EE0(&lbl_8066D568))
        return 1;
    if (!fn_8006E100())
        return 0;
    if (!fn_8006E334(lbl_8066B834, &lbl_8066B83C))
        return 0;
    if (!fn_8006E250())
        return 0;
    if (!fn_8006E334(lbl_8066B840, &lbl_8066B844))
        return 0;
    lbl_8066B848 = 0.0f;
    lbl_8066B84C = 0.0f;
    return 1;
}

void fn_80061940()
{
    fn_8006C4C4();
    fn_8043B878(lbl_8066B834);
    lbl_8066B834 = 0;
    fn_8043B878(lbl_8066B83C);
    lbl_8066B83C = 0;
    fn_8043B878(lbl_8066B840);
    lbl_8066B840 = 0;
    fn_8043B878(lbl_8066B844);
    lbl_8066B844 = 0;
    fn_800773CC();
    fn_802E1708();
    lbl_8066B864 = 0;
}

void fn_800619C0()
{
    fn_80327EC4(lbl_8066B834, 0.01f);
    fn_80327EC4(lbl_8066B840, 0.01f);
    fn_8006C4C4();
}

void fn_80061A10()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    fn_8006C4C4();
    lbl_8066B848 += Clock_GetGameDelta(lbl_80593BE8);
    if (fn_8003FD60(0, 1))
        lbl_8066B848 = 0.0f;
    do {
        if (lbl_8066B848 < 0.004f)
            break;
        lbl_8066B854 = 1;
        float dt = lbl_8066B830 < lbl_8066B848 ? lbl_8066B830 : lbl_8066B848;
        fn_80327EC4(lbl_8066B834, dt);
        lbl_8066B854 = 0;
        fn_8006C4C4();
        lbl_8066B848 -= dt;
    } while (lbl_8066B848 >= lbl_8066B830);
}

void fn_80061B44()
{
    if (fn_80433EE0(&lbl_8066D568))
        return;
    if (Clock_GetGameDelta(lbl_80593BE8) == 0.0f)
        return;
    lbl_8066B854 = 1;
    lbl_8066B84C += Clock_GetRealDelta(lbl_80593BE8);
    do {
        if (lbl_8066B84C < 0.004f)
            break;
        float dt = lbl_8066B830 < lbl_8066B84C ? lbl_8066B830 : lbl_8066B84C;
        fn_80327EC4(lbl_8066B840, dt);
        lbl_8066B84C -= dt;
    } while (lbl_8066B84C >= lbl_8066B830);
    lbl_8066B854 = 0;
}

int fn_80061C48(Ent *e, void *dir)
{
    float height;
    if (!fn_8004B940(e, dir, &height, 1.75f, 1.5f, 0.5f, 0.3f))
        return 0;
    if (!fn_800CE67C(Actor_GetController(e), height, dir))
        return 0;
    return 1;
}

void fn_80061CFC(Ent *e)
{
    Controller *c = Actor_GetController(e);
    if (Controller_IsHolding(c))
        return;
    Body *body = fn_800B24AC(e);
    if (!body)
        return;
    Vector vel;
    fn_80434BA4(&vel, fn_80318EB4(body));
    if (Vector_Dot(&vel, fn_800B1750(e)) > -2.5f && fn_80061C48(e, fn_800B1750(e)))
        return;
}
}
