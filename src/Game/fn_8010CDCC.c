// Voice: plays an actor's voice event (fn_8010CDCC) and the target-less variant (fn_8010D050). docs/characters.md section 5.

extern char lbl_80567720[];
extern int lbl_8066F04C;
extern int lbl_8066F050;
extern int lbl_8066F054;
extern int lbl_8066F058;
extern int lbl_8066F060;
extern int lbl_8066F064;

int fn_800B1168(void *self);
int fn_8009ABEC(void *self);
int fn_801155A8(int bank);
int fn_801154D8(int bank, int event);
void fn_80115308(int bank, int event, int arg);
int gameThing_GetHandle(void *self);
int fn_80114950(int a, int b);
int gameThing_HasModel(void *c);
int gameThing_IsPlayerChar(void *c);
void *gameThing_AsModel(void *c);
void *gameThing_AsPlayerChar(void *c);
void *Actor_GetController(void *p);
int fn_800CCA08(void *p);
int Controller_IsPowered(void *p);
int Controller_IsBlocking(void *p);
void fn_80115154(int bank, int event);
void fn_800B0958(void *self, void *rec);

int fn_8010CDCC(register void *self, int event, void *target, int a3, int a4, int a5, int a6)
{
    int dead = 0;
    int voice;
    void *p;

    if (fn_800B1168(self)) {
        return 0;
    }
    if (event == 0 && fn_801155A8(fn_8009ABEC(self))) {
        voice = fn_80114950(gameThing_GetHandle(self), fn_8009ABEC(self));
    }
    if (!fn_801154D8(fn_8009ABEC(self), event)) {
        return 1;
    }
    voice = fn_8009ABEC(self);
    if (target && gameThing_HasModel(target)) {
        if (gameThing_IsPlayerChar(target) && fn_8009ABEC(gameThing_AsModel(target)) == 0x11) {
            p = Actor_GetController(gameThing_AsPlayerChar(target));
            if (fn_800CCA08(p) || Controller_IsPowered(p)) {
                lbl_8066F060 = 0;
            }
        } else if (fn_8009ABEC(self) == 0x11) {
            voice = 4;
        }
    } else if (fn_8009ABEC(self) == 0x11) {
        voice = 4;
    }
    lbl_8066F04C = gameThing_GetHandle(self);
    fn_800B0958(self, lbl_80567720);
    lbl_8066F058 = a3;
    lbl_8066F054 = 0;
    lbl_8066F050 = voice;
    lbl_8066F064 = a4;
    if (target && gameThing_HasModel(target)) {
        lbl_8066F054 = fn_8009ABEC(gameThing_AsModel(target));
    }
    fn_80115308(fn_8009ABEC(self), event, a5);
    return 1;
}

int fn_8010D050(register void *self, int event, int bank, int a2, int a3, void *target, int a5)
{
    int dead = 0;
    void *p;

    if (fn_800B1168(self)) {
        return 0;
    }
    if (!fn_801154D8(bank, event)) {
        return 1;
    }
    lbl_8066F04C = gameThing_GetHandle(self);
    fn_800B0958(self, lbl_80567720);
    lbl_8066F058 = a3;
    lbl_8066F064 = a2;
    lbl_8066F054 = 0;
    lbl_8066F050 = fn_8009ABEC(self);
    lbl_8066F060 = 0;
    if (target && gameThing_HasModel(target)) {
        lbl_8066F054 = fn_8009ABEC(gameThing_AsModel(target));
        if (gameThing_IsPlayerChar(target)) {
            p = Actor_GetController(gameThing_AsPlayerChar(target));
            if (fn_800CCA08(p) && lbl_8066F054 != 0x11) {
                lbl_8066F060 = 3;
            } else if (Controller_IsBlocking(p)) {
                lbl_8066F060 = 1;
            } else if (Controller_IsPowered(p) && lbl_8066F054 != 0x11) {
                lbl_8066F060 = 2;
            }
        }
    }
    fn_80115154(bank, event);
    return 1;
}
