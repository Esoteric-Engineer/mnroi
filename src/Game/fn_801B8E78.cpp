// View frustum: built from a camera matrix, tested against boxes and spheres (docs/core.md row 11).
// .rodata 0x8049E9A8-0x8049E9B8.

class Vector
{
public:
    float x;
    float y;
    float z;
    float w;
    Vector();
} __attribute__((aligned(8)));

class Mat4
{
public:
    Vector row[4];
    Mat4() __asm__("fn_8042D7B0");
};

struct Box
{
    Vector v[2]; // min, max
};

struct Rect
{
    float x0;
    float y0;
    float x1;
    float y1;
};

class Frustum
{
public:
    Vector pts[5]; // eye, then the far corners
    char pad[0x30];
    Vector planes[6]; // +0x80, w the distance
};

extern "C" {
float Vector_Dot(Vector *a, Vector *b);
void Vector_Copy(Vector *dst, Vector *src);
void Vector_Negate(Vector *dst, Vector *src);
void Vector_AddTo(Vector *dst, Vector *src);
void Vector_AddScaled(Vector *out, Vector *a, Vector *b, float s);
void Vector_Scale(Vector *out, Vector *v, float s);
void Vector_AddScaledTo(Vector *a, Vector *b, float s);
void Vector_Cross(Vector *out, Vector *a, Vector *b);
void Vector_Normalize(Vector *v);
void fn_80435530(Vector *v, float s);
void fn_80434368(Vector *out, Vector *v, Mat4 *m);
void fn_80434420(Mat4 *dst, Mat4 *src);
void fn_80436100(Vector *v, Mat4 *m);
}

inline int sn_return_decl(int a) { return a; }

extern "C" unsigned char fn_801B8E78(register Frustum *self, Box *box)
{
    unsigned char result = 0x40;
    Vector *pl = self->planes;
    Box *b = box;
    Vector unused;
    Vector p;
    Vector n;
    unsigned int i;

    for (i = 0; i < 6; i++, pl++) {
        int s = pl->x > 0.0f;
        p.x = b->v[s].x;
        n.x = b->v[s ? 0 : 1].x;
        s = pl->y > 0.0f;
        p.y = b->v[s].y;
        n.y = b->v[s ? 0 : 1].y;
        s = pl->z > 0.0f;
        p.z = b->v[s].z;
        n.z = b->v[s ? 0 : 1].z;
        if (Vector_Dot(pl, &p) < pl->w) {
            return 0;
        }
        if (Vector_Dot(pl, &n) < pl->w) {
            result = 0x3F;
        }
    }
    return result;
}

extern "C" unsigned char fn_801B90A8(register Frustum *self, Box *box, Mat4 *m)
{
    unsigned char result = 0x40;
    Mat4 inv;
    fn_80434420(&inv, m);
    Vector *pl = self->planes;
    Box *b = box;
    Vector nrm;
    Vector p;
    Vector n;
    unsigned int i;

    for (i = 0; i < 6; i++, pl++) {
        fn_80434368(&nrm, pl, &inv);
        int s = nrm.x > 0.0f;
        p.x = b->v[s].x;
        n.x = b->v[s ? 0 : 1].x;
        s = nrm.y > 0.0f;
        p.y = b->v[s].y;
        n.y = b->v[s ? 0 : 1].y;
        s = nrm.z > 0.0f;
        p.z = b->v[s].z;
        n.z = b->v[s ? 0 : 1].z;
        fn_80436100(&p, m);
        if (Vector_Dot(pl, &p) < pl->w) {
            return 0;
        }
        fn_80436100(&n, m);
        if (Vector_Dot(pl, &n) < pl->w) {
            result = 0x3F;
        }
    }
    return result;
}

extern "C" int fn_801B9324(register Frustum *self, Vector *c, float r)
{
    Vector *pl = self->planes;
    unsigned int i;

    for (i = 0; i < 6; i++, pl++) {
        if (Vector_Dot(pl, c) + r < pl->w) {
            return 0;
        }
    }
    return 1;
}

extern "C" void fn_801B93D0(register Frustum *self, Mat4 *cam, float dist, float hw, float hh, float near, float far)
{
    Vector eye;
    Vector_Copy(&eye, &cam->row[3]);
    Vector_Copy(&self->planes[0], &cam->row[1]);
    self->planes[0].w = Vector_Dot(&self->planes[0], &eye) + near;
    Vector_Negate(&self->planes[1], &self->planes[0]);
    self->planes[1].w = Vector_Dot(&self->planes[1], &eye) - far;

    Vector c;
    Vector a;
    Vector b;
    Vector d;
    Vector e;
    Vector_Scale(&c, &cam->row[1], dist);
    Vector_AddScaled(&a, &c, &cam->row[2], hw);
    Vector_AddScaled(&b, &c, &cam->row[2], -hw);
    Vector_AddScaled(&d, &c, &cam->row[0], -hh);
    Vector_AddScaled(&e, &c, &cam->row[0], hh);

    Vector_Cross(&self->planes[2], &d, &cam->row[2]);
    Vector_Normalize(&self->planes[2]);
    self->planes[2].w = Vector_Dot(&self->planes[2], &eye);
    Vector_Cross(&self->planes[3], &cam->row[2], &e);
    Vector_Normalize(&self->planes[3]);
    self->planes[3].w = Vector_Dot(&self->planes[3], &eye);
    Vector_Cross(&self->planes[4], &a, &cam->row[0]);
    Vector_Normalize(&self->planes[4]);
    self->planes[4].w = Vector_Dot(&self->planes[4], &eye);
    Vector_Cross(&self->planes[5], &cam->row[0], &b);
    Vector_Normalize(&self->planes[5]);
    self->planes[5].w = Vector_Dot(&self->planes[5], &eye);

    Vector_Copy(&self->pts[0], &eye);
    Vector_AddScaled(&self->pts[1], &a, &cam->row[0], hh);
    Vector_Normalize(&self->pts[1]);
    fn_80435530(&self->pts[1], far / Vector_Dot(&self->pts[1], &cam->row[1]));
    Vector_AddTo(&self->pts[1], &eye);
    Vector_AddScaled(&self->pts[2], &a, &cam->row[0], -hh);
    Vector_Normalize(&self->pts[2]);
    fn_80435530(&self->pts[2], far / Vector_Dot(&self->pts[2], &cam->row[1]));
    Vector_AddTo(&self->pts[2], &eye);
    Vector_AddScaled(&self->pts[3], &b, &cam->row[0], hh);
    Vector_Normalize(&self->pts[3]);
    fn_80435530(&self->pts[3], far / Vector_Dot(&self->pts[3], &cam->row[1]));
    Vector_AddTo(&self->pts[3], &eye);
    Vector_AddScaled(&self->pts[4], &b, &cam->row[0], -hh);
    Vector_Normalize(&self->pts[4]);
    fn_80435530(&self->pts[4], far / Vector_Dot(&self->pts[4], &cam->row[1]));
    Vector_AddTo(&self->pts[4], &eye);
}

extern "C" void fn_801B9888(register Frustum *self, Mat4 *cam, float dist, float hw, float hh, const Rect *rect, float near, float far)
{
    Vector eye;
    Vector_Copy(&eye, &cam->row[3]);
    Vector_Copy(&self->planes[0], &cam->row[1]);
    self->planes[0].w = Vector_Dot(&self->planes[0], &eye) + near;
    Vector_Negate(&self->planes[1], &self->planes[0]);
    self->planes[1].w = Vector_Dot(&self->planes[1], &eye) - far;

    Vector c;
    Vector a;
    Vector b;
    Vector d;
    Vector e;
    Vector_Scale(&c, &cam->row[1], dist);
    Vector_AddScaled(&a, &c, &cam->row[2], hw - rect->y0);
    Vector_AddScaled(&b, &c, &cam->row[2], hw - rect->y1);
    Vector_AddScaled(&d, &c, &cam->row[0], -(hh - rect->x0));
    Vector_AddScaled(&e, &c, &cam->row[0], rect->x1 - hh);

    Vector_Cross(&self->planes[2], &d, &cam->row[2]);
    Vector_Normalize(&self->planes[2]);
    self->planes[2].w = Vector_Dot(&self->planes[2], &eye);
    Vector_Cross(&self->planes[3], &cam->row[2], &e);
    Vector_Normalize(&self->planes[3]);
    self->planes[3].w = Vector_Dot(&self->planes[3], &eye);
    Vector_Cross(&self->planes[4], &a, &cam->row[0]);
    Vector_Normalize(&self->planes[4]);
    self->planes[4].w = Vector_Dot(&self->planes[4], &eye);
    Vector_Cross(&self->planes[5], &cam->row[0], &b);
    Vector_Normalize(&self->planes[5]);
    self->planes[5].w = Vector_Dot(&self->planes[5], &eye);

    Vector_Copy(&self->pts[0], &eye);
    Vector_AddScaled(&self->pts[1], &a, &cam->row[0], hh);
    Vector_Normalize(&self->pts[1]);
    fn_80435530(&self->pts[1], far / Vector_Dot(&self->pts[1], &cam->row[1]));
    Vector_AddTo(&self->pts[1], &eye);
    Vector_AddScaled(&self->pts[2], &a, &cam->row[0], -hh);
    Vector_Normalize(&self->pts[2]);
    fn_80435530(&self->pts[2], far / Vector_Dot(&self->pts[2], &cam->row[1]));
    Vector_AddTo(&self->pts[2], &eye);
    Vector_AddScaled(&self->pts[3], &b, &cam->row[0], hh);
    Vector_Normalize(&self->pts[3]);
    fn_80435530(&self->pts[3], far / Vector_Dot(&self->pts[3], &cam->row[1]));
    Vector_AddTo(&self->pts[3], &eye);
    Vector_AddScaled(&self->pts[4], &b, &cam->row[0], -hh);
    Vector_Normalize(&self->pts[4]);
    fn_80435530(&self->pts[4], far / Vector_Dot(&self->pts[4], &cam->row[1]));
    Vector_AddTo(&self->pts[4], &eye);
}

extern "C" void fn_801B9D78(register Frustum *self, Mat4 *cam, float far, float hw, float hh)
{
    Vector eye;
    Vector_Copy(&eye, &cam->row[3]);
    Vector_Copy(&self->planes[0], &cam->row[1]);
    self->planes[0].w = Vector_Dot(&self->planes[0], &eye);
    Vector_Negate(&self->planes[1], &self->planes[0]);
    self->planes[1].w = Vector_Dot(&self->planes[1], &eye) - far;
    Vector_Copy(&self->planes[2], &cam->row[0]);
    self->planes[2].w = Vector_Dot(&self->planes[2], &eye) - hw;
    Vector_Negate(&self->planes[3], &cam->row[0]);
    self->planes[3].w = Vector_Dot(&self->planes[3], &eye) - hw;
    Vector_Negate(&self->planes[4], &cam->row[2]);
    self->planes[4].w = Vector_Dot(&self->planes[4], &eye) - hh;
    Vector_Copy(&self->planes[5], &cam->row[2]);
    self->planes[5].w = Vector_Dot(&self->planes[5], &eye) - hh;

    Vector_AddScaled(&self->pts[0], &eye, &cam->row[2], hh);
    Vector_AddScaledTo(&self->pts[0], &cam->row[0], hw);
    Vector_AddScaled(&self->pts[1], &eye, &cam->row[2], hh);
    Vector_AddScaledTo(&self->pts[1], &cam->row[0], -hw);
    Vector_AddScaled(&self->pts[2], &eye, &cam->row[2], -hh);
    Vector_AddScaledTo(&self->pts[2], &cam->row[0], -hw);
    Vector_AddScaled(&self->pts[3], &eye, &cam->row[2], -hh);
    Vector_AddScaledTo(&self->pts[3], &cam->row[0], hw);
    Vector_AddScaledTo(&self->pts[3], &cam->row[1], far);
    Vector_AddScaled(&self->pts[4], &eye, &cam->row[2], hh);
    Vector_AddScaledTo(&self->pts[4], &cam->row[0], hw);
    Vector_AddScaledTo(&self->pts[4], &cam->row[1], far);
}

__asm__(".section .rodata\n\t.float 0.0\n\t.float 0.0\n\t.text");
