// Portal clippers: portals and mirrors against a view's screen rectangle (docs/entity.md row 4).

inline int sn_return_decl(int a) { return a; }

typedef unsigned short u16;

struct Vec2 {
    float x, y;
    Vec2() __asm__("Vec2_Init");
};

struct Rect {
    Vec2 min;
    Vec2 max; // +0x8
    Rect() __asm__("fn_8042EA08");
};

struct Point4 {
    float x, y, z, w;
    Point4() __asm__("fn_80430728");
};

struct Row {
    float x, y, z, w;
};

struct Portal;
struct Mirror;

struct View {
    char pad0[0x10];
    float dir[4]; // +0x10
    char pad20[0x10];
    Row pos; // +0x30
    char pad40[0x80];
    float mtx[16]; // +0xC0
    char pad100[0x1B0];
    u16 width; // +0x2B0
    u16 height;
    u16 left;
    u16 top;
    char pad2B8[0x14];
    float farZ; // +0x2CC
    char pad2D0[0x1C];
    float maxDot; // +0x2EC
};

extern int lbl_8066B9D0;

extern "C" {
int fn_80445A34(Portal *p);
void fn_80445A60(Portal *p, int stamp);
float *fn_80437960(Portal *p);
Point4 *fn_80445A08(Portal *p);
void fn_80445A88(Portal *p, int visible);
int fn_80445AD0(Portal *p);
int fn_80445B5C(Mirror *m);
void fn_80445BD0(Mirror *m, int stamp);
float *fn_80445B30(Mirror *m);
Point4 *fn_80445B08(Mirror *m);
void fn_80445B84(Mirror *m, int visible);
int fn_80445BA8(Mirror *m);
float Vector_Dot(float *a, float *b);
void Vec2_Set(Vec2 *v, float x, float y);
void Vec2_Copy(Vec2 *dst, const Vec2 *src);
void Vector_TransformPoint4(Point4 *out, Point4 *v, float *m);
float *fn_80433F10(Point4 *p);
float *fn_8042E7E4(Vec2 *v);
void fn_80445928(Point4 *dst, Point4 *src);
void fn_8044596C(Point4 *dst, Point4 *a, Point4 *b, float t);
void fn_80430858(View *view, Vec2 *v);
double fn_8016CBDC(double x); // floor
double ceil(double x);

int fn_800AACC0(Portal *self, View *view, Rect *in, Rect *out);
int fn_800AB5BC(Mirror *self, View *view, Rect *in, Rect *out);
int fn_800ABEB8(Rect *out, Rect *a, Rect *b);

int fn_800AA678(register Portal *self, View *view)
{
    if (fn_80445A34(self) != lbl_8066B9D0) {
        fn_80445A60(self, lbl_8066B9D0);
        float dist = fn_80437960(self)[0] * ((&view->pos)->x - fn_80445A08(self)->x)
            + fn_80437960(self)[1] * ((&view->pos)->y - fn_80445A08(self)->y)
            + fn_80437960(self)[2] * ((&view->pos)->z - fn_80445A08(self)->z);
        float dot = Vector_Dot(view->dir, fn_80437960(self));
        if (dist < -0.5f || dot > view->maxDot) {
            fn_80445A88(self, 0);
            return 0;
        }
        Rect out;
        Rect screen;
        Vec2_Set(&screen.min, view->left, view->top);
        Vec2_Set(&screen.max, (float)view->width + (float)view->left, (float)view->height + (float)view->top);
        if (!fn_800AACC0(self, view, &screen, &out)) {
            fn_80445A88(self, 0);
            return 0;
        }
        fn_80445A88(self, 1);
        return 1;
    } else {
        return fn_80445AD0(self);
    }
}

int fn_800AA99C(register Mirror *self, View *view)
{
    if (fn_80445B5C(self) != lbl_8066B9D0) {
        fn_80445BD0(self, lbl_8066B9D0);
        float dist = fn_80445B30(self)[0] * ((&view->pos)->x - fn_80445B08(self)->x)
            + fn_80445B30(self)[1] * ((&view->pos)->y - fn_80445B08(self)->y)
            + fn_80445B30(self)[2] * ((&view->pos)->z - fn_80445B08(self)->z);
        float dot = Vector_Dot(view->dir, fn_80445B30(self));
        if (dist < -0.5f || dot > view->maxDot) {
            fn_80445B84(self, 0);
            return 0;
        }
        Rect out;
        Rect screen;
        Vec2_Set(&screen.min, view->left, view->top);
        Vec2_Set(&screen.max, (float)view->width + (float)view->left, (float)view->height + (float)view->top);
        if (!fn_800AB5BC(self, view, &screen, &out)) {
            fn_80445B84(self, 0);
            return 0;
        }
        fn_80445B84(self, 1);
        return 1;
    } else {
        return fn_80445BA8(self);
    }
}

int fn_800AACC0(register Portal *self, View *view, Rect *in, Rect *out)
{
    Point4 verts[4];
    Point4 clipped[8];
    Point4 *poly = verts;
    float dist[5];
    Vec2 pts[8];
    unsigned int i;
    int count = 4;
    int behind = 0;
    int beyond = 0;
    Point4 *corners = fn_80445A08(self);
    float t;

    for (i = 0; i <= 3; i++) {
        Vector_TransformPoint4(&verts[i], &corners[i], view->mtx);
        dist[i] = fn_80433F10(&verts[i])[3] - 0.001f;
        if (dist[i] <= 0.0f) {
            behind++;
        }
        if (fn_80433F10(&verts[i])[3] > view->farZ) {
            beyond++;
        }
    }
    if (behind == 4 || beyond == 4) {
        return 0;
    }
    if (behind) {
        dist[4] = dist[0];
        count = 0;
        for (i = 0; i <= 3; i++) {
            if (dist[i] > 0.0f) {
                fn_80445928(&clipped[count], &verts[i]);
                count++;
                if (dist[i + 1] > 0.0f) {
                    continue;
                }
            } else if (dist[i + 1] <= 0.0f) {
                continue;
            }
            t = dist[i] / (dist[i] - dist[i + 1]);
            int next = (i + 1) & 3;
            fn_8044596C(&clipped[count], &verts[i], &verts[next], t);
            count++;
        }
        poly = clipped;
    } else {
        poly = verts;
    }
    Vec2_Copy(&out->max, &in->min);
    Vec2_Copy(&out->min, &in->max);
    for (i = 0; i < count; i++) {
        t = 1.0f / fn_80433F10(&poly[i])[3];
        fn_8042E7E4(&pts[i])[0] = t * fn_80433F10(&poly[i])[0];
        fn_8042E7E4(&pts[i])[1] = t * -fn_80433F10(&poly[i])[1];
        fn_80430858(view, &pts[i]);
        fn_8042E7E4(&pts[i])[0] += view->left;
        fn_8042E7E4(&pts[i])[1] += view->top;
        out->min.x = out->min.x < pts[i].x ? out->min.x : pts[i].x;
        out->min.y = out->min.y < pts[i].y ? out->min.y : pts[i].y;
        out->max.x = out->max.x > pts[i].x ? out->max.x : pts[i].x;
        out->max.y = out->max.y > pts[i].y ? out->max.y : pts[i].y;
    }
    Rect both;
    if (!fn_800ABEB8(&both, out, in)) {
        return 0;
    }
    *out = both;
    fn_8042E7E4(&out->min)[0] = fn_8016CBDC(fn_8042E7E4(&out->min)[0]);
    fn_8042E7E4(&out->min)[1] = fn_8016CBDC(fn_8042E7E4(&out->min)[1]);
    fn_8042E7E4(&out->max)[0] = ceil(fn_8042E7E4(&out->max)[0]);
    fn_8042E7E4(&out->max)[1] = ceil(fn_8042E7E4(&out->max)[1]);
    return 1;
}

int fn_800AB5BC(register Mirror *self, View *view, Rect *in, Rect *out)
{
    Point4 verts[4];
    Point4 clipped[8];
    Point4 *poly = verts;
    float dist[5];
    Vec2 pts[8];
    unsigned int i;
    int count = 4;
    int behind = 0;
    int beyond = 0;
    Point4 *corners = fn_80445B08(self);
    float t;

    for (i = 0; i <= 3; i++) {
        Vector_TransformPoint4(&verts[i], &corners[i], view->mtx);
        dist[i] = fn_80433F10(&verts[i])[3] - 0.001f;
        if (dist[i] <= 0.0f) {
            behind++;
        }
        if (fn_80433F10(&verts[i])[3] > view->farZ) {
            beyond++;
        }
    }
    if (behind == 4 || beyond == 4) {
        return 0;
    }
    if (behind) {
        dist[4] = dist[0];
        count = 0;
        for (i = 0; i <= 3; i++) {
            if (dist[i] > 0.0f) {
                fn_80445928(&clipped[count], &verts[i]);
                count++;
                if (dist[i + 1] > 0.0f) {
                    continue;
                }
            } else if (dist[i + 1] <= 0.0f) {
                continue;
            }
            t = dist[i] / (dist[i] - dist[i + 1]);
            int next = (i + 1) & 3;
            fn_8044596C(&clipped[count], &verts[i], &verts[next], t);
            count++;
        }
        poly = clipped;
    } else {
        poly = verts;
    }
    Vec2_Copy(&out->max, &in->min);
    Vec2_Copy(&out->min, &in->max);
    for (i = 0; i < count; i++) {
        t = 1.0f / fn_80433F10(&poly[i])[3];
        fn_8042E7E4(&pts[i])[0] = t * fn_80433F10(&poly[i])[0];
        fn_8042E7E4(&pts[i])[1] = t * -fn_80433F10(&poly[i])[1];
        fn_80430858(view, &pts[i]);
        fn_8042E7E4(&pts[i])[0] += view->left;
        fn_8042E7E4(&pts[i])[1] += view->top;
        out->min.x = out->min.x < pts[i].x ? out->min.x : pts[i].x;
        out->min.y = out->min.y < pts[i].y ? out->min.y : pts[i].y;
        out->max.x = out->max.x > pts[i].x ? out->max.x : pts[i].x;
        out->max.y = out->max.y > pts[i].y ? out->max.y : pts[i].y;
    }
    Rect both;
    if (!fn_800ABEB8(&both, out, in)) {
        return 0;
    }
    *out = both;
    fn_8042E7E4(&out->min)[0] = fn_8016CBDC(fn_8042E7E4(&out->min)[0]);
    fn_8042E7E4(&out->min)[1] = fn_8016CBDC(fn_8042E7E4(&out->min)[1]);
    fn_8042E7E4(&out->max)[0] = ceil(fn_8042E7E4(&out->max)[0]);
    fn_8042E7E4(&out->max)[1] = ceil(fn_8042E7E4(&out->max)[1]);
    return 1;
}

int fn_800ABEB8(register Rect *out, register Rect *a, register Rect *b)
{
    fn_8042E7E4(&out->min)[0] = fn_8042E7E4(&a->min)[0] > fn_8042E7E4(&b->min)[0] ? fn_8042E7E4(&a->min)[0] : fn_8042E7E4(&b->min)[0];
    fn_8042E7E4(&out->min)[1] = fn_8042E7E4(&a->min)[1] > fn_8042E7E4(&b->min)[1] ? fn_8042E7E4(&a->min)[1] : fn_8042E7E4(&b->min)[1];
    fn_8042E7E4(&out->max)[0] = fn_8042E7E4(&a->max)[0] < fn_8042E7E4(&b->max)[0] ? fn_8042E7E4(&a->max)[0] : fn_8042E7E4(&b->max)[0];
    fn_8042E7E4(&out->max)[1] = fn_8042E7E4(&a->max)[1] < fn_8042E7E4(&b->max)[1] ? fn_8042E7E4(&a->max)[1] : fn_8042E7E4(&b->max)[1];
    if (fn_8042E7E4(&out->min)[0] >= fn_8042E7E4(&out->max)[0] || fn_8042E7E4(&out->min)[1] >= fn_8042E7E4(&out->max)[1]) {
        return 0;
    }
    return 1;
}
}

__asm__(".section .rodata\n\t.float 1.0\n\t.float -1.0\n\t.float 0.01\n\t.balign 8\n\t.double 0\n\t.text"); // a header's constants (a guess), which no code loads
