/* USA LEVEL_01.REL:0x048948. pinned links 1284 of 1440 bytes.
 * 349 differing words, first at +0x0. No matching credit.
 * Compare the signed and unsigned step counts and verify the shorter multiplayer placements.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 value;
    float w;
} Vec4;

typedef struct {
    char reserved[0x200];
    Vec4 heading;
    Vec4 target;
    float rate;
    char reserved_224[0x0c];
    float gain;
    float damping;
    float limit;
    char reserved_23c[0x18];
    float strength;
    char reserved_258[4];
    float strength_rate;
    float strength_gain;
    float strength_damping;
    float strength_limit;
    float movement;
    char reserved_270[4];
    float cross_y;
} Steering;

extern float D_001EF29C;
extern float sqrtf(float);
extern float func_123A08(const Vec3 *, const Vec3 *, int);
extern unsigned int func_1EB278(float);
extern void func_048818(Vec4 *, Vec4 *, const Vec3 *, float);

static __inline__ float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale(Vec3 *v, float factor)
{
    v->x *= factor;
    v->y *= factor;
    v->z *= factor;
}

static __inline__ float wrap(float angle)
{
    if (3.1415927f < angle) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static __inline__ void step_rate(float *rate, float delta, float gain, float damping, float limit)
{
    float speed = delta * gain - *rate * damping;
    *rate = speed;
    if (limit < speed) {
        *rate = limit;
    } else if (speed < -limit) {
        *rate = -limit;
    }
}

float func_048948(Steering *state)
{
    Vec4 perturbed;
    Vec4 *input = &state->heading;
    float angle;
    float magnitude;
    float strength_target;
    float gain, damping, limit;
    float turn;
    float length_sq;
    int strength_steps;
    unsigned int turn_steps;
    unsigned int i;

    scale(&state->heading.value, 1.0f / sqrtf(length_squared(&state->heading.value)));
    scale(&state->target.value, 1.0f / sqrtf(length_squared(&state->target.value)));
    angle = func_123A08(&state->heading.value, &state->target.value, 1);
    magnitude = __builtin_fabsf(angle);
    if (magnitude < 0.017f || state->movement <= 0.0001f) {
        state->rate = 0.0f;
        state->strength_rate = 0.0f;
        return angle;
    }

    if (3.1241393f < magnitude) {
        perturbed.value.x = state->heading.value.x + 0.001f;
        perturbed.value.y = state->heading.value.y + 0.001f;
        perturbed.value.z = state->heading.value.z + 0.001f;
        perturbed.w = 0.0f;
        input = &perturbed;
    }

    state->cross_y = -(state->heading.value.x * state->target.value.z
                     - state->heading.value.z * state->target.value.x);
    strength_target = 0.65f;
    if (state->movement < 1.0f) {
        strength_target = 1.5707964f < magnitude ? 0.25f : 0.1f;
    } else if (0.34906587f < magnitude) {
        strength_target = 1.3f;
    }

    strength_steps = (int)(D_001EF29C * 59.998802f);
    if (2 < strength_steps) {
        strength_steps = 2;
    }
    gain = state->strength_gain;
    damping = state->strength_damping;
    limit = state->strength_limit;
    while (strength_steps > 0) {
        step_rate(&state->strength_rate, strength_target - state->strength, gain, damping, limit);
        --strength_steps;
        state->strength += state->strength_rate;
    }

    turn = 0.0f;
    gain = state->strength * state->gain;
    damping = state->damping;
    limit = state->limit;
    turn_steps = func_1EB278(D_001EF29C * 59.998802f);
    if (2u < turn_steps) {
        turn_steps = 2;
    }
    for (i = 0; i < turn_steps; ++i) {
        step_rate(&state->rate, wrap(angle - turn), gain, damping, limit);
        turn = wrap(turn + state->rate);
    }

    func_048818(&state->heading, input, &state->target.value, turn);
    state->heading.value.y = 0.0f;
    length_sq = length_squared(&state->heading.value);
    if (!(length_sq < 2.3841858e-7f)) {
        scale(&state->heading.value, 1.0f / sqrtf(length_sq));
    }
    return magnitude - __builtin_fabsf(turn);
}
