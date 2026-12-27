/* RAC5 role
 * Symbol: func_162408
 * Name: MoveTowardsTarget
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: medium
 * Behavior: Eases the object's speed towards 0.133 or, when the leader's
 *   setting is on, 0.267 with a damped spring, then moves the object
 *   horizontally towards its target point by that speed. When the target is
 *   closer than one step it places the object on the target and returns 0;
 *   otherwise it adds the step, turns the object by 6 or 12 degrees about the
 *   stored axis and returns 1. In both cases a position without ground below
 *   it is undone.
 * Evidence: The spring constants come from D_002333A0 and the step count
 *   from D_00203F1C times about 60, limited to 2. func_014AA0 finds the ground
 *   height and stores it in the position, func_12A328 builds the rotation from
 *   the axis and angle, and func_12B100 applies it to the object's matrix. The
 *   kind of actor is still unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x163740
 */

/* LEVEL_02.REL:0x163740 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, z;
} V2;

typedef struct {
    float x, y, z;
} V3;

typedef struct {
    float x, y, z, w;
} V4;

typedef struct {
    V3 rows[3];
} Matrix;

typedef struct {
    V4 rows[3];
} Axes;

typedef struct {
    char pad00[0x18];
    unsigned char fast;
} Settings;

typedef struct {
    char pad00[0x54];
    Settings *settings;
} Leader;

typedef struct {
    char pad00[0x10];
    float speed;
    float acceleration;
    V2 target;
    V4 axis;
    char pad30[4];
    Leader *leader;
} Mover;

typedef struct {
    Axes axes;
    V4 position;
    char pad40[0x14];
    Mover *mover;
} Object;

typedef struct {
    float gain, damping, limit;
} SpringSettings;

extern SpringSettings D_002333A0;
extern float D_00203F1C;

extern float sqrtf(float x);
extern int func_014AA0(V4 *position, float *ground, int flag, float reach);
extern void func_12A328(Matrix *out, V4 *axis, float angle);
extern void func_12B100(Axes *out, const Axes *a, const Matrix *b);

static __inline__ int *MinRef(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int MinInt(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void StepSpring(float *pos, float *vel, float target, float gain, float damp, float limit, int count)
{
    float accel;
    int i;

    for (i = 0; i < count; i++) {
        accel = (target - *pos) * gain - *vel * damp;
        *vel = accel;
        if (accel > limit) {
            *vel = limit;
        } else if (accel < -limit) {
            *vel = -limit;
        }
        *pos = *pos + *vel;
    }
}

static __inline__ float SetLengthXZ(V3 *v, float size)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = size / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void CopyV2(V2 *d, V2 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void OffsetXZ(V3 *out, V2 *to, V4 *from)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void ScaleV3(V3 *out, V3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddV3(V4 *v, V3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static __inline__ void CopyV4(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void GetXZ(V2 *out, V4 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void SetXZ(V4 *v, V2 *in)
{
    v->x = in->x;
    v->z = in->z;
}

int func_162408(Object *o)
{
    Mover *mover = o->mover;
    SpringSettings *settings = &D_002333A0;
    int fast = mover->leader->settings->fast != 0;
    float target_speed = 0.16f;
    float distance;
    V3 step;
    V2 target;
    V3 direction;

    if (fast)
        target_speed = 0.32f;
    StepSpring(&mover->speed, &mover->acceleration, target_speed, settings->gain, settings->damping, settings->limit,
               MinInt((int)(D_00203F1C * 59.998802f), 2));

    direction.y = 0.0f;
    CopyV2(&target, &mover->target);
    OffsetXZ(&direction, &target, &o->position);
    distance = SetLengthXZ(&direction, 1.0f);
    ScaleV3(&step, &direction, mover->speed);

    if (distance <= mover->speed + 0.1f) {
        V2 saved;

        GetXZ(&saved, &o->position);
        SetXZ(&o->position, &mover->target);
        o->position.y -= 1.313f;
        if (func_014AA0(&o->position, 0, 1, 0.2f) == 0)
            SetXZ(&o->position, &saved);
        o->position.y += 1.313f;
        return 0;
    } else {
        V4 saved;
        Matrix rotation;
        float ground;

        CopyV4(&saved, &o->position);
        AddV3(&o->position, &step);
        o->position.y -= 1.313f;
        if (func_014AA0(&o->position, &ground, 1, 2.0f) == 0)
            CopyV4(&o->position, &saved);
        o->position.y += 1.313f;
        func_12A328(&rotation, &mover->axis, fast ? (0.20943953f * STEP) : (0.104719765f * STEP));
        func_12B100(&o->axes, &o->axes, &rotation);
        return 1;
    }
}
