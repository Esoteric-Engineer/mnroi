// The on-screen text object: printing, screen quads and their fading copies (docs/controller.md row 4).

class Vec2
{
public:
    float x, y;

    Vec2() __asm__("Vec2_Init");
};

class Vector
{
public:
    float x, y, z, w;

    Vector();
} __attribute__((aligned(8)));

struct Text { // 0x48 bytes
    char pad0[0x48];

    Text(const char *s, float x, float y, unsigned int color, int flags) __asm__("fn_800FE714");
};

struct Overlay {
    Text *text;
};

struct Display {
    char pad0[0x78];
    unsigned short height; // +0x78
    unsigned short width; // +0x7A
};

extern Display lbl_8057E430;
extern float lbl_8066BA40, lbl_8066BA44;
extern float lbl_8066F4DC;
extern float lbl_8066F588, lbl_8066F58C;

float lbl_8066D6CC;
float lbl_8066D6D0;
float lbl_8066D6D4;
float lbl_8066D6D8;
Overlay lbl_8066D6DC;

extern "C" {
void __builtin_delete(void *p);
void Vec2_Set(void *v, float x, float y);
float *fn_8042FB28(Vector *v);
float *fn_8042E7E4(void *point);
void *fn_8021A9EC(int index, int a);
void fn_8021AC78(void);
void fn_80101DA0(Vector *pos, Vec2 *uv, int count, void *texture, int mode, float a, float r, float g, float b, int pixels);
void fn_800FE7E0(Text *text, int inChrg);
int fn_800FE284(int index);
int Text_SetFont(Text *text, int font);
void fn_80100C50(Text *text, int a);
void fn_80100CAC(Text *text, const char *s);
void fn_8042E894(Text *text, int a);
void fn_8042AC7C(Text *text, unsigned int color);
void fn_8042AC20(Text *text, float x, float y);
void fn_80426D90(Text *text);
void fn_80426DF0(Text *text);
int fn_800FEB38(Text *text, int a, int b, float c, int d, int e, int f, int g);

Overlay *fn_800B869C(register Overlay *self)
{
    self->text = 0;
    return self;
}

void fn_800B86CC(register Overlay *self)
{
    if (self->text == 0) {
        self->text = new Text("", 100.0f, 100.0f, 0xFFFFFFFF, 0x400);
        if (self->text) {
            fn_80100C50(self->text, 1);
        }
    }
}

void fn_800B875C(register Overlay *self, int inChrg)
{
    if (self->text) {
        if (self->text) {
            fn_800FE7E0(self->text, 3);
        } else {
        }
        self->text = 0;
    }
    if (inChrg & 1) {
        __builtin_delete(self);
    } else {
    }
}

__asm__(".section .rodata\n\t.long 0x43300000\n\t.long 0\n\t.float 1.0\n\t.long 0x3EAAAAAB\n\t.long 0x3F2AAAAB\n\t.float 128.0\n\t.text"); // 0x8048C018-0x8048C030, no code loads them

void fn_800B87DC(register Overlay *self, float x, float y, void *texture, float w, float h, float border, float a, float r, float g, float b, int index, int unused)
{
    Vec2 uv[4];
    Vector pos[4];

    x *= fn_8042E7E4(&lbl_8066F4DC)[0];
    y *= fn_8042E7E4(&lbl_8066F4DC)[1];
    w *= fn_8042E7E4(&lbl_8066F4DC)[0];
    h *= fn_8042E7E4(&lbl_8066F4DC)[1];

    Vec2_Set(&pos[3], x, y);
    Vec2_Set(&pos[1], fn_8042FB28(&pos[3])[0] + w, fn_8042FB28(&pos[3])[1] + h);
    fn_8042FB28(&pos[2])[0] = fn_8042FB28(&pos[1])[0];
    fn_8042FB28(&pos[2])[1] = fn_8042FB28(&pos[3])[1];
    fn_8042FB28(&pos[0])[0] = fn_8042FB28(&pos[3])[0];
    fn_8042FB28(&pos[0])[1] = fn_8042FB28(&pos[1])[1];

    if (texture) {
        float u0 = fn_8042FB28(&pos[3])[0] / (float)(int)(&lbl_8057E430)->width + border;
        float u1 = fn_8042FB28(&pos[1])[0] / (float)(int)(&lbl_8057E430)->width - border;
        float v0 = fn_8042FB28(&pos[3])[1] / (float)(int)(&lbl_8057E430)->height + border;
        float v1 = fn_8042FB28(&pos[1])[1] / (float)(int)(&lbl_8057E430)->height - border;

        Vec2_Set(&uv[3], u0, v0);
        Vec2_Set(&uv[1], u1, v1);
        Vec2_Set(&uv[2], u1, v0);
        Vec2_Set(&uv[0], u0, v1);
        fn_80101DA0(pos, uv, 4, texture, 2, a, r, g, b, 0);
    } else {
        float u0 = fn_8042FB28(&pos[3])[0] / (float)(int)(&lbl_8057E430)->width + border;
        float u1 = fn_8042FB28(&pos[1])[0] / (float)(int)(&lbl_8057E430)->width - border;
        float v0 = fn_8042FB28(&pos[3])[1] / (float)(int)(&lbl_8057E430)->height + border;
        float v1 = fn_8042FB28(&pos[1])[1] / (float)(int)(&lbl_8057E430)->height - border;

        Vec2_Set(&uv[3], u0, v0);
        Vec2_Set(&uv[1], u1, v1);
        Vec2_Set(&uv[2], u1, v0);
        Vec2_Set(&uv[0], u0, v1);
        uv[0].x *= lbl_8066F588;
        uv[0].y *= lbl_8066F58C;
        uv[1].x *= lbl_8066F588;
        uv[1].y *= lbl_8066F58C;
        uv[2].x *= lbl_8066F588;
        uv[2].y *= lbl_8066F58C;
        uv[3].x *= lbl_8066F588;
        uv[3].y *= lbl_8066F58C;
        fn_80101DA0(pos, uv, 4, fn_8021A9EC(index, 0), 0x2C, a, r, g, b, 0);
        fn_8021AC78();
    }
}

__asm__(".section .rodata\n\t.float -0.1\n\t.float 0.1\n\t.float -0.1\n\t.float 0.1\n\t.text"); // 0x8048C038-0x8048C048, no code loads them

void fn_800B8F24(register Overlay *self, void *texture, float from, float to, unsigned char steps, float t, float a, float r, float g, float b, float dx, float dy)
{
    if (t == 0.0f) {
        fn_800B87DC(self, 0.0f, 0.0f, texture, 640.0f, 480.0f, from, a, r, g, b, 1, 0);
    } else {
        int first = 1;

        if (a == 255.0f) {
            fn_800B87DC(self, 0.0f, 0.0f, texture, 640.0f, 480.0f, from, a, r, g, b, 1, 0);
            first = 0;
        }

        float level = a / (float)(unsigned int)steps;
        float border = from + (to - from) * t;
        unsigned char count = steps;

        for (unsigned char i = 0; i < count; i++) {
            float k = (float)(unsigned int)i / (float)(unsigned int)count;
            float inset = k * border;

            fn_800B87DC(self, dx * k, dy * k, texture, 640.0f, 480.0f, inset, level, r, g, b, i == 0 && first, 0);
        }
    }
}

int fn_800B91D0(register Overlay *self, const char *s, float x, float y, unsigned int color, int a, int font, int b)
{
    if (font) {
        Text_SetFont(self->text, font);
    } else {
        Text_SetFont(self->text, fn_800FE284(3));
    }
    fn_8042E894(self->text, b);
    fn_80100C50(self->text, a);
    fn_8042AC7C(self->text, color);
    fn_8042AC20(self->text, x, y);
    fn_80100CAC(self->text, s);
    fn_80426D90(self->text);

    int result = fn_800FEB38(self->text, 0, 0xC, 0.0f, 0, -1, 0, 0);

    fn_80426DF0(self->text);
    return result;
}

int fn_800B92DC(register Overlay *self, const char *s, float x, float y)
{
    fn_8042AC20(self->text, x, y);
    fn_80100CAC(self->text, s);
    fn_80426D90(self->text);

    int result = fn_800FEB38(self->text, 0, 0xC, 0.0f, 0, -1, 0, 0);

    fn_80426DF0(self->text);
    return result;
}

__asm__(".section .rodata\n\t.long 0\n\t.long 0\n\t.long 0x43300000\n\t.long 0\n\t.text"); // 0x8048C068-0x8048C078, no code loads them

void fn_800B9380(int initialize, int priority)
{
    if (priority == 65535) {
        if (initialize) {
            lbl_8066D6CC = 320.0f - lbl_8066BA40 * 0.5f;
            lbl_8066D6D0 = lbl_8066D6CC + lbl_8066BA40 * 0.5f;
            lbl_8066D6D4 = 240.0f - lbl_8066BA44 * 0.5f;
            lbl_8066D6D8 = lbl_8066BA44 * 0.5f + lbl_8066D6D4 - 12.0f;
            fn_800B869C(&lbl_8066D6DC);
        } else {
            fn_800B875C(&lbl_8066D6DC, 2);
        }
    }
}

void fn_800B9470(void)
{
    fn_800B9380(1, 65535);
}

void fn_800B94AC(void)
{
    fn_800B9380(0, 65535);
}
}

static void (*const sCtorEntry)(void) __attribute__((section(".ctors"))) = fn_800B9470;
static void (*const sDtorEntry)(void) __attribute__((section(".dtors"))) = fn_800B94AC;
