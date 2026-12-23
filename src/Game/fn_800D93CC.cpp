// Combat states: the combat log, Melee, DiveAttack, Block, hits, reactions, Ranged, Strafe, Prone, Dodge and the
// attack volumes (docs/combat.md rows 2-11).

inline int sn_return_decl(int a) { return a; }

// .rodata 0x8048D350-0x8048D5A0: only "invalid" is read
__asm__(".section .rodata\n\t.balign 8\n\t.type font_names,@object\nfont_names:\n"
        "\t.asciz \"UI/eafont0\"\n\t.balign 4\n"
        "\t.asciz \"UI/eafont1\"\n\t.balign 4\n"
        "\t.asciz \"UI/eafont3\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt0\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt1\"\n\t.balign 4\n"
        "\t.asciz \"UI/eabefnt3\"\n\t.balign 4\n"
        "\t.asciz \"Eurostile LT Std\"\n\t.balign 4\n"
        "\t.asciz \"Eurostile LT Std Condensed\"\n\t.balign 4\n"
        "\t.asciz \"EAS SansCondensed\"\n\t.balign 4\n"
        "\t.size font_names,0x8C\n"
        "\t.type invalid_name,@object\ninvalid_name:\n\t.asciz \"invalid\"\n\t.size invalid_name,8\n"
        "\t.type debris_names,@object\ndebris_names:\n"
        "\t.asciz \"[MESHTYPEFLASH]\"\n\t.balign 4\n"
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
        "\t.size debris_names,0x1BC\n\t.text");

class Ent
{
public:
    int f0;
};

class ActorBase : public Ent
{
public:
    char pad4[0xF8];
    char name[0x9C]; // +0xFC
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
    virtual void s54(); // vtable +0x1B8
};

class Controller // 0x3B0 bytes
{
public:
    char pad0[0x398];
    Handle *f398;
    Handle *f39C;
};

struct Projectile {
    char pad0[0xBC];
    char name[4]; // +0xBC
};

struct LogLine {
    char text[0x60];
    int f60;
    unsigned int color; // +0x64
};

extern "C" {
extern const char invalid_name[];
extern char *lbl_8054F1F0[0x174]; // motion-state names, by motion id
extern LogLine lbl_80552C00[10];
extern void *lbl_8066BA88;        // log file
extern unsigned int lbl_8066BA8C; // next slot
extern unsigned int lbl_8066BA90; // oldest slot
extern unsigned int lbl_8066BA94; // count
extern int lbl_8066BA98;          // enabled
extern void *lbl_8066D6DC;        // the overlay text object (docs/versus.md section 6)

int sprintf(char *dst, const char *fmt, ...);
char *strncpy(char *dst, const char *src, unsigned int n);
void stdFile_Printf(void *file, const char *fmt, ...);
ActorBase *Controller_GetActor(void *self);
Handle *fn_80393B28(Ent &actor, Handle *h);
int fn_800B91D0(void *self, const char *s, float x, float y, unsigned int color, int a, int font, int b);
int fn_800FE284(int index);
void fn_80101188(void *text, float height);

void fn_800D9E7C(const char *text, unsigned int color);

void fn_800D93CC(void)
{
    lbl_8066BA8C = 0;
    lbl_8066BA90 = 0;
    lbl_8066BA94 = 0;
    lbl_8066BA98 = 0;
}

void fn_800D9408(ActorBase *a, ActorBase *b, const char *what, const char *detail, unsigned int color)
{
    const char *from = "*nobody*";
    const char *to = "*nobody*";
    char buf[0x100];
    if (a)
        from = a->name;
    if (b)
        to = b->name;
    if (detail && what)
        sprintf(buf, "%s->%s: %s (%s)", from, to, what, detail);
    else if (what)
        sprintf(buf, "%s->%s: %s", from, to, what);
    else
        sprintf(buf, "%s->%s:", from, to);
    fn_800D9E7C(buf, color);
}

void fn_800D9538(ActorBase *actor, int motion, float dmg, int flags, int react)
{
    char buf[0x100];
    sprintf(buf, "ATTACK %s: %s, dmg=%d, dmgFlags=0x%x, react=%s", actor ? actor->name : "*nobody*",
            lbl_8054F1F0[motion] ? lbl_8054F1F0[motion] : invalid_name, (unsigned int)dmg, flags,
            lbl_8054F1F0[react] ? lbl_8054F1F0[react] : invalid_name);
    fn_800D9E7C(buf, 0xFFFF4040);
}

void fn_800D96A0(ActorBase *victim, ActorBase *thrower, ActorBase *prop, float dmg, int flags, int react)
{
    char buf[0x100];
    sprintf(buf, "PROPHIT %s: %s thrown by %s, dmg=%.1f, dmgFlags=0x%x, react=%s", victim ? victim->name : "*nobody*",
            prop ? prop->name : "*noprop*", thrower ? thrower->name : "*nobody*", dmg, flags,
            lbl_8054F1F0[react] ? lbl_8054F1F0[react] : invalid_name);
    fn_800D9E7C(buf, 0xFFFF4040);
}

void fn_800D97D0(ActorBase *victim, Projectile *projectile, ActorBase *shooter, float dmg)
{
    char buf[0x100];
    sprintf(buf, "PROJECTILE %s: %s fired by %s, dmg=%.1f", victim ? victim->name : "*nobody*",
            projectile ? projectile->name : "UNKNOWN", shooter ? shooter->name : "*nobody*", dmg);
    fn_800D9E7C(buf, 0xFFFF4040);
}

void fn_800D98B0(ActorBase *actor, float dmg, float strength, int super)
{
    char buf[0x100];
    if (super)
        sprintf(buf, "SUPERBLOCK %s: damage=%.0f", actor ? actor->name : "*nobody*", dmg);
    else
        sprintf(buf, "BLOCK %s: damage=%.0f < blockStr=%.0f", actor ? actor->name : "*nobody*", dmg, strength);
    fn_800D9E7C(buf, 0xFF80FF80);
}

void fn_800D99AC(ActorBase *actor, int motion)
{
    char buf[0x100];
    sprintf(buf, "HITREACT %s: %s", actor ? actor->name : "*nobody*",
            lbl_8054F1F0[motion] ? lbl_8054F1F0[motion] : invalid_name);
    fn_800D9E7C(buf, 0xFF8080FF);
}

void fn_800D9A74(ActorBase *actor, Ent *src, float dmg, float stamina, float health, int type, float armour, unsigned int kind)
{
    char buf[0x100];
    const char *name = "*nobody*";
    if (actor)
        name = actor->name;
    if (dmg == 0.0f)
        return;
    switch (kind) {
    case 1:
        sprintf(buf, "MELEEDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 2:
        sprintf(buf, "PROJECTILEDMG %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 7:
        sprintf(buf, "IMPACTDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    case 3:
    case 4:
        sprintf(buf, "EFFECTDAMAGE %s: Amt=%.0f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    default:
        sprintf(buf, "DAMAGE %s: Amt=%0.f, Type=%d, Arm=%.0f%%, Hlth -%.1f, Stm -%.1f", name, dmg, type, (1.0f - armour) * 100.0f, health, stamina);
        break;
    }
    fn_800D9E7C(buf, 0xFF40FF40);
}

void fn_800D9D68(ActorBase *victim, const char *effect, ActorBase *cause, float dmg, float radius, float maxRadius, float lerp, int unused)
{
    char buf[0x100];
    sprintf(buf, "EFFECTDMG %s: Effect=%s, BaseDmg=%.1f, Cause=%s, Radius=%.1f, MaxRadius=%f, DmgLerp=%f",
            victim ? victim->name : "nobody", effect ? effect : invalid_name, dmg, cause ? cause->name : "UNKNOWN",
            radius, maxRadius, lerp);
    fn_800D9E7C(buf, 0xFFFF4040);
}

void fn_800D9E7C(const char *text, unsigned int color)
{
    if (lbl_8066BA98) {
        LogLine *line = &lbl_80552C00[lbl_8066BA8C];
        strncpy(line->text, text, sizeof(line->text));
        line->text[sizeof(line->text) - 1] = 0;
        line->color = color;
        lbl_8066BA94++;
        if (++lbl_8066BA8C >= 10)
            lbl_8066BA8C = 0;
        if (lbl_8066BA94 >= 10)
            lbl_8066BA90 = lbl_8066BA8C;
        else
            lbl_8066BA90 = 0;
    }
    if (lbl_8066BA88)
        stdFile_Printf(lbl_8066BA88, "%s\r\n", text);
}

void fn_800D9F74(void)
{
    if (!lbl_8066BA98)
        return;
    unsigned int n = lbl_8066BA94 > 10 ? 10 : lbl_8066BA94;
    unsigned int slot = lbl_8066BA90;
    for (unsigned int i = 0; i < n; i++) {
        LogLine *line = &lbl_80552C00[slot];
        fn_80101188(lbl_8066D6DC, 15.0f);
        fn_800B91D0(&lbl_8066D6DC, line->text, 51.0f, i * 14.0f + 31.0f, 0xFF000000, 0, fn_800FE284(5), 0);
        fn_800B91D0(&lbl_8066D6DC, line->text, 50.0f, i * 14.0f + 30.0f, line->color, 0, fn_800FE284(5), 0);
        if (++slot >= 10)
            slot = 0;
    }
}

void fn_800DA134(register Controller *self)
{
    if (self->f398) {
        if (self->f398 = fn_80393B28(*Controller_GetActor(self), self->f398)) {
            self->f398->s54();
            self->f398 = 0;
        }
    }
    if (self->f39C) {
        if (self->f39C = fn_80393B28(*Controller_GetActor(self), self->f39C)) {
            self->f39C->s54();
            self->f39C = 0;
        }
    }
}
}

// .rodata 0x8048D8CC, which nothing references; "wa" follows it
__asm__(".section .rodata\n\t.type unused_log,@object\nunused_log:\n\t.asciz \"log\"\n\t.size unused_log,4\n\t.text");
