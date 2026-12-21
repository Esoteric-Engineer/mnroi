// Same state machine as fn_8045336C over the eleventh callee set (docs/versus.md section 5, row 2).
typedef struct Record {
    void *owner; // +0x0
    char pad0[0x1C];
    int source; // +0x20
    char pad1[0x8];
    int handle; // +0x2C
    int state; // +0x30
    char pad2[0x18];
    int free; // +0x4C
    char pad3[0x10];
} Record __attribute__((aligned(8)));

typedef struct Actor {
    char pad[0x168];
    int link; // +0x168
} Actor;

typedef struct Cursor {
    char pad[0x14];
    int index; // +0x14
} Cursor;

extern Record lbl_80567760[];
extern Cursor lbl_80568DB0;
extern int lbl_8066BD04;
extern int lbl_8066BD14;
extern int lbl_8066BD18;

extern Actor *gameThing_FromHandle(int handle);
extern int gameThing_IsRemoved(Actor *actor);
extern void fn_80115154(int handle, int mode);
extern int fn_804597F8(Actor *actor, int index);
extern void *fn_80459710(int handle, int index);
extern void fn_804599E0(void *owner, Actor *actor, int index);
extern void fn_80455E4C(void *owner);
extern void fn_80453744(int index);
extern void fn_80453808(int index);
extern int fn_8045385C(Actor *actor, int index);
extern int fn_8045390C(Actor *actor, int index);

void fn_804539BC(void)
{
    int index;
    int word;
    Actor *actor;
    void *owner;
    index = ((Cursor *)&lbl_80568DB0)->index;
    word = lbl_80567760[index].source;
    actor = gameThing_FromHandle(word);
    if (lbl_80567760[index].state == 3 || actor == 0 || gameThing_IsRemoved(actor) != 0)
    {
        fn_80453744(index);
        fn_80115154(lbl_80567760[index].handle, 7);
        return;
    }
    if (fn_804597F8(actor, index) == 0)
    {
        fn_80453744(index);
        if (actor)
        {
            actor->link = 0;
        }
        return;
    }
    if (lbl_8066BD04 == 0 || lbl_8066BD14 != 0)
    {
        if (lbl_80567760[index].free == 0)
        {
            fn_80453808(index);
        }
    }
    else if (lbl_80567760[index].free == 0 && fn_8045385C(actor, index) != 0)
    {
        fn_80453808(index);
    }
    else if (lbl_80567760[index].free != 0 && fn_8045390C(actor, index) != 0)
    {
        lbl_80567760[index].state = 0;
        lbl_80567760[index].free = 0;
    }
    if (lbl_80567760[index].free == 0)
    {
        if (lbl_80567760[index].state == 0)
        {
            if (lbl_8066BD18 != 0)
            {
                lbl_80567760[index].owner = fn_80459710(lbl_80567760[index].handle, index);
                lbl_80567760[index].state = 1;
            }
            return;
        }
        if (lbl_80567760[index].state == 1)
        {
            owner = lbl_80567760[index].owner;
            fn_804599E0(owner, actor, index);
            fn_80455E4C(owner);
            return;
        }
        fn_80453744(index);
        if (actor)
        {
            actor->link = 0;
        }
    }
    else
    {
    }
}
