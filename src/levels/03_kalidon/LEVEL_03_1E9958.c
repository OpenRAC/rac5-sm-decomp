/* RAC5 role
 * Symbol: func_1E9958
 * Name: InitExhaustTrail
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Prepares a trail behind an object. It transforms a fixed offset
 *   to get the start point, then writes seven segments, each a quarter of the
 *   reversed forward direction further back, with a constant color vector, a
 *   width and a wrapped phase from two tables and a fading alpha. It then
 *   stores the owner, clears two fields and resets the 20 tail particles.
 * Evidence: func_124060 transforms the offset D_00221DB0 and func_1EB8E8 is
 *   the accepted particle reset. D_00245740 and D_00245760 supply the width
 *   and phase values. What the trail represents on screen is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1E9958; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x1E9958 */
typedef struct {
    float p[3];
    float c[3];
    float w0;
    float w1;
    unsigned int color;
} Seg;

typedef struct {
    void *owner;
    int a;
    int b;
    Seg seg[7];
    char tail[20][0x18];
} Trail;

typedef struct {
    char pad0[0x10];
    float dir[3];
} Src;

extern const float D_00230D58[3];
extern const float D_00245740[7];
extern const float D_00245760[7];
extern char D_00221DB0[];
extern void func_124060(float *out, const void *m, const void *v);
extern void func_1EB8E8(void *p, int flag);

static __inline__ void Neg3(float *d, float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}

static __inline__ void AddScaled(float *o, float *a, float *b, float k)
{
    o[0] = a[0] + b[0] * k;
    o[1] = a[1] + b[1] * k;
    o[2] = a[2] + b[2] * k;
}

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ float Wrap(float *p, float lo, float hi)
{
    float v = *p;

    if (v < lo) {
        *p = hi - (lo - v);
        v = *p;
    } else if (v > hi) {
        *p = lo + (v - hi);
        v = *p;
    }
    return v;
}

void func_1E9958(Src *s, Trail *t)
{
    float pos[4];
    float d[3];
    float lo;
    float hi;
    int i;
    int j;

    func_124060(pos, s, D_00221DB0);
    Neg3(d, s->dir);
    lo = 0.0f;
    hi = 0.1f;
    for (i = 0; i < 7; i++) {
        Seg *e = &t->seg[i];

        AddScaled(e->p, pos, d, 0.25f);
        Copy3(pos, e->p);
        Copy3(e->c, D_00230D58);
        e->w0 = D_00245740[i];
        t->seg[i].w1 = D_00245760[i];
        Wrap(&t->seg[i].w1, lo, hi);
        if ((unsigned int)i >= 3)
            t->seg[i].color = ((int)((float)(7 - i) * 0.25f * 255.0f) << 24) | 0xFFFFFF;
        else
            t->seg[i].color = 0xFFFFFFFF;
    }
    t->owner = s;
    t->a = 0;
    t->b = 0;
    for (j = 0; j < 20; j++)
        func_1EB8E8(t->tail[j], 1);
}
