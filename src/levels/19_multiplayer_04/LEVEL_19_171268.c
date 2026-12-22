/* RAC5 role
 * Symbol: func_171268
 * Name: TurnTowardTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Weapons
 * Confidence: high
 * Behavior: Drops the target of the object when its flags mark it as gone,
 *   or when it lies more than a quarter turn away from the current heading.
 *   Otherwise it turns the yaw toward the target by at most the limit read for
 *   the current level, keeps the angles within plus or minus pi and rebuilds
 *   the matrix from yaw and pitch without moving the object; the limit for the
 *   pitch is multiplied by zero, so the pitch does not change. In every case
 *   it then stores the unit forward direction of the object. Returns nothing.
 * Evidence: func_073440 gives the point to aim at, D_001D8060 is indexed by
 *   the halfword at offset 0x30 of the state and holds the turn limits, and
 *   D_001D8010 is the local axis rotated by func_104AC8 into the direction at
 *   0x18. Which weapon or projectile uses it is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x171268; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x171268 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Target;

typedef struct {
    char pad00[0x14];
    Target *target;
    Vec3 dir;
    char pad24[4];
    float pitch;
    float yaw;
    unsigned short level;
} Aim;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    char pad40[0x18];
    Aim *aim;
} Obj;

extern float D_001D8060[];
extern Vec3 D_001D8010;
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void func_073440(Target *target, Vec3 *out, int follow, int drift);
extern void func_105130(float yaw, float pitch, Obj *o);
extern void func_104AC8(Vec3 *out, Obj *o, Vec3 *v);

static __inline__ void Set4(Vec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void WrapAngle(float *angle)
{
    if (*angle > 3.1415927f) {
        *angle -= 6.2831855f;
    }
    if (*angle < -3.1415927f) {
        *angle += 6.2831855f;
    }
}

static __inline__ float Length2(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ float *Clamp(float *x, float *low, float *high)
{
    if (*x < *low) {
        return low;
    }
    if (*high < *x) {
        return high;
    }
    return x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2;
    float k;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(len2 < 2.3841858e-07f)) {
        k = 1.0f / sqrtf(len2);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

void func_171268(Obj *o)
{
    Aim *aim;
    Vec4 saved;
    Vec3 point;
    Vec3 *dir;
    float change;
    float limit;

    aim = o->aim;
    Copy4(&saved, &o->pos);
    if (aim->target != 0) {
        if (aim->target->flags & 6) {
            aim->target = 0;
        }
    }
    if (aim->target != 0) {
        func_073440(aim->target, &point, 0, 0);
        Sub(&point, &point, &o->pos);
        change = atan2f(point.x, point.z) - aim->yaw;
        if (change > 3.1415927f) {
            change -= 6.2831855f;
        }
        if (change < -3.1415927f) {
            change += 6.2831855f;
        }
        if (change > 1.5707964f || change < -1.5707964f) {
            aim->target = 0;
        } else {
            float low;
            float low2;

            limit = D_001D8060[aim->level];
            low = -limit;
            change = *Clamp(&change, &low, &limit);
            aim->yaw += change;
            WrapAngle(&aim->yaw);
            change = atan2f(-point.y, Length2(&point)) - aim->pitch;
            if (change > 3.1415927f) {
                change -= 6.2831855f;
            }
            if (change < -3.1415927f) {
                change += 6.2831855f;
            }
            limit *= 0.0f;
            low2 = -limit;
            change = *Clamp(&change, &low2, &limit);
            aim->pitch += change;
            WrapAngle(&aim->pitch);
            func_105130(aim->yaw, aim->pitch, o);
            Set4(&o->pos, 0.0f, 0.0f, 0.0f, 1.0f);
            Copy4(&o->pos, &saved);
        }
    }
    point = D_001D8010;
    dir = &aim->dir;
    func_104AC8(dir, o, &point);
    Normalize(dir);
}
