/* RAC5 role
 * Symbol: func_1F5248
 * Name: PlaceDecalAtHit
 * Kind: inferred
 * Subsystem: Effects / Decal
 * Confidence: medium
 * Behavior: Copies the hit position, rotates the given direction around the
 *   hit normal by a random angle and builds the third axis with a cross
 *   product. When the hit struck an object whose class and state flags allow
 *   it, the position and both axes are converted into that object's frame and
 *   the object is recorded, otherwise the object field is zero. The request,
 *   with a table cell picked by the two last arguments, is passed to
 *   func_1F8060.
 * Evidence: func_130070 rotates a vector by an axis and an angle,
 *   func_132C78 inverts the object's transform, and func_1321C0 and
 *   func_131DE8 apply it to a point and to directions. The purpose of the
 *   table D_002230B8 and of the flag bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1F5248; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1F5248 */
typedef struct Inner {
    char pad0[0x3C];
    unsigned flags;
} Inner;

typedef struct Mid {
    char pad0[0x10];
    Inner *in;
} Mid;

typedef struct Obj {
    char pad0[0x40];
    Mid *mid;
    char pad1[0x64 - 0x44];
    unsigned flags;
} Obj;

typedef struct Hit {
    float n[3];
    char pad0[0x10 - 0xC];
    Obj *obj;
    int kind;
} Hit;

typedef struct Cell {
    char pad[0x20];
} Cell;

typedef struct Req {
    Cell *a;
    char *b;
    float *pos;
    float *w;
    float *u;
    Obj *obj;
} Req;

typedef struct Flag {
    unsigned char v;
} Flag;

extern int rand(void);
extern Cell D_002230B8[][3];
extern char D_00223178[];

extern void func_130070(float *dst, float *src, float *axis, float angle);
extern void func_132C78(float *m, Obj *o, int a);
extern void func_1321C0(float *out, float *m, float *in);
extern void func_131DE8(float *out, float *m, float *in);
extern void func_1F8060(void *x, Req *r, int a, float f0, float f1);

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Cross(float *r, const float *a, const float *b)
{
    r[0] = a[1] * b[2] - a[2] * b[1];
    r[1] = a[2] * b[0] - a[0] * b[2];
    r[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ Flag IsBusy(unsigned f)
{
    Flag r;

    r.v = 0;
    if ((f & 0x2E) || ((f ^ 1) & 1)) r.v = 1;
    return r;
}

static __inline__ Flag CanCarry(Obj *o, unsigned f)
{
    Flag r;

    r.v = 0;
    if (!IsBusy(o->flags).v && !(f & 0x22)) r.v = 1;
    return r;
}

void func_1F5248(void *x, float *v, float *b, Hit *c, unsigned col, unsigned row)
{
    float p[3];
    float w[3];
    float u[3];
    Req req;
    float m[12];
    float angle;
    unsigned kinds;

    Copy3(p, v);
    angle = (float)rand() * 4.656612873077393e-10f * 6.2831854820251465f + -3.1415927410125732f;
    func_130070(u, b, c->n, angle);
    Cross(w, c->n, u);
    if (c->kind == 2 && ((kinds = c->obj->mid->in->flags) & 0x10) && CanCarry(c->obj, kinds).v) {
        func_132C78(m, c->obj, 0);
        func_1321C0(p, m, p);
        func_131DE8(w, m, w);
        func_131DE8(u, m, u);
        req.obj = c->obj;
    } else {
        req.obj = 0;
    }
    req.a = &D_002230B8[row][col];
    req.b = D_00223178;
    req.pos = p;
    req.w = w;
    req.u = u;
    func_1F8060(x, &req, 1, 0.0f, 0.0f);
}
