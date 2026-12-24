// The entity event handlers: the dispatcher, the cut player's handler and their registration (docs/physics.md row 2).

inline int sn_return_decl(int a) { return a; }

// .rodata 0x80486FC8-0x80487174: no code reads it
__asm__(".section .rodata\n\t.balign 8\n\t.type debris_names,@object\ndebris_names:\n"
        "\t.asciz \"deb_gib0\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib1\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib2\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib3\"\n\t.balign 4\n"
        "\t.asciz \"deb_gib4\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock0\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock1\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock2\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock3\"\n\t.balign 4\n"
        "\t.asciz \"deb_rock4\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_01\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_02\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_03\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_04\"\n\t.balign 4\n"
        "\t.asciz \"cel_ConcreteChunk_05\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_01\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_02\"\n\t.balign 4\n"
        "\t.asciz \"deb_ConcreteChunk_03\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood1\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood2\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood3\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood4\"\n\t.balign 4\n"
        "\t.asciz \"deb_wood5\"\n\t.balign 4\n"
        "\t.asciz \"rock_debris\"\n\t.balign 4\n"
        "\t.asciz \"cellConc\"\n\t.balign 4\n"
        "\t.asciz \"debConc\"\n\t.balign 4\n"
        "\t.asciz \"generic_gibs\"\n\t.balign 4\n"
        "\t.asciz \"debWood\"\n\t.balign 4\n"
        "\t.size debris_names,0x1AC\n\t.text");

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct State {
    char pad[0x75C];
};

struct Ent {
    char pad0[0x30];
    unsigned int f30;
};

struct ActBase : Ent {
    char d[0x198 - 0x34];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20();
    virtual int s21(); // +0xB0
};

struct Act : ActBase {
    char pad19C[0x3DC - 0x19C];
    int f3DC;
};

struct Handle {
    char d[0xC8];
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39(); virtual void s40(); virtual void s41();
    virtual void s42(); virtual void s43(); virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51(); virtual void s52(); virtual void s53();
    virtual void s54(); // +0x1B8
    virtual void s55();
    virtual void s56(); // +0x1C8
};

struct Src {
    char pad0[0x2C];
    char f2C[0x214 - 0x2C];
    int f214; // handle of the entity
    char pad218[0x220 - 0x218];
    unsigned int f220;
};

struct EObj {
    char pad0[0x3AC];
};

struct EBase : EObj {
    virtual void s0(); virtual void s1(); virtual void s2();
    virtual void s3(Src *from, int type, unsigned int value, int extra); // +0x20
    virtual void s4();
    virtual void s5(int state); // +0x30
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18(); virtual void s19(); virtual void s20(); virtual void s21();
    virtual void *s22(); // +0xB8
};

struct Obj : EBase {
    int pad;
};

struct Mgr {
    char pad0[0x78];
    int f78;
    char pad7C[0x88 - 0x7C];
    void *f88;
};

extern State lbl_80552110; // the game-state object G
extern int lbl_8066F05C;

int lbl_8066B82C = 0;

typedef void EventHandler(Src *from, Src *to, int type, float f, unsigned int value, int extra);

extern "C" {
Ent *gameThing_FromHandle(int handle);
int gameThing_IsPlayerChar(void *e);
Act *gameThing_AsPlayerChar(void *e);
Obj *Actor_GetController(void *p);
int Controller_IsSuspended(void *c);
int Controller_AttackEvent(void *c, Src *from, int type, unsigned int value, int extra);
int fn_800B0DDC(void *e);
void *fn_800B1540(void *e);
void fn_800A3488(void *p, Src *from, int type, unsigned int value);
int gameThing_IsActor(void *e);
int fn_8043B1CC(void *p);
void *gameThing_AsModel(void *e);
void fn_8003E3AC(void *p, Src *to, Src *from, int type, float f, unsigned int value, int extra);
void fn_8003372C(void *e, int v);
int gameThing_HasModel(void *e);
void fn_8010E304(void *e, int v);
void *fn_80085928(void *e);
int fn_800CC96C(void *p);
unsigned int fn_80086EDC(void *e);
void fn_801118A4(int id, void *e, int *a, int *b, int *c);
void fn_8010CDCC(void *p, int id, void *e, int a, int b, int c, int d);
int gameThing_IsProjectile(void *e);
void *gameThing_AsProjectile(void *e);
int fn_800A0E64(void *p);
void fn_8009F010(void *p, int v);
int fn_800ACD20(Ent &e, int id);
Handle *fn_80393D0C(Ent &e, int id, int a, int b);
Handle *fn_80393A60(Ent &e, int id, int a);
int fn_800B1858(void *e);
Ent *Controller_GetTarget(void *c);
Mgr *fn_800531AC();
int fn_80426AB0(State *g);
int fn_8008582C(void *e);
const Ent *fn_80432924(State *g);
void Controller_SetMotionEnding(EObj &c, int v);
void fn_8007F7A0(void *e, int v, float f);
void fn_8007F8C8(void *p, void *e, float f, unsigned int value, int extra);
Vector *fn_800B1724(Ent &e);
void Vector_Sub(Vector *out, Vector *a, Vector *b);
void Vector_Normalize(Vector *v);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
float Vector_Distance(Vector *a, Vector *b);
int fn_800B24AC(Ent &e);
int fn_80048EBC(void *a, Vector *v, int b, int c, int d, float f, int e);
void Controller_StartTimedMove(EObj &c, Vector *v, float f);
void gameThing_FacePoint(Ent &e, Vector *p);
void Vector_Copy(Vector *dst, Vector *src);
void *gameThing_AsActor(void *e);
int fn_800CD0EC(EObj &c);
void fn_80030930(void *a, int b, int c, int d, float f1, int e, int f, int g, int h, float f2);
void *fn_80085AF0(void *e);
int fn_8043B2C8(void *p);
int fn_8043B31C(void *p);
void Pad_Rumble(unsigned short id, float a, float b, int extra, int z);
void *fn_8043289C(State *g);
void fn_8003DBF0(void *p, int extra, float f, int z);
void fn_80086410(void *e);
void fn_8008643C(void *e);
void *fn_8009AD80(void *e);
void fn_8043B244(void *p, unsigned char v);
void fn_8043B284(void *p, unsigned char v);
void fn_8019E4F4(EventHandler *f);
void fn_8019E524(EventHandler *f);
int fn_8043B208(Src *p);
void fn_8007F958(void *p, float f, unsigned int value, int extra);
EventHandler fn_80058C94;
EventHandler fn_8005A6A8;
int fn_8005A534(unsigned int v);

int fn_80058C2C()
{
    if (lbl_8066B82C)
        return 0;
    fn_8019E4F4(fn_80058C94);
    fn_8019E524(fn_8005A6A8);
    lbl_8066B82C = 1;
    return 1;
}
}

extern "C" void fn_80058C94(Src *from, Src *to, int type, float f, unsigned int value, int extra)
{
    Ent *f20;
    Ent *f24 = 0;
    int f28;
    f20 = gameThing_FromHandle(to->f214);
    if (!f20)
        return;
    if (gameThing_IsPlayerChar(f20) && gameThing_AsPlayerChar(f20)->f3DC) {
        Obj *f2C = Actor_GetController(gameThing_AsPlayerChar(f20));
        if (Controller_IsSuspended(f2C))
            Controller_AttackEvent(f2C, from, type, value, extra);
        else
            f2C->s3(from, type, value, extra);
    }
    if (fn_800B0DDC(f20))
        fn_800A3488(fn_800B1540(f20), from, type, value);
    if (gameThing_IsActor(f20))
        f24 = f20;
    if (from == to && fn_8043B1CC(to->f2C)) {
        switch (type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
        case 9:
        case 0xB:
        case 0xC:
        case 0x13:
        case 0x17:
            return;
        default:
            break;
        }
    }
    switch (type) {
    case 0x44:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
        fn_8003E3AC(gameThing_AsModel(f20), from, to, type, f, value, extra);
        break;
    case 0x29:
    case 0x2A:
        if (!f24)
            break;
        if (type == 0x2A)
            fn_8003372C(f24, 0x22);
        else
            fn_8003372C(f24, 0x21);
        break;
    case 0:
    case 1:
    case 0x35:
    case 0x36:
        if (!f24)
            break;
        if (type != 0x35 && type != 0x36) {
            if (type == 1)
                fn_8003372C(f24, 6);
            else
                fn_8003372C(f24, 5);
        }
        break;
    case 2:
    case 3:
    case 0x37:
    case 0x38:
        if (!f24)
            break;
        if (type != 0x37 && type != 0x38) {
            if (type == 2)
                fn_8003372C(f24, 9);
            else
                fn_8003372C(f24, 0xA);
        }
        break;
    case 7:
        if (f24)
            fn_8003372C(f24, 0x10);
        break;
    case 0x17:
        if (gameThing_HasModel(f20)) {
            int f2C = value;
            if (f2C == 0x10) {
                if (f24)
                    fn_8010E304(f24, 1);
                break;
            }
            f28 = 0xE;
            if (f24) {
                if (fn_800CC96C(fn_80085928(f24)))
                    f28 = lbl_8066F05C;
                else
                    f28 = fn_80086EDC(f24);
            }
            int f30 = 0x1F4;
            int f34 = extra;
            fn_801118A4(f2C, f20, &f28, &f30, &f34);
            fn_8010CDCC(gameThing_AsModel(f20), f2C, f20, f28, f30, f34, 0);
        }
        break;
    case 5:
        if (gameThing_IsProjectile(f20) && fn_800A0E64(gameThing_AsProjectile(f20)))
            fn_8009F010(gameThing_AsProjectile(f20), 0);
        break;
    case 0x66:
        if (value)
            to->f220 &= ~4;
        else
            to->f220 |= 4;
        break;
    case 0x48: {
        Handle *f34 = fn_80393D0C(*f20, fn_800ACD20(*f20, fn_8005A534(value)), 0xFF, 0xFF);
        if (f34)
            f34->s56();
        break;
    }
    case 0x49: {
        Handle *f34 = fn_80393A60(*f20, fn_800ACD20(*f20, fn_8005A534(value)), 0);
        if (f34)
            f34->s54();
        break;
    }
    case 0x5D:
    case 0x5E: {
        if (!gameThing_IsPlayerChar(f20) || !Actor_GetController(gameThing_AsPlayerChar(f20)) || !fn_800B1858(f20))
            break;
        Handle *f34;
        Ent *f30 = Controller_GetTarget(Actor_GetController(gameThing_AsPlayerChar(f20)));
        if (!f30) {
            Mgr *f2C = fn_800531AC();
            if (fn_80426AB0(&lbl_80552110) && fn_8008582C(gameThing_AsPlayerChar(f20)) && f2C && f2C->f78)
                f30 = (Ent *)fn_80432924(&lbl_80552110);
        }
        if (!f30)
            break;
        if (type == 0x5D) {
            f34 = fn_80393D0C(*f30, fn_800ACD20(*f20, fn_8005A534(value)), 0xFF, 0xFF);
            if (f34)
                f34->s56();
        } else {
            f34 = fn_80393A60(*f30, fn_800ACD20(*f20, fn_8005A534(value)), 0);
            if (f34)
                f34->s54();
        }
        break;
    }
    case 0x61:
    case 0x62: {
        if (!gameThing_IsPlayerChar(f20) || !Actor_GetController(gameThing_AsPlayerChar(f20)) || !fn_800B1858(f20))
            break;
        Handle *f34;
        Ent *f30 = Controller_GetTarget(Actor_GetController(gameThing_AsPlayerChar(f20)));
        if (!f30 || !fn_800B1858(f30))
            break;
        if (type == 0x61) {
            f34 = fn_80393D0C(*f20, fn_800ACD20(*f30, fn_8005A534(value)), 0xFF, 0xFF);
            if (f34)
                f34->s56();
        } else {
            f34 = fn_80393A60(*f20, fn_800ACD20(*f30, fn_8005A534(value)), 0);
            if (f34)
                f34->s54();
        }
        break;
    }
    case 0x54:
        if (gameThing_IsPlayerChar(f20) && Actor_GetController(gameThing_AsPlayerChar(f20)))
            Controller_SetMotionEnding(*Actor_GetController(gameThing_AsPlayerChar(f20)), 1);
        break;
    case 0xD:
    case 0xE:
    case 0xF: {
        fn_8007F7A0(f20, type - 0xD, f);
        Mgr *f34 = fn_800531AC();
        if (f34 && f34->f78 && f34->f88)
            fn_8007F8C8(f34->f88, f20, f, value, extra);
        break;
    }
    case 0x10:
        break;
    case 0x14:
        break;
    case 0x52:
        if (value)
            f20->f30 &= ~2;
        else
            f20->f30 |= 2;
        break;
    case 0x5B: {
        Vector v38;
        Vector v48;
        if (!gameThing_IsPlayerChar(f20) || !Actor_GetController(gameThing_AsPlayerChar(f20)))
            break;
        Ent *f34 = Controller_GetTarget(Actor_GetController(gameThing_AsPlayerChar(f20)));
        if (!f34)
            break;
        if (!gameThing_IsActor(f34))
            break;
        Vector_Sub(&v38, fn_800B1724(*f34), fn_800B1724(*f20));
        v38.z = 0.0f;
        Vector_Normalize(&v38);
        Vector_AddScaled(&v48, fn_800B1724(*f34), &v38, -((float)value * 0.01f));
        v48.z += (float)extra * 0.01f;
        if (Vector_Distance(&v48, fn_800B1724(*f20)) > 3.0f)
            break;
        Vector v58;
        Vector_AddScaled(&v58, fn_800B1724(*f34), &v38, -((float)value * 0.005f));
        v58.z += (float)extra * 0.005f;
        if (fn_80048EBC(Actor_GetController(gameThing_AsPlayerChar(f20))->s22(), &v58, 0, fn_800B24AC(*f34), gameThing_AsPlayerChar(f20)->s21(), -0.11f, 0))
            break;
        if (fn_80048EBC(Actor_GetController(gameThing_AsPlayerChar(f20))->s22(), &v48, 0, fn_800B24AC(*f34), gameThing_AsPlayerChar(f20)->s21(), -0.11f, 0))
            break;
        Controller_StartTimedMove(*Actor_GetController(gameThing_AsPlayerChar(f20)), &v48, 0.1f);
        break;
    }
    case 0x5F: {
        Vector v38;
        Vector v48;
        if (!gameThing_IsPlayerChar(f20) || !Actor_GetController(gameThing_AsPlayerChar(f20)))
            break;
        Ent *f34 = Controller_GetTarget(Actor_GetController(gameThing_AsPlayerChar(f20)));
        if (!f34)
            break;
        gameThing_FacePoint(*f20, fn_800B1724(*f34));
        break;
    }
    case 0x5C: {
        Vector v38;
        if (!gameThing_IsPlayerChar(f20) || !Actor_GetController(gameThing_AsPlayerChar(f20)))
            break;
        Ent *f34 = Controller_GetTarget(Actor_GetController(gameThing_AsPlayerChar(f20)));
        if (!f34)
            break;
        Vector_Copy(&v38, fn_800B1724(*f20));
        v38.z = fn_800B1724(*f34)->z + (float)value * 0.001f;
        if (Vector_Distance(&v38, fn_800B1724(*f20)) > 1.0f)
            break;
        if (fn_80048EBC(Actor_GetController(gameThing_AsPlayerChar(f20))->s22(), &v38, 0, fn_800B24AC(*f34), gameThing_AsPlayerChar(f20)->s21(), -0.11f, 0))
            break;
        Controller_StartTimedMove(*Actor_GetController(gameThing_AsPlayerChar(f20)), &v38, 0.1f);
        break;
    }
    case 0x68:
        if (f20 && gameThing_IsActor(f20)) {
            if (Actor_GetController(gameThing_AsActor(f20)) && fn_800CD0EC(*Actor_GetController(gameThing_AsActor(f20))))
                Actor_GetController(gameThing_AsActor(f20))->s5(2);
            fn_80030930(gameThing_AsActor(f20), 0, 0, 0, 0.0f, 0, 0, 0, 1, 0.0f);
        }
        break;
    case 0x69:
        if (f20 && gameThing_IsPlayerChar(f20) && fn_80085AF0(gameThing_AsPlayerChar(f20)) && fn_8043B2C8(fn_80085AF0(gameThing_AsPlayerChar(f20))))
            Pad_Rumble((unsigned short)fn_8043B31C(fn_80085AF0(gameThing_AsPlayerChar(f20))),
                        (float)value / 100.0f < 1.0f ? (float)value / 100.0f : 1.0f, 0.0f, extra, 0);
        break;
    case 0x6A:
        if (f20 && gameThing_IsPlayerChar(f20) && fn_80085AF0(gameThing_AsPlayerChar(f20)) && fn_8043B2C8(fn_80085AF0(gameThing_AsPlayerChar(f20))))
            Pad_Rumble((unsigned short)fn_8043B31C(fn_80085AF0(gameThing_AsPlayerChar(f20))), 0.0f,
                        (float)value / 100.0f < 1.0f ? (float)value / 100.0f : 1.0f, extra, 0);
        break;
    case 0x6B:
        if (fn_8043289C(&lbl_80552110))
            fn_8003DBF0(fn_8043289C(&lbl_80552110), extra, (float)value / 100.0f, 0);
        break;
    case 0x72:
        if (gameThing_IsPlayerChar(f20)) {
            if (value)
                fn_80086410(gameThing_AsPlayerChar(f20));
            else
                fn_8008643C(gameThing_AsPlayerChar(f20));
        }
        break;
    case 0x6C:
        if (f20 && gameThing_HasModel(f20) && fn_8009AD80(gameThing_AsModel(f20)))
            fn_8043B244(fn_8009AD80(gameThing_AsModel(f20)), value);
        break;
    case 0x6D:
        if (f20 && gameThing_HasModel(f20) && fn_8009AD80(gameThing_AsModel(f20)))
            fn_8043B284(fn_8009AD80(gameThing_AsModel(f20)), value);
        break;
    default:
        break;
    }
}

extern "C" int fn_8005A534(unsigned int v)
{
    int id;
    v = (v - 1) <? 0x19;
    switch (v) {
    case 0 ... 9:
        id = v + 0x50;
        break;
    case 10:
        id = 0x62;
        break;
    case 11:
        id = 0x63;
        break;
    case 12:
        id = 0x64;
        break;
    case 13:
        id = 0x65;
        break;
    case 14:
        id = 0x66;
        break;
    case 15 ... 18:
        id = v + 0x4F;
        break;
    case 19:
        id = 0x47;
        break;
    case 20 ... 21:
        id = v + 0xD9;
        break;
    case 22:
        id = 0xF2;
        break;
    case 23:
        id = 0xF3;
        break;
    case 24:
        id = 0xF8;
        break;
    case 25:
        id = 0xF9;
        break;
    default:
        id = 0x50;
    }
    return id;
}

extern "C" void fn_8005A6A8(Src *from, Src *to, int type, float f, unsigned int value, int extra)
{
    if (fn_8043B208(from)) {
        switch (type) {
        case 0xD:
        case 0xE:
        case 0xF: {
            Mgr *mgr = fn_800531AC();
            if (mgr && mgr->f78 && mgr->f88)
                fn_8007F958(mgr->f88, f, value, extra);
            break;
        }
        default:
            break;
        }
    }
}

// .rodata 0x804871AC-0x804871F8: the static block of a shared header
__asm__(".section .rodata\n\t.type unused_rodata,@object\nunused_rodata:\n"
        "\t.4byte 0x3F800000, 0x00000000, 0x3F800000, 0x00000000, 0x3F800000\n"
        "\t.4byte 0x3F800000, 0x3F99999A, 0x3F4CCCCD, 0x40000000, 0x3F000000, 0x3F4CCCCD, 0x3F4CCCCD\n"
        "\t.4byte 0x3F800000, 0x3FA00000, 0x3F400000, 0x000007D0, 0x3F000000, 0x3FC00000, 0x00000000\n"
        "\t.size unused_rodata,0x4C\n\t.text");
