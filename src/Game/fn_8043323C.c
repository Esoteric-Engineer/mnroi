// Calls fn_80433884 on the Link of every entry of the list at r3 (Entry layout: Game/fn_80433058.cpp).

extern int List_Count(void *list);
extern void *List_Get(void *list, int index);
extern void fn_80433884(void *link, int flag);

typedef struct Entry {
    void *link; // +0x0
    int value;  // +0x4
} Entry;

void fn_8043323C(register void *list, register int flag)
{
    Entry *e;
    int i = 0;
    while (i < List_Count(list)) {
        e = (Entry *)List_Get(list, i);
        fn_80433884(e->link, flag);
        i++;
    }
}
