/* RAC5 role
 * Symbol: func_184E00
 * Name: SteerAndAdvance
 * Kind: descriptive
 * Subsystem: Vector math / Movement
 * Confidence: high
 * Behavior: Adds the target vector to the forward axis, moves the result ten
 *   percent toward the target and normalises it. The right axis is the
 *   normalised cross product of the world up vector and the forward axis, and
 *   the up axis is the cross product of forward and right. The position then
 *   advances 0.3 units along the forward axis.
 * Evidence: All fields are used as three-float vectors of one matrix-like
 *   record, and D_00206DA8 is the vector that other basis-building routines of
 *   the level use as world up. The object that owns the record is not
 *   identified.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x186258
 */

/* LEVEL_05.REL:0x186258 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
    Vec3 target;
} Obj;

extern Vec3 D_00206DA8;
extern float sqrtf(float x);

static __inline__ void Copy3(Vec3 *dst, Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void AddTo3(Vec3 *dst, Vec3 *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

static __inline__ void AddScaledTo3(Vec3 *dst, Vec3 *src, float scale)
{
    dst->x += src->x * scale;
    dst->y += src->y * scale;
    dst->z += src->z * scale;
}

static __inline__ void EaseToTarget(Vec3 *v, Obj *obj, float rate)
{
    Vec3 old;

    Copy3(&old, v);
    v->x = (obj->target.x - old.x) * rate + old.x;
    v->y = (obj->target.y - old.y) * rate + old.y;
    v->z = (obj->target.z - old.z) * rate + old.z;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

static __inline__ void Cross3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->y * b->z - a->z * b->y;
    dst->y = a->z * b->x - a->x * b->z;
    dst->z = a->x * b->y - a->y * b->x;
}

void func_184E00(Obj *obj)
{
    AddTo3(&obj->forward, &obj->target);
    EaseToTarget(&obj->forward, obj, 0.12f);
    Normalize3(&obj->forward);
    Cross3(&obj->right, &D_00206DA8, &obj->forward);
    Normalize3(&obj->right);
    Cross3(&obj->up, &obj->forward, &obj->right);
    AddScaledTo3(&obj->pos, &obj->forward, (0.30000001192092896f * STEP));
}
