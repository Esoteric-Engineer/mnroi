// The localization singleton's getter (docs/core.md row 19).

inline int sn_return_decl(int a) { return a; }

class Loc
{
public:
    char pad[0x220];
    Loc() __asm__("fn_8012EA1C");
};

extern "C" void fn_801ACE74(const char *name);
extern const char lbl_804829A8[]; // "Loc:Instance"
extern const char lbl_804829B8[]; // ""
extern Loc *lbl_8066BEEC;

extern "C" Loc *fn_80427400()
{
    if (!lbl_8066BEEC)
    {
        fn_801ACE74(lbl_804829A8);
        lbl_8066BEEC = new Loc;
        fn_801ACE74(lbl_804829B8);
    }
    return lbl_8066BEEC;
}
