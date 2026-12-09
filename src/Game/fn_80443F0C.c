// Broadcasts a call to every element of a list (count List_Count, element List_Get).
// Element and callee types are guesses; see docs/versus.md section 5, step 4.

extern int List_Count(void *list);
extern void *List_Get(void *list, int index);
extern void fn_804440B0(void *target, int a, int b, int c);
extern void fn_8044412C(void *target, int a, int b);

void fn_80443F0C(register void *list, register int a, register int b, register int c)
{
    void **item;
    int i;

    i = 0;
    while (i < List_Count(list))
    {
        item = List_Get(list, i);
        fn_804440B0(*item, a, b, c);
        i++;
    }
}

void fn_80443FA4(register void *list, register int a, register int b)
{
    void **item;
    int i;

    i = 0;
    while (i < List_Count(list))
    {
        item = List_Get(list, i);
        fn_8044412C(*item, a, b);
        i++;
    }
}
