// Two wrapping counters (docs/core.md row 19).

extern int lbl_8066B600;
extern int lbl_8066C5AC;

extern "C" void fn_8043105C()
{
    if (++lbl_8066B600 == 0)
        lbl_8066B600 = 1;
    if (++lbl_8066C5AC == 0)
        lbl_8066C5AC = 1;
}
