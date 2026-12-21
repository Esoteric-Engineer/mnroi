// RealCore glue: debug output, error handler and address check (docs/core.md row 24).

#include <stdarg.h>

extern int vsnprintf(char *buf, unsigned int size, const char *fmt, va_list ap);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_8023EE10(int ch, const char *fmt, ...);

extern char lbl_80669118[0x800];
extern char lbl_80669918[0x800];
extern void (*lbl_8066CF04)(const char *fmt, ...); // fn_804115C4 at start

void fn_8041169C(void);

void fn_804114EC(const char *fmt, ...)
{
    va_list ap;

    if (fmt) {
        va_start(ap, fmt);
        vsnprintf(lbl_80669118, 0x800, fmt, ap);
    } else {
        lbl_80669118[0] = 0;
    }
    lbl_8066CF04("%s", lbl_80669118);
}

void fn_804115C4(const char *fmt, ...)
{
    va_list ap;

    if (fmt) {
        va_start(ap, fmt);
        vsnprintf(lbl_80669918, 0x800, fmt, ap);
    } else {
        lbl_80669918[0] = 0;
    }
    fn_8023EE10(2, "ERROR: %s", lbl_80669918);
    fn_8041169C();
}

void fn_8041169C(void)
{
    OSPanic("", 0, "");
}

int fn_804116D0(unsigned int a)
{
    int ok = 0;

    if ((a >= 0x80003100 && a < 0x83000000) || (a >= 0xC0003100 && a < 0xC3000000) ||
        (a >= 0xE0000000 && a <= 0xE0004000) || (a >= 0xC8000000 && a < 0xC8084000) ||
        (a >= 0x7E000000 && a < 0x80000000)) {
        ok = 1;
    }
    return ok;
}
