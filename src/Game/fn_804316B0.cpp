// Roster and unlockable flag setters (docs/core.md row 19).

inline int sn_return_decl(int a) { return a; }

struct CharacterRecord
{
    char pad[0x48];
    int f48;
};

struct Record44
{
    char pad[0x40];
    int f40;
};

extern "C" CharacterRecord *fn_80431CCC(int index, int remap, int alt);
extern Record44 lbl_804CB14C[];

extern "C" void fn_804316B0(register int on)
{
    int i;
    for (i = 0; i <= 0x13; i++)
    {
        CharacterRecord &rec = *fn_80431CCC(i, 0, 0);
        rec.f48 = on;
    }
}

extern "C" void fn_80431728(register int on)
{
    int i;
    for (i = 0; i <= 6; i++)
        lbl_804CB14C[i].f40 = on;
}
