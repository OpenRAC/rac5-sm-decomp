/* RAC5 role
 * Symbol: func_163AD8
 * Name: TurnTowardPoint
 * Kind: descriptive
 * Subsystem: Movement / Heading control
 * Confidence: high
 * Behavior: Finds the signed angle in the horizontal plane between the
 *   forward axis of the body and the direction to the target. If the stored
 *   heading offset is within half a degree of it the offset is set directly. A
 *   damped spring with a velocity limit then moves the offset toward the
 *   angle, once for each elapsed sixtieth of a second and at most twice, with
 *   wrap-around at half a turn.
 * Evidence: D_00203F1C is the frame time stored by small setters of the
 *   level, scaled here by 59.9988, and func_0153D8 is an accepted test of the
 *   sign of a planar cross product. D_00233930 holds stiffness, damping and
 *   velocity limit, as their use in the step shows.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x163AD8; one complete USA placement
 */

/* LEVEL_02.REL:0x163AD8 */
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
    char pad_00[0x44];
    float angle;
    char pad_48[0x18];
    float velocity;
} TurnState;

typedef struct {
    char pad_00[0x20];
    Vec4 forward;
    Vec3 pos;
    char pad_3C[0x1C];
    TurnState *turn;
} Body;

typedef struct {
    float stiffness;
    float damping;
    float max_velocity;
} TurnSpring;

extern float D_00203F1C;
extern TurnSpring D_00233930;

extern float sqrtf(float x);
extern float acosf(float x);
extern float fabsf(float x);
extern int func_0153D8(Vec4 *a, Vec4 *b);
extern unsigned int func_1FFF10(float value);

static __inline__ unsigned int *MinRef(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int MinUnsigned(unsigned int a, unsigned int b)
{
    return *MinRef(&a, &b);
}

static __inline__ float *ClampRef(float *value, float *low, float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ void PlanarOffset(Vec4 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->z = a->z - b->z;
    dst->y = 0.0f;
    dst->w = 0.0f;
}

static __inline__ void SetPlanarLength(Vec4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (!(scale < 2.3841857910156250e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->z = scale * v->z;
    }
}

static __inline__ float PlanarAngle(Vec4 *a, Vec4 *b)
{
    return acosf(Clamp(a->x * b->x + a->z * b->z, -1.0f, 1.0f));
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle += 6.2831854820251465f;
    }
    return angle;
}

static __inline__ void WrapAngleInPlace(float *angle)
{
    if (*angle > 3.1415927410125732f) {
        *angle -= 6.2831854820251465f;
    } else if (*angle < -3.1415927410125732f) {
        *angle += 6.2831854820251465f;
    }
}

static __inline__ void LimitMagnitude(float *value, float limit)
{
    if (*value > limit) {
        *value = limit;
    } else if (*value < -limit) {
        *value = -limit;
    }
}

static __inline__ void SpringAngle(float *angle, float *velocity, float target, float stiffness, float damping,
                                   float max_velocity)
{
    unsigned int steps = MinUnsigned(func_1FFF10(D_00203F1C * 59.998802185058594f), 2);
    unsigned int i;

    for (i = 0; i < steps; i++) {
        *velocity = WrapAngle(target - *angle) * stiffness - *velocity * damping;
        LimitMagnitude(velocity, max_velocity);
        *angle += *velocity;
        WrapAngleInPlace(angle);
    }
}

void func_163AD8(Body *body, Vec3 *target)
{
    Vec4 dir;
    TurnState *turn = body->turn;
    float wanted;

    PlanarOffset(&dir, target, &body->pos);
    SetPlanarLength(&dir, 1.0f);
    wanted = PlanarAngle(&dir, &body->forward);
    if (!func_0153D8(&body->forward, &dir)) {
        wanted = -wanted;
    }
    if (fabsf(wanted - turn->angle) <= 0.008726646192371845f) {
        turn->angle = wanted;
    }
    SpringAngle(&turn->angle, &turn->velocity, wanted, D_00233930.stiffness, D_00233930.damping,
                D_00233930.max_velocity);
}
