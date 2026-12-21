// Common start for fn_800439B0 and fn_80043C5C: fills the clock record, then has fn_8003FE44 snapshot the participants in the active record list.

typedef struct {
    int a;              // +0x0
    float f;            // +0x4
} Pair;

typedef struct {
    int first;          // +0x0
    int second;         // +0x4
    unsigned int start; // +0x8
    int offset;         // +0xC
    unsigned int mask;  // +0x10
    unsigned int flags; // +0x14
    float f18;          // +0x18
    float f1C;          // +0x1C
    char pad20[0x8];
} Clock;

typedef struct {
    char pad0[0x8];
    unsigned int flags; // +0x8
} Holder;

typedef struct Rec {
    int handle;         // +0x0
    char pad4[0x8];
    unsigned int flags; // +0xC
    unsigned int mask;  // +0x10
    char pad14[0x20];
    void *list;         // +0x34
    Holder *holder;     // +0x38
    char pad3C[0x4];
    struct Rec *next;   // +0x40
} Rec;

typedef struct {
    char pad0[0x3F4];
    int target;         // +0x3F4
} Actor;

int fn_80435878(void *p);
int gameThing_IsActor(void *actor);
int fn_800466D8(void *actor, int *kind);
int fn_80045E9C(void *actor);
void fn_800481E8(void);
int gameThing_GetHandle(void *actor);
unsigned int Clock_GetGameMs(void *p);
float fn_80435650(void *p);
void Clock_SetGameScale(void *p, float a, float b);
void *gameThing_FromHandle(int id);
void fn_8003FE44(void *actor, int a, int b);
int gameThing_IsProp(void *actor);

extern char lbl_80552110[];
extern char lbl_80593BE8[];
extern Clock lbl_8053EF18[8];
extern Pair lbl_8053F254[3];
extern Pair lbl_8053F26C[3];
extern Pair lbl_8053F2CC[3][3];
extern Clock *lbl_8066B798;
extern Rec *lbl_8066B774;
extern int lbl_8066B79C;
extern int lbl_8066B784;
extern float lbl_8066B7A4;
extern int lbl_8066B788;
extern int lbl_8066B78C;
extern int lbl_8066B794;
extern int lbl_8066B7A0;
extern int lbl_8066B768;
extern int lbl_8066B7AC;

int fn_800444B0(Actor *self, int mode, unsigned int flags)
{
    int kind;
    Actor *actor;

    if (fn_80435878(lbl_80552110))
        return 0;
    if (!self || !gameThing_IsActor(self))
        return 0;
    if (mode)
        kind = 0;
    else if (!fn_800466D8(self, &kind))
        return 0;
    actor = self;
    if (!mode && fn_80045E9C(self))
        return 0;
    fn_800481E8();
    if (flags & 0x10) {
        Clock *clock = &lbl_8053EF18[0];
        clock->flags = 1;
        if (mode) {
            clock->first = gameThing_GetHandle(self);
            clock->second = 0;
        } else {
            clock->first = self->target;
            clock->second = gameThing_GetHandle(self);
        }
        clock->start = Clock_GetGameMs(lbl_80593BE8);
        lbl_8066B798 = clock;
    } else {
        return 0;
    }
    lbl_8066B79C = 1;
    lbl_8066B784 = 0;
    lbl_8066B7A4 = fn_80435650(lbl_80593BE8);
    if (mode)
        Clock_SetGameScale(lbl_80593BE8, lbl_8053F2CC[1][kind].f, 0.0f);
    else
        Clock_SetGameScale(lbl_80593BE8, lbl_8053F2CC[0][kind].f, 0.0f);
    lbl_8066B798->flags |= 0xC;
    lbl_8066B798->flags |= flags;
    if (lbl_8066B798->flags & 0x10)
        lbl_8066B798->f1C = 0.0f;
    else
        lbl_8066B798->f1C = lbl_8053F254[kind].f;
    lbl_8066B798->f18 = lbl_8053F26C[kind].f;
    lbl_8066B798->offset = 0;
    lbl_8066B788 = 0;
    lbl_8066B78C = 0;
    lbl_8066B794 = Clock_GetGameMs(lbl_80593BE8);
    {
        Rec *rec = lbl_8066B774;
        while (rec) {
            if (!rec->list) {
                rec = rec->next;
                continue;
            }
            if ((rec->flags & 1) && (rec->mask & lbl_8066B798->mask)) {
                void *other = gameThing_FromHandle(rec->handle);
                if (other) {
                    if (gameThing_IsActor(other)) {
                        if (gameThing_GetHandle(other) == lbl_8066B798->first || gameThing_GetHandle(other) == lbl_8066B798->second) {
                            fn_8003FE44(other, 0, 0);
                            rec->holder->flags |= 0x20;
                        }
                    } else if (gameThing_IsProp(other)) {
                        fn_8003FE44(other, 0, 0);
                        rec->holder->flags |= 0x20;
                        lbl_8066B788++;
                        rec->flags |= 0x40;
                    }
                }
            }
            rec = rec->next;
        }
    }
    if (mode) {
        lbl_8066B7A0 = 6;
    } else {
        lbl_8066B7A0 = 4;
        if (!lbl_8066B788 && !lbl_8066B78C)
            lbl_8066B7A0 = 5;
    }
    lbl_8066B768 = Clock_GetGameMs(lbl_80593BE8);
    lbl_8066B79C = 0;
    lbl_8066B7AC = 0;
    return 1;
}
