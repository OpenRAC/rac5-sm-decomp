/* USA LEVEL_01.REL 0x02FB28, 832-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 788 bytes with 206 differing words,
 * first difference +0x0 in LEVEL_01.
 * Recover the per-pass distance temporaries and limits from the two direct
 * callers so that the duplicated spring update and sqrtf scheduling can be
 * compared separately.
 */
typedef struct {
    float x, z;
    char pad8[0x14];
    float distance, velocity;
} DistanceState;

typedef struct {
    float stiffness, damping, limit;
    char padC[0xc];
    float target;
} DistanceParams;

extern float D_001EF29C;
extern float sqrtf(float);

static inline void advance(DistanceState *state, float target,
                           float stiffness, float damping, float limit, int steps)
{
    while (steps > 0) {
        float velocity = (target - state->distance) * stiffness - state->velocity * damping;
        state->velocity = velocity;
        if (limit < velocity)
            state->velocity = limit;
        else if (velocity < -limit)
            state->velocity = -limit;
        --steps;
        state->distance += state->velocity;
    }
}

void func_02FB28(DistanceState *state, const float *position,
                 const DistanceParams *params, unsigned long flags)
{
    const float threshold = 1.0f / 30.0f;
    float target = params->target;
    int frame_steps;
    int max_steps = 2;
    int *selected;

    if ((flags & 0x40) != 0 && threshold < target) {
        float x = state->x - position[0];
        float z = state->z - position[2];
        float near = state->distance + 0.15f;
        float far = near + 1.0f;
        float length_squared = x * x + z * z;
        if (near * near < length_squared && length_squared < far * far) {
            float length = sqrtf(length_squared);
            frame_steps = (int)(D_001EF29C * 59.998802f);
            selected = frame_steps < max_steps ? &frame_steps : &max_steps;
            advance(state, (params->target - threshold) * (length - near) + threshold,
                    params->stiffness, params->damping, params->limit, *selected);
        } else {
            frame_steps = (int)(D_001EF29C * 59.998802f);
            selected = frame_steps < max_steps ? &frame_steps : &max_steps;
            advance(state, target, params->stiffness, params->damping, params->limit, *selected);
        }
    } else {
        frame_steps = (int)(D_001EF29C * 59.998802f);
        selected = frame_steps < max_steps ? &frame_steps : &max_steps;
        advance(state, target, params->stiffness, params->damping, params->limit, *selected);
    }
}
