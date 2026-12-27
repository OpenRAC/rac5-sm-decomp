/* RAC5 role
 * Symbol: func_134EB8
 * Name: UpdateRiderLean
 * Kind: descriptive
 * Subsystem: Skyboard / Rider
 * Confidence: medium
 * Behavior: Per-frame update of a rider on a path. It splits the offset from
 *   the rider to its anchor along a stored axis and stores either the whole
 *   offset or the part across the axis as direction, depending on the mode,
 *   with the forward axis as fallback for zero. It normalizes the direction,
 *   picks a target of 0.089 or 0.067 by mode and moves a value towards it with
 *   a damped spring for at most two steps, then resets the animation state and
 *   stores the length of the velocity.
 * Evidence: The record offsets agree with the exact reset function of the
 *   same rider state; D_001752D8 is used there as the zero vector and
 *   D_0014E61C scaled by 59.998802 gives the number of steps. func_134CE8 is
 *   the accepted state setter. What the spring value drives is not known.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x136138
 */

/* LEVEL_22.REL:0x136138 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec3 velocity_00;
    Vec3 direction_0C;
    char pad_18[0x18];
    float value_30;
    float target_34;
    float change_38;
    char pad_3C[0xC];
    Vec3 anchor_48;
    char pad_54[0x38];
    Vec3 axis_8C;
    char pad_98[0x30];
    float speed_C8;
    char pad_CC[0x39];
    unsigned char mode_105;
} RiderState;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 side;
    Vec4 pos;
    char pad_40[0x14];
    void *path;
    RiderState *state;
} Rider;

extern float D_0014E61C;
extern Vec3 D_001752D8;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_134CE8(Rider *rider, int state);

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *d, float s, Vec3 *v)
{
    d->x = s * v->x;
    d->y = s * v->y;
    d->z = s * v->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

typedef struct {
    unsigned char value;
} Truth;

static __inline__ Truth Near(float a, float b)
{
    Truth near;

    near.value = fabsf(a - b) <= 1e-05f;
    return near;
}

static __inline__ Truth Equal(Vec3 *a, Vec3 *b)
{
    Truth equal;

    equal.value = 0;
    if (Near(a->x, b->x).value && Near(a->y, b->y).value && Near(a->z, b->z).value) {
        equal.value = 1;
    }
    return equal;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (length < 2.3841858e-07f) {
        return;
    }
    inverse = 1.0f / sqrtf(length);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Spring(float *value, float *change, float target, float stiffness, float damping, float most, int steps)
{
    int i;
    float next;

    for (i = 0; i < steps; i++) {
        next = (target - *value) * stiffness - *change * damping;
        *change = next;
        if (next > most) {
            *change = most;
        } else if (next < -most) {
            *change = -most;
        }
        *value += *change;
    }
}

void func_134EB8(Rider *rider)
{
    RiderState *state = rider->state;
    Vec3 delta;
    Vec3 along;
    Vec3 across;
    int steps;
    int limit;
    float target;
    float speed;

    if (rider->path == 0) {
        return;
    }
    if (state == 0) {
        return;
    }
    Subtract(&delta, &state->anchor_48, (Vec3 *)&rider->pos);
    Scale(&along, Dot(&state->axis_8C, &delta) / Dot(&state->axis_8C, &state->axis_8C), &state->axis_8C);
    Subtract(&across, &delta, &along);
    if (state->mode_105 == 1) {
        if (Dot(&along, &state->axis_8C) < 0.0f) {
            Copy(&state->direction_0C, &delta);
        } else {
            Copy(&state->direction_0C, &across);
        }
    } else if (state->mode_105 == 0) {
        Copy(&state->direction_0C, &across);
    } else {
        Copy(&state->direction_0C, &delta);
    }
    if (Equal(&state->direction_0C, &D_001752D8).value) {
        Copy(&state->direction_0C, (Vec3 *)&rider->forward);
    }
    Normalize(&state->direction_0C);
    if (state->mode_105 == 1 || state->mode_105 == 2) {
        state->target_34 = (0.0888889f * STEP * STEP);
    } else if (state->mode_105 == 0) {
        state->target_34 = (0.06666667f * STEP * STEP);
    }
    target = state->target_34;
    limit = 2;
    steps = (int)(D_0014E61C * 59.998802f);
    Spring(&state->value_30, &state->change_38, target, 0.05f, 0.2f, 10000.0f, *Min(&steps, &limit));
    speed = Length(&state->velocity_00);
    func_134CE8(rider, 0);
    state->speed_C8 = speed;
}
