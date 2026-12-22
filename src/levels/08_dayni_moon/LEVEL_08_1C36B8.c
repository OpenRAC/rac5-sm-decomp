/* RAC5 role
 * Symbol: func_1C36B8
 * Name: GrowMeshBounds
 * Kind: descriptive
 * Subsystem: Collision / Bounds
 * Confidence: medium
 * Behavior: Gets a centre point for the object's anchor from func_08A488 and
 *   returns 0 when none is available. Otherwise it measures the distance from
 *   the anchor position to that point, starts the minimum and maximum corners
 *   with func_08D1B8, extends them with every vertex of each listed mesh, and
 *   widens the box by the measured distance on all sides. It returns 6.
 * Evidence: func_12BAA0 extends a box by one point and func_08A488 averages
 *   two points fetched from the source. Why the result code is 6 and which
 *   caller uses it are still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C36B8; one complete USA placement
 */

/* LEVEL_08.REL:0x1C36B8 */
typedef struct {
    char pad_00[4];
    char *verts;
    char pad_08[0x14 - 8];
    unsigned short count;
} Mesh;

typedef struct {
    char pad_00[0x18];
    int w18;
    char pad_1C[0x20 - 0x1C];
} Cfg0;

typedef struct {
    char pad_00[0x30];
    float x;
    float y;
    float z;
} Anchor;

typedef struct {
    char pad_00[0x0C];
    Anchor *anchor;
} Ent;

typedef struct {
    char pad_00[0x1C];
    unsigned int n;
    Ent *ent;
} St;

typedef struct {
    char pad_00[0x18];
    int w18;
} Cfg;

typedef struct {
    char pad_00[0x54];
    Cfg *cfg;
    St *st;
} Obj;

extern float sqrtf(float x);

extern void func_08A488(float *out, Anchor *a);
extern void func_08D1B8(int a, float *lo, float *hi);
extern void func_12BAA0(float *lo, float *hi, char *v);

static __inline__ void Sub3(float *o, float *a, float *b)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static __inline__ Mesh *GetMesh(Mesh **list, unsigned int i)
{
    list += i;
    return *list;
}

int func_1C36B8(float *lo, float *hi, Obj *o)
{
    St *st;
    Cfg *cfg;
    Anchor *an;
    Mesh *m;
    unsigned int i;
    unsigned int j;
    unsigned int next;
    float d[3];
    float r;

    st = o->st;
    cfg = o->cfg;
    an = st->ent->anchor;
    if (((int (*)(float *out, Anchor *a))func_08A488)(d, an) == 0)
        return 0;
    Sub3(d, d, &an->x);
    r = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    func_08D1B8(cfg->w18, lo, hi);
    for (i = 0; i < st->n; i = next) {
        next = i + 1;
        m = GetMesh((Mesh **)cfg, i);
        for (j = 0; j < m->count; j++)
            func_12BAA0(lo, hi, m->verts + j * 0x10);
    }
    lo[0] = lo[0] - r;
    lo[1] = lo[1] - r;
    lo[2] = lo[2] - r;
    hi[0] = hi[0] + r;
    hi[1] = hi[1] + r;
    hi[2] = hi[2] + r;
    return 6;
}
