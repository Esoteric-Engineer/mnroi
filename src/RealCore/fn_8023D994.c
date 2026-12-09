// RealCore 6.27 system file: init, shutdown and the alarm's callback pass (docs/core.md section 2, row 23).
// .rodata 0x804A3638-0x804A3650: fn_8023D994's pool.

typedef long long OSTime;

typedef struct LowMem
{
    char unk0[0xF8];
    unsigned int busClock;
} LowMem;

extern OSTime OSGetTime(void);
extern void OSSetPeriodicAlarm(void *alarm, OSTime start, OSTime period, void (*handler)(void *, void *));
extern void OSCancelAlarm(void *alarm);
extern void fn_8023DF30(void);
extern void fn_8023DFB8(void);
extern void fn_8023E0D8(void (*fn)(void));
extern void fn_8023DB48(void *alarm, void *context);

extern unsigned char lbl_8066C869; // 1 while the alarm is armed
extern int lbl_8066C884;           // alarm rate, Hz
extern char lbl_8062C2A0[];        // OSAlarm
extern volatile int lbl_8066C888;  // passes run
extern volatile int lbl_8066C88C;
extern void (*lbl_804D7D70[8])(void);

void fn_8023DAA0(void);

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
