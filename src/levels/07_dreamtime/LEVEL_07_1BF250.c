/* RAC5 role
 * Symbol: func_1BF250
 * Name: TurnTowardTarget
 * Kind: descriptive
 * Subsystem: Actors / Aiming
 * Confidence: high
 * Behavior: Turns an object toward its target. The target is dropped when
 *   its flags mark it as gone or when it lies more than 90 degrees off the
 *   current yaw. Otherwise the yaw and pitch each move toward the target
 *   direction by at most the step taken from a rate table, the matrix is
 *   rebuilt from them and the position is kept. In every case the unit aim
 *   direction is recomputed from the matrix.
 * Evidence: func_082918 returns the target position, func_129428 builds a
 *   matrix from yaw and pitch, and func_128D48 rotates the local axis
 *   D_0023D300. The step comes from D_0023D350 indexed by a field of the aim
 *   record. The kind of object is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1BF250; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1BF250 */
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

typedef struct Aim {
    char pad00[0x14];
    Object *target;
    Vec3 direction;
    char pad24[4];
    float pitch;
    float yaw;
    unsigned short rate;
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
};

extern Vec3 D_0023D300;
extern float D_0023D350[];

extern void func_082918(Object *o, Vec3 *out, int follow, int drift);
extern void func_129428(Object *o, float yaw, float pitch);
extern void func_128D48(Vec3 *out, Object *o, Vec3 *v);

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

void func_1BF250(Object *o)
{
    Vec4 pos;
    Aim *aim = o->aim;
    Vec3 v;

    Copy4(&pos, &o->pos);
    if (aim->target != 0) {
        if (aim->target->flags & 6)
            aim->target = 0;
        if (aim->target != 0) {
            float delta;

            func_082918(aim->target, &v, 0, 0);
            Move(&v, &o->pos);
            delta = atan2f(v.x, v.z) - aim->yaw;
            WRAP_ANGLE(delta);
            if (delta > 1.5707964f || delta < -1.5707964f) {
                aim->target = 0;
            } else {
                float limit = D_0023D350[aim->rate];
                float low = -limit;
                float low2;

                delta = *Clamp(&delta, &low, &limit);
                aim->yaw += delta;
                WRAP_ANGLE(aim->yaw);
                delta = atan2f(-v.y, sqrtf(Square(v.x) + Square(v.z))) - aim->pitch;
                WRAP_ANGLE(delta);
                low2 = -limit;
                delta = *Clamp(&delta, &low2, &limit);
                aim->pitch += delta;
                WRAP_ANGLE(aim->pitch);
                func_129428(o, aim->yaw, aim->pitch);
                Set4(&o->pos, 0.0f, 0.0f, 0.0f, 1.0f);
                Copy4(&o->pos, &pos);
            }
        }
    }
    v = D_0023D300;
    func_128D48(&aim->direction, o, &v);
    Normalize(&aim->direction);
}
