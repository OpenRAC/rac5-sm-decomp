/* RAC5 role
 * Symbol: func_1B1CE0
 * Name: LaunchTowardTarget
 * Kind: descriptive
 * Subsystem: Projectiles / Launch
 * Confidence: medium
 * Behavior: Puts the object in state 3 and stores the target in its link
 *   record. The direction of its motion record becomes one tenth of the
 *   constant axis D_0022CE08. When a target is given, a sideways part is
 *   added: the cross product of that axis with the offset to the target, times
 *   the constant D_0023CFB4. The direction is then scaled to unit length and
 *   the former length is stored after it.
 * Evidence: Positions are read at offset 0x30 of both objects. The factor
 *   also draws rand but multiplies it by a spread of zero, so the call has no
 *   effect on the value. The object type is not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B1CE0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1B1CE0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 dir;
    float length;
} Motion;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Motion *motion;
    void **link;
} Obj;

extern Vec3 D_0022CE08;
extern float D_0023CFB4;
extern int rand(void);
extern float sqrtf(float x);

static __inline__ void Scale3(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Cross3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, float k)
{
    d->x += a->x * k;
    d->y += a->y * k;
    d->z += a->z * k;
}
static __inline__ float Jitter(float base, float spread)
{
    return (float)rand() * 4.656612873077393e-10f * spread + base;
}

static __inline__ float Normalize3(Vec3 *v)
{
    float len2;
    float len;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.384185791015625e-07f) {
        return 0.0f;
    }
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

void func_1B1CE0(Obj *o, Obj *target)
{
    Motion *motion;
    

    o->state = 3;
    motion = o->motion;
    *o->link = target;
    Scale3(&motion->dir, &D_0022CE08, 0.10000000894069672f);
    if (target != 0) {
        Vec3 offset;
        Vec3 side;

        Sub3(&offset, &target->pos, &o->pos);
        Cross3(&side, &D_0022CE08, &offset);
        AddScaled(&motion->dir, &side, Jitter(D_0023CFB4, 0.0f));
    }
    motion->length = Normalize3(&motion->dir);
}
