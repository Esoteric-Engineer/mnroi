// RealCore print channels: output devices, channel switches and the formatted print (docs/core.md row 23).

#include <stdarg.h>

typedef struct PrintDev
{
    const char *name;
    void (*fn)(int ch, const char *msg);
    int enabled;
} PrintDev;

typedef struct PrintCh
{
    const char *name;
    int enabled;
    int used; // RealCore's own channels, the ones channel 1 switches
} PrintCh;

extern "C" {

extern int vsnprintf(char *buf, unsigned int size, const char *fmt, va_list ap);
extern void OSReport(const char *fmt, ...);

extern PrintDev lbl_804D7D90[8];
extern PrintCh lbl_804D7DF0[64];
extern int lbl_8066C8A0;

void fn_8023EF44(int ch, const char *msg);

void fn_8023EBA4(int dev, int on)
{
    lbl_804D7D90[dev].enabled = on;
}

void fn_8023EBBC(int ch, int on)
{
    int i;

    if (ch == 0)
    {
        for (i = 0; i < 64; i++)
            lbl_804D7DF0[i].enabled = on;
    }
    else if (ch == 1)
    {
        for (i = 0; i < 64; i++)
            if (lbl_804D7DF0[i].used)
                lbl_804D7DF0[i].enabled = on;
    }
    else
    {
        lbl_804D7DF0[ch].enabled = on;
    }
}

void fn_8023EDB4(int dev, int on);
void fn_8023EDF0(int ch, int on);

void fn_8023EC38(void)
{
    int i;

    if (lbl_8066C8A0)
        return;
    lbl_8066C8A0 = 1;
    for (i = 0; i < 8; i++)
        lbl_804D7D90[i].enabled = 0;
    for (i = 0; i < 64; i++)
        lbl_804D7DF0[i].enabled = 0;
    for (i = 6; i < 8; i++)
    {
        lbl_804D7D90[i].name = 0;
        lbl_804D7D90[i].fn = 0;
    }
    for (i = 32; i < 64; i++)
    {
        lbl_804D7DF0[i].name = 0;
        lbl_804D7DF0[i].used = 0;
    }
    fn_8023EDF0(2, 1);
    fn_8023EDB4(0, 1);
}

void fn_8023ED18(int ch, const char *fmt, va_list ap)
{
    char buf[0x800];
    int i;

    if (!lbl_804D7DF0[ch].enabled)
        return;
    vsnprintf(buf, sizeof(buf), fmt, ap);
    for (i = 0; i < 8; i++)
        if (lbl_804D7D90[i].enabled && lbl_804D7D90[i].fn)
            lbl_804D7D90[i].fn(ch, buf);
}

void fn_8023EDB4(int dev, int on)
{
    if (lbl_804D7D90[dev].fn)
        fn_8023EBA4(dev, on);
}

void fn_8023EDF0(int ch, int on)
{
    fn_8023EBBC(ch, on);
}

void fn_8023EE10(int ch, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    fn_8023ED18(ch, fmt, ap);
}

void fn_8023EEA4(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    fn_8023ED18(2, fmt, ap);
}

void fn_8023EF44(int ch, const char *msg)
{
    OSReport("%s", msg);
}

PrintDev lbl_804D7D90[8] = {
    {"print_dev_console", fn_8023EF44, 1},
};

PrintCh lbl_804D7DF0[64] = {
    {"print_ch_all", 1, 1},
    {"print_ch_real", 0, 1},
    {"print_ch_alert", 1, 1},
    {"print_ch_debug", 0, 1},
    {"print_ch_std", 0, 1},
    {"print_ch_system", 0, 1},
    {"print_ch_codec", 0, 1},
    {"print_ch_math", 0, 1},
    {"print_ch_memory", 0, 1},
    {"print_ch_file", 0, 1},
    {"print_ch_stream", 0, 1},
    {"print_ch_input", 0, 1},
    {"print_ch_eaglcore", 0, 1},
    {"print_ch_eaglanim", 0, 1},
    {"print_ch_eaglrend", 0, 1},
};

}
