// The localization singleton's getter (docs/core.md row 19).

inline int sn_return_decl(int a) { return a; }

class Loc
{
public:
    char pad[0x220];
    Loc() __asm__("fn_8012EA1C");
};

extern "C" void Mem_SetTag(const char *name);
extern const char lbl_804829A8[]; // "Loc:Instance"
extern const char lbl_804829B8[]; // ""
extern Loc *lbl_8066BEEC;

extern "C" Loc *Loc_Instance()
{
    if (!lbl_8066BEEC)
    {
        Mem_SetTag(lbl_804829A8);
        lbl_8066BEEC = new Loc;
        Mem_SetTag(lbl_804829B8);
    }
    return lbl_8066BEEC;
}
