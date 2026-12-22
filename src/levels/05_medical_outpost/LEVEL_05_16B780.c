/* RAC5 role
 * Symbol: func_16B780
 * Name: TurnForwardToward
 * Kind: descriptive
 * Subsystem: Movement / Steering
 * Confidence: medium
 * Behavior: Turns the forward axis of an object toward a target point. It
 *   normalizes the direction to the target, reads the stored turn velocity,
 *   and moves each component of the forward axis with a damped spring whose
 *   speed is limited, once or twice depending on the frame time. The velocity
 *   is written back, the axis is normalized, and the right and up axes are
 *   rebuilt from it and the world up vector. Returns the dot product of the
 *   new forward axis and the wanted direction.
 * Evidence: func_16BCE0 and func_16BD08 read and write the three velocity
 *   values in the object's sub-records. D_001DE61C multiplied by 59.998802
 *   gives the number of steps, limited to 2, and D_00206D88 is the first
 *   operand of the cross product.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16B780; one complete USA placement
 */

/* LEVEL_05.REL:0x16B780 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Obj;

extern float D_001DE61C;
extern Vec3 D_00206D88;

extern float sqrtf(float x);
extern void func_16BCE0(Obj *o, Vec3 *velocity);
extern void func_16BD08(Obj *o, Vec3 *velocity);

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(squared);
}

static __inline__ void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (squared < 2.3841858e-07f)
        return;
    squared = sqrtf(squared);
    inverse = 1.0f / squared;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void NormalizeAxis(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (squared < 2.3841858e-07f)
        return;
    squared = sqrtf(squared);
    inverse = 1.0f / squared;
    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

static __inline__ const int *MinInt(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE61C * 59.998802f);
    int most = 2;
    int count = *MinInt(&steps, &most);

    if (count > 0) {
        do {
            *velocity = (target - *value) * stiffness - *velocity * damping;
            if (*velocity > limit)
                *velocity = limit;
            else if (*velocity < -limit)
                *velocity = -limit;
            *value += *velocity;
        } while (--count);
    }
}

static __inline__ void SpringVector(Vec3 *value, const Vec3 *target, Vec3 *velocity, const float *spring)
{
    Spring(&value->x, target->x, &velocity->x, spring[0], spring[1], spring[2]);
    Spring(&value->y, target->y, &velocity->y, spring[0], spring[1], spring[2]);
    Spring(&value->z, target->z, &velocity->z, spring[0], spring[1], spring[2]);
}

float func_16B780(Obj *o, const Vec3 *target, const float *spring)
{
    Vec4 wanted;
    Vec4 velocity;
    Vec4 forward;

    Sub((Vec3 *)&wanted, target, (Vec3 *)&o->pos);
    Normalize((Vec3 *)&wanted);
    func_16BCE0(o, (Vec3 *)&velocity);
    SpringVector((Vec3 *)&o->forward, (Vec3 *)&wanted, (Vec3 *)&velocity, spring);
    func_16BD08(o, (Vec3 *)&velocity);
    Scale((Vec3 *)&forward, 1.0f / Length((Vec3 *)&o->forward), (Vec3 *)&o->forward);
    Cross((Vec3 *)&o->right, &D_00206D88, (Vec3 *)&forward);
    NormalizeAxis((Vec3 *)&o->right);
    Cross((Vec3 *)&o->up, (Vec3 *)&forward, (Vec3 *)&o->right);
    return Dot((Vec3 *)&forward, (Vec3 *)&wanted);
}
