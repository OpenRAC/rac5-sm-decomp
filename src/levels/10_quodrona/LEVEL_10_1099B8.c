/* RAC5 role
 * Symbol: func_1099B8
 * Name: SampleSegmentPoints
 * Kind: descriptive
 * Subsystem: Paths / Sampling
 * Confidence: medium
 * Behavior: Prepares a node with func_108F40, then stores the two end points
 *   and the settings record in its segment data. It measures the distance
 *   between the end points, derives a sample count of at least 2 from the
 *   length and the record's density, and calls func_108F60 for each fraction
 *   from 0 to 1 in equal steps, both ends included.
 * Evidence: The fraction passed to func_108F60 is the index divided by the
 *   count, and func_108F60 is the shared routine that walks a node's sample
 *   list. What the emitted points are used for is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1099B8; one complete USA placement
 */

/* LEVEL_10.REL:0x1099B8 */
typedef struct Rec {
    float a, b;
    int c, d;
    float s;
    float e, f;
} Rec;

typedef struct Seg {
    float *p;
    float *q;
    float a, b;
    float len;
    float e, f;
    int c, d;
} Seg;

typedef struct Ctx {
    char pad0[0x14];
    Seg seg;
} Ctx;

extern float sqrtf(float x);
extern void func_108F40(Ctx *c, void *list);
extern void func_108F60(Ctx *c, float *t, int z);

void func_1099B8(Ctx *c, void *list, float *p, float *q, Rec *r)
{
    Seg *g;
    float d[3];
    union { float f; int i; } u;
    float l2, len, inv, r0, step;
    int n, i;

    func_108F40(c, list);
    c->seg.p = p;
    g = &c->seg;
    g->q = q;
    g->a = r->a;
    g->b = r->b;
    g->len = 0.0f;
    g->e = r->e;
    g->f = r->f;
    g->c = r->c;
    g->d = r->d;
    d[0] = q[0] - p[0];
    d[1] = q[1] - p[1];
    d[2] = q[2] - p[2];
    l2 = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
    if (l2 < 2.384185791015625e-07f) {
        len = g->len;
    } else {
        r0 = sqrtf(l2);
        inv = 1.0f / r0;
        len = r0;
        d[0] = d[0] * inv;
        d[1] = d[1] * inv;
        d[2] = d[2] * inv;
    }
    n = (int)(len * r->s) + 1;
    if (n <= 1)
        n = 2;
    step = 1.0f / (float)n;
    for (i = 0; i <= n; i++) {
        u.f = (float)i * step;
        func_108F60(c, &u.f, 0);
    }
}
