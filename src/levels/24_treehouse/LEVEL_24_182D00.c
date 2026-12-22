/* RAC5 role
 * Symbol: func_182D00
 * Name: SteerProjectile
 * Kind: descriptive
 * Subsystem: Weapons / Projectiles
 * Confidence: medium
 * Behavior: Turns an object toward its target like the related turret aim:
 *   the target is dropped when it is gone or more than 90 degrees off the yaw,
 *   and the yaw moves by at most the step from a rate table. The pitch step is
 *   multiplied by zero, so the pitch does not change. Without a target, and
 *   while its timer is above a tenth of its lifetime, the object is rolled by
 *   a random angle that grows as the timer runs down. The unit aim direction
 *   is then recomputed.
 * Evidence: func_07AE90 returns the target position, func_11BFB8 builds the
 *   matrix from yaw and pitch, func_119E20 and func_11AEE0 apply the roll, and
 *   func_11B8D8 rotates the local axis D_001F3658. That the object is a
 *   projectile is inferred from its lifetime and roll fields.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x182D00; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x182D00 */
extern int rand(void);
extern float sqrtf(float x);
extern float atan2f(float y, float x);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Object Object;

typedef struct Matrix {
    Vec4 rows[4];
} Matrix;

typedef struct Aim {
    char pad00[4];
    Object *target;
    int rate;
    Vec3 direction;
    char pad18[8];
    signed char roll;
    char pad21[3];
    float pitch;
    float yaw;
    float lifetime;
} Aim;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[0x18];
    Aim *aim;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

extern Vec3 D_001F3658;
extern float D_001F3668[];

extern void func_07AE90(Object *o, Vec3 *out, int follow, int drift);
extern void func_119E20(Matrix *out, float angle);
extern void func_11AEE0(Object *out, Matrix *a, Object *b);
extern void func_11BFB8(Object *o, float yaw, float pitch);
extern void func_11B8D8(Vec3 *out, Object *o, Vec3 *v);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Square(float x)
{
    return x * x;
}

static __inline__ void Copy4(Vec4 *to, Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void Set4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void Move(Vec3 *v, Vec4 *b)
{
    v->x -= b->x;
    v->y -= b->y;
    v->z -= b->z;
}

#define WRAP_ANGLE(angle)           \
    {                               \
        if ((angle) > 3.1415927f)   \
            (angle) -= 6.2831855f;  \
        if ((angle) < -3.1415927f)  \
            (angle) += 6.2831855f;  \
    }

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*value > *high)
        return high;
    return value;
}

static __inline__ float RandRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (!(s < 2.384185791015625e-07f)) {
        inv = 1.0f / Sqrt(s);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void func_182D00(Object *o)
{
    Vec4 pos;
    Aim *aim = o->aim;
    Vec3 v;
    float start;

    Copy4(&pos, &o->pos);
    if (aim->target != 0) {
        if (aim->target->flags & 6)
            aim->target = 0;
        if (aim->target != 0) {
            float delta;

            func_07AE90(aim->target, &v, 0, 0);
            Move(&v, &o->pos);
            delta = atan2f(v.x, v.z) - aim->yaw;
            WRAP_ANGLE(delta);
            if (delta > 1.5707964f || delta < -1.5707964f) {
                aim->target = 0;
            } else {
                float limit = D_001F3668[aim->rate];
                float low = -limit;
                float low2;

                delta = *Clamp(&delta, &low, &limit);
                aim->yaw += delta;
                WRAP_ANGLE(aim->yaw);
                delta = atan2f(-v.y, sqrtf(Square(v.x) + Square(v.z))) - aim->pitch;
                WRAP_ANGLE(delta);
                limit *= 0.0f;
                low2 = -limit;
                delta = *Clamp(&delta, &low2, &limit);
                aim->pitch += delta;
                WRAP_ANGLE(aim->pitch);
                func_11BFB8(o, aim->yaw, aim->pitch);
                Set4(&o->pos, 0.0f, 0.0f, 0.0f, 1.0f);
                Copy4(&o->pos, &pos);
            }
        }
    }
    v = D_001F3658;
    start = aim->lifetime * 0.1f;
    if (aim->target == 0 && o->timer > start) {
        Matrix roll;
        float angle;
        float left = (aim->lifetime - o->timer) / aim->lifetime;

        angle = RandRange(0.0f, 1.0f) * left * (float)aim->roll;
        func_119E20(&roll, angle);
        func_11AEE0(o, &roll, o);
        v.x = 0.0f;
        v.y = 0.1f;
        v.z = 0.9f;
    }
    func_11B8D8(&aim->direction, o, &v);
    Normalize(&aim->direction);
}
