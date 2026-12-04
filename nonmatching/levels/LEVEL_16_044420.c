/* LEVEL_16:0x044420. Advances the horizontal turning controller and returns its residual angle. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    char pad_000[0x200];
    Vec4 facing;
    Vec4 target;
    float turn_velocity;
    char pad_224[0xC];
    float turn_spring, turn_damping, turn_limit;
    char pad_23C[0x18];
    float gain;
    char pad_258[4];
    float gain_velocity;
    float gain_spring, gain_damping, gain_limit;
    float turn_enabled;
    char pad_270[4];
    float side;
} Controller;

extern float D_0019AD24;
extern float sqrtf(float);
extern float fabsf(float);
extern float func_103310(const Vec4 *a, const Vec4 *b, int normalized);
extern unsigned int func_196D18(float);
extern void func_0442F0(Vec4 *out, Vec4 *vector, const Vec3 *other, float angle);

static __inline__ float length_squared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void scale_direction(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float wrap_angle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

float func_044420(Controller *controller)
{
    Vec4 adjusted;
    Vec4 *original = &controller->facing;
    float angle, magnitude, amount, gain_target, gain_limit;
    int gain_steps[2];
    int *selected_gain_steps;
    int i;
    unsigned int turn_steps[2];
    unsigned int *selected_turn_steps;
    unsigned int j;
    float gain, damp, max_turn, length2;

    scale_direction(&controller->facing, 1.0f / sqrtf(length_squared(&controller->facing)));
    scale_direction(&controller->target, 1.0f / sqrtf(length_squared(&controller->target)));
    angle = func_103310(&controller->facing, &controller->target, 1);
    magnitude = fabsf(angle);
    if (magnitude < 0.017f || !(controller->turn_enabled > 0.0001f)) {
        controller->turn_velocity = 0.0f;
        controller->gain_velocity = 0.0f;
        return angle;
    }
    if (magnitude > 3.1241393f) {
        adjusted.x = original->x + 0.001f;
        adjusted.y = original->y + 0.001f;
        adjusted.z = original->z + 0.001f;
        adjusted.w = 0.0f;
        original = &adjusted;
    }
    controller->side = -(controller->facing.x * controller->target.z -
                         controller->facing.z * controller->target.x);

    gain_target = 1.0f;
    if (controller->turn_enabled < 1.0f) {
        gain_target = 0.1f;
        if (magnitude > 1.5707964f)
            gain_target = 0.25f;
    } else if (magnitude > 0.34906587f) {
        gain_target = 2.0f;
    }
    gain_steps[0] = (int)(D_0019AD24 * 59.998802f);
    gain_steps[1] = 2;
    selected_gain_steps = gain_steps[0] < 2 ? &gain_steps[0] : &gain_steps[1];
    gain_limit = controller->gain_limit;
    for (i = *selected_gain_steps; i > 0; --i) {
        float velocity = (gain_target - controller->gain) * controller->gain_spring -
                         controller->gain_velocity * controller->gain_damping;
        controller->gain_velocity = velocity;
        if (velocity > gain_limit)
            controller->gain_velocity = gain_limit;
        else if (velocity < -gain_limit)
            controller->gain_velocity = -gain_limit;
        controller->gain += controller->gain_velocity;
    }

    amount = 0.0f;
    gain = controller->gain * controller->turn_spring;
    damp = controller->turn_damping;
    max_turn = controller->turn_limit;
    turn_steps[0] = func_196D18(D_0019AD24 * 59.998802f);
    turn_steps[1] = 2;
    selected_turn_steps = turn_steps[0] < 2 ? &turn_steps[0] : &turn_steps[1];
    for (j = 0; j < *selected_turn_steps; ++j) {
        float error = wrap_angle(angle - amount);
        float velocity = error * gain - controller->turn_velocity * damp;
        controller->turn_velocity = velocity;
        if (velocity > max_turn)
            controller->turn_velocity = max_turn;
        else if (velocity < -max_turn)
            controller->turn_velocity = -max_turn;
        amount = wrap_angle(amount + controller->turn_velocity);
    }

    func_0442F0(&controller->facing, original, (const Vec3 *)&controller->target, amount);
    controller->facing.y = 0.0f;
    length2 = length_squared(&controller->facing);
    if (!(length2 < 2.3841858e-7f))
        scale_direction(&controller->facing, 1.0f / sqrtf(length2));
    return magnitude - fabsf(amount);
}

/* gnu-ee-trial-divpad, 5 linked USA placements. 1384/1424 bytes, 337 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Recover the orientation and force vector lifetimes before pursuing per-placement local bindings in the strict resolver.
 */
