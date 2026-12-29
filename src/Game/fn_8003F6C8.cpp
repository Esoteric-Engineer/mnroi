// Steps a record against the clock: fn_80046B4C for each node timed in (last, now]; on expiry drops flags 0x40/0x1 and its count in lbl_8066B78C/lbl_8066B788.
// The role-index branch is in docs/versus.md section 4.3.

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

struct Node {
    unsigned int time;  // +0x0
    char pad4[0xBC];
    Node *next;         // +0xC0
    char padC4[0xC];
} __attribute__((aligned(8)));

struct Clock {
    char pad0[0x8];
    unsigned int start; // +0x8
    int offset;         // +0xC
};

struct Rec {
    int handle;          // +0x0
    int last;            // +0x4
    unsigned int until;  // +0x8
    unsigned int flags;  // +0xC
    char pad10[0x10];
    Vector pos;          // +0x20
    float radius;        // +0x30
    Node *list;          // +0x34
};

struct Tmpl {
    char pad0[0x44];
    int type; // +0x44
};

struct EObj {
    char d[0x3AC];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5(int mode); // vtable +0x30
};

extern char lbl_80552110[]; // the game-state object G
extern char lbl_80593BE8[];
extern Clock *lbl_8066B798;
extern int lbl_8066B788;
extern int lbl_8066B78C;

extern "C" {
unsigned int Clock_GetGameMs(void *p);
int gameThing_FromHandle(int handle);
void fn_80046B4C(int actor, Node *node, Rec *rec, int kind);
void *fn_800B1724(int actor);
void Vector_Sub(Vector *out, Vector *a, void *b);
void Vector_Copy(Vector *dst, Vector *src);
float fn_80434040(Vector *v);
float fn_800B2670(int actor);
void Vector_Normalize(Vector *v);
void *fn_800B1750(int actor);
float Vector_Dot(Vector *v, void *b);
void fn_80435530(Vector *v, float f);
void Physics_SetVelocity(int actor, Vector *v);
void gameThing_FacePoint(int actor, Vector *v);
int gameThing_IsActor(int actor);
int gameThing_AsActor(int actor);
Tmpl *fn_8009AF80(int x);
int Actor_GetController(int actor);
int fn_800C4D70(int ctl, int a, float f, int b);
int fn_80041CB8(int handle);
EObj *fn_80085954_obj(int actor) __asm__("Actor_GetController");
int fn_80085EEC(int actor);
int gameThing_IsProp(int actor);
void gameThing_Disable(int actor, int on);
void fn_80044988(void);
int fn_8009404C(void *g);
int fn_80432844(void *g);
int fn_80432870(void *g);
void fn_80092550(void *g, int x);

int fn_8003F6C8(Rec *p)
{
    unsigned int now = Clock_GetGameMs(lbl_80593BE8);
    int actor = gameThing_FromHandle(p->handle);
    if (!actor) {
        if (p->flags & 0x40) {
            p->flags &= ~0x40;
            if (p->flags & 0x20)
                lbl_8066B78C--;
            else
                lbl_8066B788--;
        }
        p->flags &= ~1;
        return 0;
    }
    int done = 0;
    Node *node = p->list;
    while (node) {
        int t = node->time + lbl_8066B798->offset;
        if (node->time < lbl_8066B798->start) {
            node = node->next;
            continue;
        }
        if (t > now)
            break;
        if (t > p->last) {
            fn_80046B4C(actor, node, p, 3);
            node = node->next;
            continue;
        }
        node = node->next;
        if (!node)
            done = 1;
    }
    if (p->flags & 0x80) {
        Vector v;
        Vector_Sub(&v, &p->pos, fn_800B1724(actor));
        Vector flat;
        Vector_Copy(&flat, &v);
        flat.z = 0.0f;
        float d = fn_80434040(&flat);
        d -= fn_800B2670(actor);
        Vector_Normalize(&v);
        if (d > 0.1f && Vector_Dot(&v, fn_800B1750(actor)) > 0.0f) {
            fn_80435530(&v, p->radius);
            Physics_SetVelocity(actor, &v);
            gameThing_FacePoint(actor, &p->pos);
        }
    }
    p->last = now;
    int hit = 0;
    if (done && gameThing_IsActor(actor)) {
        int x = gameThing_AsActor(actor);
        Tmpl *y = fn_8009AF80(x);
        if (y) {
            int type = y->type;
            if (type == 0xb || type == 0xac || type == 0xb3) {
                int ctl = Actor_GetController(x);
                if (ctl && fn_800C4D70(ctl, 0, 0.0f, 0))
                    hit = 1;
            }
        }
    }
    if (now >= p->until || hit) {
        if (done) {
            if (gameThing_IsActor(actor) && !fn_80041CB8(p->handle)) {
                int a = actor;
                EObj *b = fn_80085954_obj(a);
                if (b) {
                    if (fn_80085EEC(a))
                        b->s5(1);
                    else
                        b->s5(2);
                }
            }
            if (p->flags & 0x40) {
                if (gameThing_IsActor(actor))
                    lbl_8066B78C--;
                else
                    lbl_8066B788--;
                p->flags &= ~0x40;
            }
            p->flags &= ~1;
            if ((p->flags & 0x200) && gameThing_IsProp(actor))
                gameThing_Disable(actor, 1);
            if (lbl_8066B78C == 0) {
                fn_80044988();
                if (!fn_8009404C(lbl_80552110) && (fn_80432844(lbl_80552110) || fn_80432870(lbl_80552110)))
                    fn_80092550(lbl_80552110, 0);
            }
        }
    }
    return 1;
}
}
