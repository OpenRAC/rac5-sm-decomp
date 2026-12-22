/* RAC5 role
 * Symbol: func_1040B0
 * Name: TestSphereAgainstActorBox
 * Kind: descriptive
 * Subsystem: Collision / Sphere test
 * Confidence: medium
 * Behavior: Takes the global actor record, computes the midpoint of its two
 *   points at +0x34 and +0x40 and the half vector from the first point, and
 *   brings the midpoint into the local space of the matrix stored before the
 *   given pointer. If a cheap test of that segment against the box axes with
 *   the squared radius fails it returns 0. Otherwise it returns the result of
 *   the full sphere and triangle test at the midpoint.
 * Evidence: func_0EABF0 applies the matrix to a point, func_0E18B0 is the
 *   accepted segment and box test and func_0D7930 the accepted sphere contact
 *   search over transformed triangles, which receives the three output
 *   pointers. The identity of the record at D_002EDA40 and of the structure
 *   around the matrix is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1040B0, LEVEL_21.REL + 0x1040B0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1040B0 */
typedef struct V3 { float x, y, z; } V3;
typedef struct Mtx { V3 r[4]; } Mtx;

typedef struct {
    char pad_00[0x34];
    V3 p;
    V3 q;
} Game;

extern Game *D_002EDA40;

extern void func_0EABF0(V3 *out, Mtx *a, V3 *b);
extern int func_0E18B0(float r2, int a0, V3 *w, V3 *d, V3 *a, V3 *b, V3 *c, float len2);
extern int func_0D7930(int a0, int a1, int a2, V3 *mid, int a4, float r, Game *g, Mtx *a, int z);

static __inline__ void Mid(V3 *o, V3 *a, V3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    o->x = x * 0.5f;
    o->y = y * 0.5f;
    o->z = z * 0.5f;
}

static __inline__ void Sub(V3 *o, V3 *a, V3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ float LenSq(V3 *a)
{
    return a->x * a->x + a->y * a->y + a->z * a->z;
}

static __inline__ void Transform(V3 *o, Mtx *m, V3 *v)
{
    func_0EABF0(o, m, v);
}

unsigned char func_1040B0(int a0, int a1, int a2, char *base, int a4, float r)
{
    V3 mid;
    V3 d;
    V3 w;
    Game *g = D_002EDA40;
    float r2;
    float len2;
    int res;
    Mtx *m = (Mtx *)(base - 0x368);

    len2 = LenSq(&m->r[2]);
    r2 = r * r;
    Mid(&mid, &g->p, &g->q);
    Sub(&d, &mid, &g->p);
    Transform(&w, m, &mid);
    if (!(unsigned char)func_0E18B0(r2, a4, &w, &d, &m->r[0], &m->r[1], &m->r[2], len2))
        res = 0;
    else
        res = func_0D7930(a0, a1, a2, &mid, a4, r, g, m, 0);
    return res;
}
