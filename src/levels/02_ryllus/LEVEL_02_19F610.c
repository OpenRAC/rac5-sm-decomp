/* RAC5 role
 * Symbol: func_19F610
 * Name: IsTargetInsideBeam
 * Kind: inferred
 * Subsystem: Collision / Beam test
 * Confidence: medium
 * Behavior: Tests whether the second object lies in a thin volume along the
 *   first object's axis. It takes the position difference, adds 0.4 to the
 *   height unless the state's tall flag is set, and rejects the target when
 *   the height difference (tall) or horizontal distance is over 1. It then
 *   divides the axis by the state's scale and returns 1 when the squared
 *   length of the cross product with the difference is at most 0.36 (tall) or
 *   1.1025.
 * Evidence: The squared cross product of an offset with a unit direction is
 *   the squared distance from the axis line, and the limits are the squares of
 *   0.6 and 1.05. sqrtf gives the horizontal distance. That the scale is the
 *   beam length is inferred from the division and is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x19F610; one complete USA placement
 */

/* LEVEL_02.REL:0x19F610 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x14];
    float scale;
    char pad18[0x1D - 0x18];
    unsigned char tall;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 axis;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x54 - 0x3C];
    State *state;
} Obj;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Sub3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale3(Vec3 *d, Vec3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

int func_19F610(Obj *a, Obj *b)
{
    State *st;
    Vec3 d;
    Vec3 c;
    Vec3 e;
    float v;
    float len2;

    st = a->state;
    Sub3(&d, &b->pos, &a->pos);
    d.y = st->tall ? d.y : d.y + 0.4f;
    if (st->tall != 0)
        v = fabsf(d.y);
    else
        v = sqrtf(d.x * d.x + d.z * d.z);
    if (v > 1.0f || v < 0.0f)
        return 0;
    v = st->scale;
    if (v == 1.0f)
        Copy3(&e, &a->axis);
    else
        Scale3(&e, &a->axis, 1.0f / v);
    Cross(&c, &d, &e);
    len2 = c.x * c.x + c.y * c.y + c.z * c.z;
    if (st->tall != 0)
        return len2 <= 0.36f;
    return len2 <= 1.1025002f;
}
