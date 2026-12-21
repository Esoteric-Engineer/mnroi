// RealCore 6.27 system file: init, the alarm, threads, sleep and the message thread (docs/core.md section 2, row 23).
// .rodata 0x804A3638-0x804A3660: fn_8023D994's pool, then fn_8023E090's string.

typedef long long OSTime;

typedef struct LowMem
{
    char unk0[0xF8];
    unsigned int busClock;
} LowMem;

typedef struct Sleep
{
    char alarm[0x28]; // OSAlarm
    char sync[0x28];
} Sleep;

typedef struct CpuInfo
{
    unsigned int clock;
    char name[0x10];
} CpuInfo;

extern OSTime OSGetTime(void);
extern void OSCreateAlarm(void *alarm);
extern void OSSetAlarm(void *alarm, OSTime tick, void (*handler)(void *, void *));
extern void OSSetPeriodicAlarm(void *alarm, OSTime start, OSTime period, void (*handler)(void *, void *));
extern void OSCancelAlarm(void *alarm);
extern int OSCreateThread(void *thread, void *(*func)(void *), void *param, void *stack, unsigned int stackSize, int priority, unsigned short attr);
extern int OSResumeThread(void *thread);
extern void OSCancelThread(void *thread);
extern int OSSetThreadPriority(void *thread, int priority);
extern int OSIsThreadTerminated(void *thread);
extern void OSYieldThread(void);
extern void OSInitMessageQueue(void *queue, void *msgArray, int msgCount);
extern int OSSendMessage(void *queue, void *msg, int flags);
extern int OSReceiveMessage(void *queue, void *msg, int flags);
extern void *fn_8017FD74(void); // OSGetCurrentThread
extern char *strcpy(char *dst, const char *src);
extern void fn_8023EA94(void);
extern void fn_8023EAF0(void *sync);
extern void fn_8023EB20(void *sync);
extern void fn_8023EB4C(void *sync);
extern void fn_8023EB78(void *sync);

extern unsigned char lbl_8066C869; // 1 while the alarm is armed
extern int lbl_8066C870;           // message thread users
extern int lbl_8066C884;           // alarm rate, Hz
extern volatile int lbl_8066C888;  // passes run
extern volatile int lbl_8066C88C;
extern void *lbl_8066F5E0;         // main thread
extern char lbl_8062C2A0[];        // OSAlarm
extern char lbl_8062C2C8[];        // OSMessageQueue
extern void *lbl_8062C2E8[32];
extern char lbl_8062C368[];        // OSThread, then its stack
extern char lbl_8062D680[];        // its stack's top
extern void (*lbl_804D7D70[8])(void);
extern CpuInfo lbl_804D7C3C;
extern void (*lbl_804D7C50[64])(void); // exit functions

// The CPU clock in low memory, as a symbol.
// The order of fn_8023E090's loads needs a symbol read, not a LowMem field.
extern unsigned int cpuClock[] __asm__("0x800000FC");

void fn_8023DAA0(void);
void fn_8023DB48(void *alarm, void *context);
int fn_8023DE9C(void *thread);
void fn_8023DF30(void);
void fn_8023DFB8(void);
void fn_8023DFF0(int msg);
void *fn_8023E020(void *param);
void fn_8023E0D8(void (*fn)(void));

int fn_8023D994(int hz)
{
    OSTime now;
    OSTime period;

    if (lbl_8066C869) {
        return lbl_8066C884;
    }
    if (hz == 0) {
        hz = 100;
    }
    lbl_8066C884 = hz;
    now = OSGetTime();
    period = (int)((float)(((LowMem *)0x80000000)->busClock / 4) * (1.0f / (float)hz));
    fn_8023DF30();
    OSSetPeriodicAlarm(lbl_8062C2A0, now, period, fn_8023DB48);
    lbl_8066C869 = 1;
    fn_8023E0D8(fn_8023DAA0);
    return lbl_8066C884;
}

void fn_8023DAA0(void)
{
    if (lbl_8066C869) {
        lbl_8066C869 = 0;
        OSCancelAlarm(lbl_8062C2A0);
        fn_8023DFB8();
    }
}

void fn_8023DAE0(void)
{
    int i;

    lbl_8066C888++;
    lbl_8066C88C++;
    for (i = 0; i < 8; i++) {
        if (lbl_804D7D70[i]) {
            lbl_804D7D70[i]();
        }
    }
}

void fn_8023DB48(void *alarm, void *context)
{
    fn_8023DFF0(0);
}

int fn_8023DB6C(int priority)
{
    switch (priority) {
    case 3:
        return 0;
    case 2:
        return 5;
    case 1:
        return 10;
    case 0:
        return 16;
    case -1:
        return 20;
    case -2:
        return 25;
    case -3:
        return 31;
    default:
        return 16;
    }
}

void fn_8023DBE4(void)
{
    lbl_8066F5E0 = fn_8017FD74();
}

int fn_8023DC08(void *thread, void *(*func)(void *), void *param, char *stack, unsigned int stackSize, int priority)
{
    int ok = 1;

    if (!OSCreateThread(thread, func, param, stack + stackSize, stackSize, fn_8023DB6C(priority), 1)) {
        ok = 0;
    }
    OSResumeThread(thread);
    return ok;
}

void fn_8023DC84(void *thread)
{
    void *t;

    if (!fn_8023DE9C(thread)) {
        t = thread == (void *)-1 ? fn_8017FD74() : thread;
        if (t) {
            OSCancelThread(t);
        }
    }
}

void fn_8023DCD8(void *alarm, void *context)
{
    fn_8023EB20(((Sleep *)alarm)->sync);
}

void fn_8023DCFC(OSTime ticks)
{
    Sleep s;

    if (ticks == 0) {
        OSYieldThread();
        return;
    }
    fn_8023EAF0(s.sync);
    OSCreateAlarm(s.alarm);
    OSSetAlarm(s.alarm, ticks, fn_8023DCD8);
    fn_8023EB4C(s.sync);
    OSCancelAlarm(s.alarm);
    fn_8023EB78(s.sync);
}

void fn_8023DD7C(int ms)
{
    fn_8023DCFC((OSTime)ms * (((LowMem *)0x80000000)->busClock / 4 / 1000));
}

static inline void *Thread_Resolve(void *thread)
{
    if (thread == 0) {
        return lbl_8066F5E0;
    }
    if (thread == (void *)-1) {
        return fn_8017FD74();
    }
    return thread;
}

int fn_8023DDDC(void *thread)
{
    void *current = fn_8017FD74();

    return current == Thread_Resolve(thread);
}

int fn_8023DE3C(void *thread, int priority)
{
    void *t = Thread_Resolve(thread);

    OSSetThreadPriority(t, fn_8023DB6C(priority));
    return 1;
}

int fn_8023DE9C(void *thread)
{
    if (OSIsThreadTerminated(Thread_Resolve(thread))) {
        return 1;
    }
    return 0;
}

int fn_8023DEE8(void *thread)
{
    while (!fn_8023DE9C(thread)) {
        fn_8023DD7C(10);
    }
    return 1;
}

void fn_8023DF30(void)
{
    if (lbl_8066C870 == 0) {
        OSCreateThread(lbl_8062C368, fn_8023E020, 0, lbl_8062D680, 0x1000, 4, 1);
        OSInitMessageQueue(lbl_8062C2C8, lbl_8062C2E8, 32);
        OSResumeThread(lbl_8062C368);
    }
    lbl_8066C870++;
}

void fn_8023DFB8(void)
{
    if (--lbl_8066C870 == 0) {
        fn_8023DFF0(2);
    }
}

void fn_8023DFF0(int msg)
{
    OSSendMessage(lbl_8062C2C8, (void *)msg, 0);
}

void *fn_8023E020(void *param)
{
    int msg = 0;

    while (msg != 2) {
        OSReceiveMessage(lbl_8062C2C8, &msg, 1);
        if (msg == 0) {
            fn_8023DAE0();
        } else if (msg == 1) {
            fn_8023EA94();
        }
    }
    return 0;
}

// uncalled; its literal pads the string below to 0x804A3650 (matching_notes.md)
static inline const char *empty(void)
{
    return "";
}

unsigned int fn_8023E090(void)
{
    unsigned int clock = cpuClock[0];

    lbl_804D7C3C.clock = clock;
    strcpy(lbl_804D7C3C.name, "Gekko PowerPC");
    return clock;
}

void fn_8023E0D8(void (*fn)(void))
{
    int i;

    for (i = 0; i < 64; i++) {
        if (lbl_804D7C50[i] == fn) {
            return;
        }
    }
    for (i = 0; i < 64; i++) {
        if (!lbl_804D7C50[i]) {
            lbl_804D7C50[i] = fn;
            break;
        }
    }
}
