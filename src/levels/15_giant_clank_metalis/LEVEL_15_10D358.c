/* RAC5 role
 * Symbol: func_10D358
 * Name: AimAtPoint
 * Kind: descriptive
 * Subsystem: Vector math / Direction
 * Confidence: high
 * Behavior: Stores the unit vector from the object's position at 0xC0 to a
 *   target point in the object's direction at 0x224. When the two points
 *   almost coincide the old direction is kept.
 * Evidence: The offset is divided by its length only when the squared length
 *   is at least 2.4e-07, and nothing else is written.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10D358, LEVEL_21.REL + 0x10D358; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10D358 */
struct V3 {
    float x, y, z;
};
struct Obj {
    char pad0[0xC0];
    struct V3 pos;
    char pad1[0x224 - 0xCC];
    struct V3 dir;
};
extern float sqrtf(float x);

static __inline__ void Sub3(struct V3 *d, struct V3 *a, struct V3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale3(struct V3 *d, struct V3 *a, float k)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static __inline__ void Normalize3(struct V3 *d, struct V3 *v)
{
    float square;
    float inv;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 2.384185791015625e-07f)
        return;
    inv = 1.0f / sqrtf(square);
    Scale3(d, v, inv);
}

void func_10D358(struct Obj *o, struct V3 *target)
{
    struct V3 offset;

    Sub3(&offset, target, &o->pos);
    Normalize3(&o->dir, &offset);
}
