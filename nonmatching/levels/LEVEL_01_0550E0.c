/* USA LEVEL_01.REL:0x0550E0, 1616-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 1604 bytes across 20 reviewed
 * placements. First differing word +0x00. The source recovers the two
 * steering updates, projection and normalized heading. Retry with the
 * original scratch layout and the selected-pointer form of the step clamps.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis;
    float w;
} Vec4;

typedef struct {
    char pad00[0x20];
    Vec3 fallback;
    char pad2C[0x1D4];
    Vec4 heading;
    Vec4 target;
    float turn_velocity;
    char pad224[0xC];
    float turn_gain, turn_damping, turn_limit;
    char pad23C[0x18];
    float steering;
    char pad258[4];
    float steering_velocity, steering_gain, steering_damping, steering_limit;
    float tracking;
    char pad270[4];
    float cross;
} Steering;

extern float D_001EF29C;
extern float sqrtf(float);
extern float func_123A08(const Vec3 *, const Vec3 *, int);
/* This Level 01 entry is the retail fptoui conversion helper. */
extern unsigned int func_1EB278(float);
extern void func_1262E8(float, Vec3 *, const Vec3 *, const Vec3 *);

static __inline__ float squared_length(Vec3 v)
{
    return (v.x * v.x + v.y * v.y) + v.z * v.z;
}

static __inline__ Vec3 normalize(Vec3 v, const Vec3 *fallback)
{
    float length = squared_length(v);

    if (length < 0.0000002384185791015625f)
        return *fallback;

    length = 1.0f / sqrtf(length);
    v.x = length * v.x;
    v.y = length * v.y;
    v.z = length * v.z;
    return v;
}

static __inline__ float limit(float value, float maximum)
{
    if (maximum < value)
        return maximum;
    if (value < -maximum)
        return -maximum;
    return value;
}

static __inline__ float wrap_angle(float angle)
{
    if (3.1415927f < angle)
        return angle - 6.2831855f;
    if (angle < -3.1415927f)
        return angle + 6.2831855f;
    return angle;
}

float func_0550E0(Steering *state, const Vec3 *normal)
{
    Vec3 heading = normalize(state->heading.axis, &state->fallback);
    Vec3 target = normalize(state->target.axis, &state->fallback);
    float angle = func_123A08(&heading, &target, 1);
    float magnitude = __builtin_fabsf(angle);
    const Vec3 *from = &state->heading.axis;
    Vec4 adjusted;
    float steering_goal = 1.0f;
    float rotated = 0.0f;
    float gain, damping, maximum, projection;
    int steps;
    unsigned int turn_steps, i;

    if (magnitude < 0.017f || state->tracking <= 0.0001f) {
        state->turn_velocity = 0.0f;
        state->steering_velocity = 0.0f;
        return angle;
    }

    if (3.1241393f < magnitude) {
        adjusted.axis.x = state->heading.axis.x + 0.001f;
        adjusted.axis.y = state->heading.axis.y + 0.001f;
        adjusted.axis.z = state->heading.axis.z + 0.001f;
        adjusted.w = 0.0f;
        from = &adjusted.axis;
    }

    state->cross = -(state->heading.axis.x * state->target.axis.z -
                     state->heading.axis.z * state->target.axis.x);
    if (state->tracking < 1.0f)
        steering_goal = 1.5707964f < magnitude ? 0.3f : 0.1f;

    maximum = state->steering_limit;
    steps = (int)(D_001EF29C * 59.998802f);
    if (steps > 1)
        steps = 2;
    while (steps > 0) {
        state->steering_velocity =
            (steering_goal - state->steering) * state->steering_gain -
            state->steering_velocity * state->steering_damping;
        state->steering_velocity = limit(state->steering_velocity, maximum);
        state->steering += state->steering_velocity;
        steps--;
    }

    gain = state->steering * state->turn_gain;
    damping = state->turn_damping;
    maximum = state->turn_limit;
    turn_steps = func_1EB278(D_001EF29C * 59.998802f);
    if (turn_steps > 1)
        turn_steps = 2;
    for (i = 0; i < turn_steps; i++) {
        float error = wrap_angle(angle - rotated);

        state->turn_velocity = error * gain - state->turn_velocity * damping;
        state->turn_velocity = limit(state->turn_velocity, maximum);
        rotated = wrap_angle(rotated + state->turn_velocity);
    }

    func_1262E8(rotated, &state->heading.axis, from, &state->target.axis);
    projection = (state->heading.axis.x * normal->x + state->heading.axis.y * normal->y) +
                 state->heading.axis.z * normal->z;
    state->heading.axis.x -= projection * normal->x;
    state->heading.axis.y -= projection * normal->y;
    state->heading.axis.z -= projection * normal->z;
    state->heading.w = 0.0f;
    {
        float length = squared_length(state->heading.axis);

        if (!(length < 0.0000002384185791015625f)) {
            float scale = 1.0f / sqrtf(length);

            state->heading.axis.x *= scale;
            state->heading.axis.y *= scale;
            state->heading.axis.z *= scale;
        }
    }
    return magnitude - __builtin_fabsf(rotated);
}
