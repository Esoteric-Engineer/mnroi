// RealCore 6.27 system file: init, threads, locked lists, timers and sync objects (docs/core.md section 2, row 23).
// .rodata 0x804A3638-0x804A3660: fn_8023D994's pool, then fn_8023E090's string.

typedef long long OSTime;

typedef struct LowMem
{
    char unk0[0xF8];
    unsigned int busClock;
} LowMem;

// A one-message queue used as a semaphore.
typedef struct Sync
{
    int unk0;
    char queue[0x20]; // OSMessageQueue
    void *msg;
} Sync;

typedef struct Sleep
{
    char alarm[0x28]; // OSAlarm
    Sync sync;
} Sleep;

typedef struct Mutex
{
    int unk0;
    char mutex[0x18]; // OSMutex
} Mutex;

typedef struct Node
{
    struct Node *next;
} Node;

typedef struct List
{
    int count;
    int flags; // 1 changed, 2 owns the mutex
    Node *head;
    Node *tail;
    unsigned int (*key)(Node *node, void *context); // sort key
    void *context;
    Mutex *mutex;
} List;

typedef struct Timer
{
    void (*fn)(void *arg, int late);
    void *arg;
    int period;
    int next;
    int busy;
} Timer;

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
extern void OSInitMutex(void *mutex);
extern void OSLockMutex(void *mutex);
extern void OSUnlockMutex(void *mutex);
extern void fn_80245AEC(void *p, unsigned int n);                     // clear
extern void fn_80245584(void *p, unsigned int value, unsigned int n); // fill with a word

extern unsigned char lbl_8066C869; // 1 while the alarm is armed
extern int lbl_8066C870;           // message thread users
extern int lbl_8066C878;           // timer table users
extern int lbl_8066C87C;           // pass of the last timer run
extern int lbl_8066C880;           // message 1 count
extern int lbl_8066C884;           // alarm rate, Hz
extern volatile int lbl_8066C888;  // passes run
extern volatile int lbl_8066C88C;
extern int lbl_8066C890;           // fn_8023EA54's last pass
extern void *lbl_8066F5E0;         // main thread
extern char lbl_8062C2A0[];        // OSAlarm
extern char lbl_8062C2C8[];        // OSMessageQueue
extern void *lbl_8062C2E8[32];
extern char lbl_8062C368[];        // OSThread, then its stack
extern Timer lbl_8062D680[16];     // also the stack's top
extern void (*lbl_804D7D50[8])(void);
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
void fn_8023EA94(void);
int fn_8023EAF0(Sync *s);
void fn_8023EB20(Sync *s);
void fn_8023EB4C(Sync *s);
void fn_8023EB78(Sync *s);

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
    fn_8023EB20(&((Sleep *)alarm)->sync);
}

void fn_8023DCFC(OSTime ticks)
{
    Sleep s;

    if (ticks == 0) {
        OSYieldThread();
        return;
    }
    fn_8023EAF0(&s.sync);
    OSCreateAlarm(s.alarm);
    OSSetAlarm(s.alarm, ticks, fn_8023DCD8);
    fn_8023EB4C(&s.sync);
    OSCancelAlarm(s.alarm);
    fn_8023EB78(&s.sync);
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

Mutex *fn_8023E144(Mutex *m)
{
    fn_80245AEC(m, sizeof(Mutex));
    return m;
}

void fn_8023E178(Mutex *m)
{
    OSInitMutex(m->mutex);
}

void fn_8023E19C(Mutex *m)
{
}

void fn_8023E1A0(Mutex *m)
{
    OSLockMutex(m->mutex);
}

void fn_8023E1C4(Mutex *m)
{
    OSUnlockMutex(m->mutex);
}

unsigned int fn_8023E1E8(Node *node, void *context)
{
    return 1;
}

Node *fn_8023E1F0(Node *node, int n)
{
    node = node->next;
    while (node && n--) {
        node = node->next;
    }
    return node;
}

int fn_8023E224(List *list, Node *node)
{
    int found = 0;
    Node *prev;

    if (node && list->count) {
        if (node == list->head) {
            list->count--;
            found = 1;
            if (node == list->tail) {
                list->head = 0;
                list->tail = 0;
            } else {
                list->head = node->next;
            }
        } else {
            prev = list->head;
            while (prev->next && prev->next != node) {
                prev = prev->next;
            }
            if (prev->next && prev->next == node) {
                list->count--;
                found = 1;
                prev->next = node->next;
                if (node == list->tail) {
                    list->tail = prev;
                }
            }
        }
        if (found) {
            node->next = 0;
            list->flags |= 1;
        }
    }
    return found;
}

void fn_8023E2FC(List *list, Mutex *mutex, unsigned int (*key)(Node *, void *), void *context)
{
    list->flags = 2;
    list->count = 0;
    list->head = 0;
    list->tail = 0;
    list->key = key;
    if (!key) {
        list->key = fn_8023E1E8;
    }
    list->context = context;
    list->mutex = mutex;
    if (mutex) {
        fn_8023E178(mutex);
    }
}

void fn_8023E360(List *list, unsigned int (*key)(Node *, void *), void *context, List *owner)
{
    list->mutex = owner->mutex;
    list->count = 0;
    list->flags = 0;
    list->head = 0;
    list->tail = 0;
    list->key = key;
    if (!key) {
        list->key = fn_8023E1E8;
    }
    list->context = context;
}

void fn_8023E39C(List *list)
{
    if ((list->flags & 2) && list->mutex) {
        fn_8023E19C(list->mutex);
    }
}

void fn_8023E3D4(List *list, Node *node)
{
    Node *tail;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    if (node) {
        tail = list->tail;
        node->next = 0;
        list->tail = node;
        list->count++;
        if (!tail) {
            list->head = node;
        } else {
            tail->next = node;
        }
        list->flags |= 1;
    }
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
}

Node *fn_8023E464(List *list)
{
    Node *node;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    node = list->head;
    if (node) {
        if (node == list->tail) {
            list->tail = 0;
            list->head = 0;
        } else {
            list->head = node->next;
        }
        list->count--;
        node->next = 0;
    }
    list->flags |= 1;
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
    return node;
}

void fn_8023E500(List *list, Node *node)
{
    unsigned int key;
    Node *prev;
    Node *next;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    prev = 0;
    key = list->key(node, list->context);
    next = list->head;
    list->count++;
    while (next && list->key(next, list->context) < key) {
        prev = next;
        next = prev->next;
    }
    node->next = next;
    if (!prev) {
        list->head = node;
    } else {
        prev->next = node;
    }
    if (!next) {
        list->tail = node;
    }
    list->flags |= 1;
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
}

int fn_8023E5E4(List *list, Node *node)
{
    int found = 0;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    if (node) {
        found = fn_8023E224(list, node);
    }
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
    return found;
}

int fn_8023E650(List *list)
{
    return list->count;
}

Node *fn_8023E658(List *list, int (*match)(Node *node, void *arg), Node *start, void *arg, int remove)
{
    Node *node;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    node = start;
    if (!node) {
        node = list->head;
    }
    while (node && !match(node, arg)) {
        node = node->next;
    }
    if (remove && node) {
        if (!fn_8023E224(list, node)) {
            node = 0;
        }
    }
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
    return node;
}

Node *fn_8023E724(List *list, int index, int remove)
{
    Node *n;
    Node *node;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    n = list->head;
    if (n) {
        if (index) {
            n = fn_8023E1F0(n, index - 1);
        }
        node = n;
        if (remove && node) {
            if (!fn_8023E224(list, node)) {
                node = 0;
            }
        }
    } else {
        node = 0;
    }
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
    return node;
}

Node *fn_8023E7C0(List *list, Node *start, int index, int remove)
{
    Node *node;

    if (list->mutex) {
        fn_8023E1A0(list->mutex);
    }
    node = fn_8023E1F0(start, index);
    if (remove && node) {
        if (!fn_8023E224(list, node)) {
            node = 0;
        }
    }
    if (list->mutex) {
        fn_8023E1C4(list->mutex);
    }
    return node;
}

void fn_8023E850(void (*fn)(void *arg, int late), int period, int delay, void *arg)
{
    int slot = -1;
    int skip;
    int i;

    if (period == -1) {
        period = 0;
    } else if (period == 0) {
        period = 1;
    }
    skip = lbl_8066C878;
    lbl_8066C878 = skip + 1;
    for (i = 0; i < 16; i++) {
        if (lbl_8062D680[i].fn == fn) {
            slot = i;
        } else if (!lbl_8062D680[i].fn && slot == -1) {
            if (skip) {
                skip--;
            } else {
                slot = i;
            }
        }
    }
    lbl_8062D680[slot].fn = fn;
    lbl_8062D680[slot].arg = arg;
    lbl_8062D680[slot].period = period;
    lbl_8062D680[slot].next = lbl_8066C88C + delay;
    lbl_8062D680[slot].busy = 0;
    lbl_8066C878--;
}

void fn_8023E930(void (*fn)(void *arg, int late))
{
    int i;

    for (i = 0; i < 16; i++) {
        if (lbl_8062D680[i].fn == fn) {
            break;
        }
    }
    if (i < 16 && lbl_8062D680[i].fn == fn) {
        lbl_8062D680[i].fn = 0;
    }
}

void fn_8023E98C(void)
{
    int i;
    void (*fn)(void *arg, int late);

    if (fn_8023DDDC(0)) {
        lbl_8066C87C = lbl_8066C88C;
        for (i = 0; i < 16; i++) {
            fn = lbl_8062D680[i].fn;
            if (fn && lbl_8066C88C >= lbl_8062D680[i].next && !lbl_8062D680[i].busy) {
                lbl_8062D680[i].busy = 1;
                fn(lbl_8062D680[i].arg, lbl_8066C88C - lbl_8062D680[i].next);
                lbl_8062D680[i].next = lbl_8066C88C + lbl_8062D680[i].period;
                lbl_8062D680[i].busy = 0;
            }
        }
    }
}

int fn_8023EA4C(void)
{
    return lbl_8066C888;
}

int fn_8023EA54(void)
{
    int last = lbl_8066C890;
    int now = fn_8023EA4C();

    lbl_8066C890 = now;
    return now - last;
}

int fn_8023EA8C(void)
{
    return lbl_8066C884;
}

void fn_8023EA94(void)
{
    int i;

    lbl_8066C880++;
    for (i = 0; i < 8; i++) {
        if (lbl_804D7D50[i]) {
            lbl_804D7D50[i]();
        }
    }
}

int fn_8023EAF0(Sync *s)
{
    OSInitMessageQueue(s->queue, &s->msg, 1);
    return 1;
}

void fn_8023EB20(Sync *s)
{
    int msg;

    OSSendMessage(s->queue, &msg, 0);
}

void fn_8023EB4C(Sync *s)
{
    int msg;

    OSReceiveMessage(s->queue, &msg, 1);
}

void fn_8023EB78(Sync *s)
{
    fn_80245584(s, 0xDEADBEEF, sizeof(Sync));
}
