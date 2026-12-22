/* RAC5 role
 * Symbol: func_0548B8
 * Name: MeasureLateralMotion
 * Kind: descriptive
 * Subsystem: Actor / Movement
 * Confidence: medium
 * Behavior: Takes the step of the followed object since the last call,
 *   removes the part along the axis stored at 0x2F4 of the actor and stores
 *   the length of the rest at 0xC70. Then it keeps the current position of the
 *   followed object for the next call.
 * Evidence: The position at 0x30 of the object at 0x59C is subtracted from
 *   the copy at 0xC4C, and the same copy is refreshed at the end. The caller
 *   LEVEL_01:0x054430 runs it last in its update. What reads the stored length
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0548B8, LEVEL_02.REL + 0x0597E0,
 *   LEVEL_03.REL + 0x052D28 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0548B8 */
struct V4 {
    float x, y, z, w;
};
struct Tgt {
    char pad[0x30];
    struct V4 v;
};
struct Obj {
    char pad0[0x2F4];
    struct V4 n;
    char pad1[0x59C - 0x304];
    struct Tgt *tgt;
    char pad2[0xC4C - 0x5A0];
    struct V4 pos;
    char pad3[0xC70 - 0xC5C];
    float dist;
};
extern float sqrtf(float x);

static __inline__ void Sub3(float *r, float *a, float *b)
{
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void Scale3(float *r, float *a, float s)
{
    r[0] = s * a[0];
    r[1] = s * a[1];
    r[2] = s * a[2];
}

static __inline__ void Copy4(struct V4 *d, struct V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float Length3(float *a)
{
    return sqrtf(a[0] * a[0] + a[1] * a[1] + a[2] * a[2]);
}

void func_0548B8(struct Obj *o)
{
    float d[4];
    float p[4];

    Sub3(d, &o->tgt->v.x, &o->pos.x);
    Scale3(p, &o->n.x, Dot3(d, &o->n.x));
    Sub3(d, d, p);
    o->dist = Length3(d);
    Copy4(&o->pos, &o->tgt->v);
}
