/* RAC5 role
 * Symbol: func_033008
 * Name: ClampPointToCorridor
 * Kind: descriptive
 * Subsystem: Path / Corridor
 * Confidence: high
 * Behavior: Tests a point against segment idx of a corridor bounded by a
 *   left and a right polyline. When it lies outside the left or the right
 *   border, before the first cross line or behind the last one, the point is
 *   moved in the horizontal plane by the signed distance. Returns 1 when the
 *   point was moved, otherwise 0.
 * Evidence: The sign of the cross product of the offset with a stored or
 *   normalized direction decides each side, and the count in the left polyline
 *   selects the last segment. No caller has been described yet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x033008, LEVEL_02.REL + 0x0338A8,
 *   LEVEL_05.REL + 0x02FB58 and 2 more placements of this source; 5 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x033008 */
typedef struct Pt {
    float x;
    float y;
    float z;
    float w;
} Pt;

typedef struct Path {
    unsigned char pad0[4];
    Pt *pts;
    unsigned char pad1[0xC];
    unsigned short count;
} Path;

typedef struct Edge {
    float l[2];
    float r[2];
    float d[2];
} Edge;

typedef struct Corridor {
    unsigned char pad0[0x18];
    Path *left;
    Path *right;
    unsigned char pad1[8];
    Edge *edges;
} Corridor;

extern float sqrtf(float);

static __inline__ Pt *PointAt(Path *path, unsigned int i)
{
    return (Pt *)(i * sizeof(Pt) + (unsigned int)path->pts);
}

static __inline__ Pt *NextPoint(Path *path, unsigned int i)
{
    Pt *q = (Pt *)(i * sizeof(Pt) + (unsigned int)path->pts);

    q++;
    return q;
}

static __inline__ void Offset(float *o, const float *p, const Pt *q)
{
    o[0] = p[0] - q->x;
    o[1] = p[2] - q->z;
}

static __inline__ void Between(float *o, const Pt *p, const Pt *q)
{
    o[0] = p->x - q->x;
    o[1] = p->z - q->z;
}

static __inline__ float Side(const float *a, const float *d)
{
    return a[1] * d[0] - a[0] * d[1];
}

static __inline__ void Push(float *p, const float *d, float cr)
{
    p[0] = p[0] + d[1] * cr;
    p[2] = p[2] - d[0] * cr;
}

static __inline__ float Normalize(float *o, const float *v)
{
    float sq;
    float len;
    float inv;

    sq = v[0] * v[0] + v[1] * v[1];
    len = sqrtf(sq);
    inv = 1.0f / len;
    o[0] = inv * v[0];
    o[1] = inv * v[1];
    return len;
}

int func_033008(Corridor *c, float *p, unsigned char idx)
{
    float a[4];
    float n[4];
    Path *l;
    Path *r;
    Edge *e;
    float cr;
    int ret;

    e = &c->edges[idx];
    l = c->left;
    r = c->right;
    ret = 0;
    Offset(a, p, PointAt(l, idx));
    cr = Side(a, e->l);
    if (cr < 0.0f) {
        ret = 1;
        Push(p, e->l, cr);
    } else {
        Offset(a, p, PointAt(r, idx));
        cr = Side(a, e->r);
        if (cr > 0.0f) {
            ret = 1;
            p[0] = p[0] + e->r[1] * cr;
            p[2] = p[2] - e->r[0] * cr;
        }
    }
    if (idx == 0) {
        float side;

        Normalize(n, e->d);
        side = Side(a, n);
        if (side > 0.0f) {
            ret = 1;
            Push(p, n, side);
        }
    }
    if (idx == l->count - 2) {
        float side;

        Offset(a, p, NextPoint(r, idx));
        Between(n, NextPoint(r, idx), NextPoint(l, idx));
        Normalize(n, e->d);
        side = Side(a, n);
        if (side < 0.0f) {
            ret = 1;
            Push(p, n, side);
        }
    }
    return ret;
}
