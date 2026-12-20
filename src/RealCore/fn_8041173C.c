// RealCore glue: the audio code's file and stream calls, forwarded twice (docs/core.md row 24).

int fn_80241998(int id);
int fn_80241C34(int id);
int fn_80241DD0(const char *path, unsigned int mode, int kind, void *user);
int fn_80241E60(void *f, int kind, void *user);
int fn_80241EC8(void *f, int pos, char *buf, int count, int kind, void *user);
void *fn_80412838(int a, int b, int c);
int fn_80412858(int a, int b, int c, int d, int e);
int fn_80412B5C(int h);
int fn_80412C40(int h, int a);
int fn_80412D88(int h, int a, int b, int c);
int fn_80412E7C(int h, int a, int b, int c);
int fn_804132E0(int h);
int fn_80413528(int h);
int fn_804136A8(int h, int a);
int fn_804137DC(int h);
int fn_8041381C(int h);
int fn_804138B8(int h);

int fn_8041195C(int id);
int fn_8041197C(int id);
int fn_8041199C(const char *path, unsigned int mode, int kind, void *user);
int fn_804119BC(void *f, int kind, void *user);
int fn_804119DC(void *f, int pos, char *buf, int count, int kind, void *user);
void *fn_804119FC(int a, int b, int c);
int fn_80411A1C(int a, int b, int c, int d, int e);
int fn_80411A3C(int h);
int fn_80411A5C(int h, int a);
int fn_80411A7C(int h, int a, int b, int c);
int fn_80411A9C(int h, int a, int b, int c);
int fn_80411ABC(int h);
int fn_80411ADC(int h);
int fn_80411AFC(int h, int a);
int fn_80411B1C(int h);
int fn_80411B3C(int h);
int fn_80411B5C(int h);

int fn_8041173C(int id)
{
    return fn_8041195C(id);
}

int fn_8041175C(int id)
{
    return fn_8041197C(id);
}

int fn_8041177C(const char *path, unsigned int mode, int kind, void *user)
{
    return fn_8041199C(path, mode, kind, user);
}

int fn_8041179C(void *f, int kind, void *user)
{
    return fn_804119BC(f, kind, user);
}

int fn_804117BC(void *f, int pos, char *buf, int count, int kind, void *user)
{
    return fn_804119DC(f, pos, buf, count, kind, user);
}

void *fn_804117DC(int a, int b, int c)
{
    return fn_804119FC(a, b, c);
}

int fn_804117FC(int a, int b, int c, int d, int e)
{
    return fn_80411A1C(a, b, c, d, e);
}

int fn_8041181C(int h)
{
    return fn_80411A3C(h);
}

int fn_8041183C(int h, int a)
{
    return fn_80411A5C(h, a);
}

int fn_8041185C(int h, int a, int b, int c)
{
    return fn_80411A7C(h, a, b, c);
}

int fn_8041187C(int h, int a, int b, int c)
{
    return fn_80411A9C(h, a, b, c);
}

int fn_8041189C(int h)
{
    return fn_80411ABC(h);
}

int fn_804118BC(int h)
{
    return fn_80411ADC(h);
}

int fn_804118DC(int h, int a)
{
    return fn_80411AFC(h, a);
}

int fn_804118FC(int h)
{
    return fn_80411B1C(h);
}

int fn_8041191C(int h)
{
    return fn_80411B3C(h);
}

int fn_8041193C(int h)
{
    return fn_80411B5C(h);
}

int fn_8041195C(int id)
{
    return fn_80241998(id);
}

int fn_8041197C(int id)
{
    return fn_80241C34(id);
}

int fn_8041199C(const char *path, unsigned int mode, int kind, void *user)
{
    return fn_80241DD0(path, mode, kind, user);
}

int fn_804119BC(void *f, int kind, void *user)
{
    return fn_80241E60(f, kind, user);
}

int fn_804119DC(void *f, int pos, char *buf, int count, int kind, void *user)
{
    return fn_80241EC8(f, pos, buf, count, kind, user);
}

void *fn_804119FC(int a, int b, int c)
{
    return fn_80412838(a, b, c);
}

int fn_80411A1C(int a, int b, int c, int d, int e)
{
    return fn_80412858(a, b, c, d, e);
}

int fn_80411A3C(int h)
{
    return fn_80412B5C(h);
}

int fn_80411A5C(int h, int a)
{
    return fn_80412C40(h, a);
}

int fn_80411A7C(int h, int a, int b, int c)
{
    return fn_80412D88(h, a, b, c);
}

int fn_80411A9C(int h, int a, int b, int c)
{
    return fn_80412E7C(h, a, b, c);
}

int fn_80411ABC(int h)
{
    return fn_804132E0(h);
}

int fn_80411ADC(int h)
{
    return fn_80413528(h);
}

int fn_80411AFC(int h, int a)
{
    return fn_804136A8(h, a);
}

int fn_80411B1C(int h)
{
    return fn_804137DC(h);
}

int fn_80411B3C(int h)
{
    return fn_8041381C(h);
}

int fn_80411B5C(int h)
{
    return fn_804138B8(h);
}
