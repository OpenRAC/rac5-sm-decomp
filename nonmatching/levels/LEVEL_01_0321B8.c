/* USA LEVEL_01.REL:0x0321B8, 1608-byte body.
 * pinned / gnu-ee-trial links 1532 bytes.
 * 381 differing words, first at +0x8.
 * Reopen with reviewed trace-helper and waypoint contracts and the original
 * scalar spring and square-root schedules.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 heading;
    char pad2c[4];
    Vec3 position;
} Actor;

typedef struct {
    Vec3 position;
    char pad0c[4];
} Waypoint;

typedef struct {
    char pad00[4];
    Waypoint *points;
} Path;

typedef struct {
    char data[0x18];
} Edge;

typedef struct {
    float origin_x, origin_z;
    float target_x, target_z;
    float heading_x_rate, heading_z_rate;
    Path *path;
    char pad1c[4];
    float speed, speed_rate;
    Edge *edges;
    unsigned char current, desired;
    char pad2e[2];
    void *trace;
} Traverse;

typedef struct {
    float speed_gain, speed_damping, speed_limit;
    float heading_coefficients[3];
    float target_speed, allowance;
} Parameters;

extern float D_001EF29C;
extern float sqrtf(float);
extern float fabsf(float);
extern int func_033430(Vec3 *edge_start, Edge *edge, Vec3 *position);
extern void func_032D28(Traverse *state, Vec3 *position);
extern int func_033008(Traverse *state, Vec3 *position, unsigned int index);
extern void func_033AF0(void *trace, Vec3 *delta, Vec3 *position, Traverse *state);
extern void func_013878(Actor *actor, float *x_rate, float *z_rate,
                       float *target, float *coefficients);
extern int func_014058(int position, int out, int option, float limit);

static __inline__ void StepSpeed(Traverse *state, Parameters *cfg, float target)
{
    int steps = (int)(D_001EF29C * 59.998802185058594f);
    int max_steps = 2;
    int count = *(steps < max_steps ? &steps : &max_steps);
    float *speed = &state->speed;
    float *rate = &state->speed_rate;
    float gain = cfg->speed_gain;
    float damp = cfg->speed_damping;
    float limit = cfg->speed_limit;

    if (count > 0) {
        do {
            float next = (target - *speed) * gain - *rate * damp;

            *rate = next;
            if (limit < next)
                *rate = limit;
            else if (next < -limit)
                *rate = -limit;
            count--;
            *speed += *rate;
        } while (count != 0);
    }
}

int func_0321B8(Traverse *state, Actor *actor, Parameters *cfg, unsigned int flags)
{
    Vec3 *position = &actor->position;
    Vec3 step;
    Vec3 delta;
    float target = cfg->target_speed;
    float distance;
    float step_length;

    if ((flags & 0x40) != 0 && (1.0f / 30.0f) < target) {
        float dx = state->target_x - position->x;
        float dz = state->target_z - position->z;
        float lower = state->speed + cfg->allowance;
        float upper = lower + 1.0f;
        float distance_squared = dx * dx + dz * dz;

        if (lower * lower < distance_squared && distance_squared < upper * upper) {
            target = (cfg->target_speed - (1.0f / 30.0f)) *
                     (sqrtf(distance_squared) - lower) + (1.0f / 30.0f);
            StepSpeed(state, cfg, target);
        } else {
            StepSpeed(state, cfg, target);
        }
    } else {
        StepSpeed(state, cfg, cfg->target_speed);
    }
    step.x = actor->heading.x * state->speed;
    step.y = actor->heading.y * state->speed;
    step.z = actor->heading.z * state->speed;
    delta.x = state->origin_x - position->x;
    delta.y = 0.0f;
    delta.z = state->origin_z - position->z;
    distance = sqrtf(delta.x * delta.x + delta.z * delta.z);
    step_length = sqrtf(step.x * step.x + step.z * step.z);

    if (state->current < state->desired) {
        unsigned char next = state->current + 1;
        if (func_033430(&state->path->points[next].position, &state->edges[next], position)) {
            state->current++;
            func_032D28(state, position);
        }
    } else if (state->current > state->desired) {
        unsigned int current = state->current;
        if (!func_033430(&state->path->points[current].position, &state->edges[current], position)) {
            state->current--;
            func_032D28(state, position);
        }
    } else if (distance <= step_length + cfg->allowance) {
        float old_x = position->x;
        float old_z = position->z;

        position->x = state->target_x;
        position->z = state->target_z;
        func_033008(state, position, state->current);
        if (!func_014058((int)position, 0, 0, 0.4f)) {
            position->x = old_x;
            position->z = old_z;
        }
        return 0;
    }

    position->x += step.x;
    position->y += step.y;
    position->z += step.z;
    if (fabsf(distance) <= 1.0e-5f) {
        delta.x = actor->heading.x;
        delta.z = actor->heading.z;
    } else {
        float inv_distance = 1.0f / distance;
        delta.x *= inv_distance;
        delta.z *= inv_distance;
    }
    if (state->trace != 0)
        func_033AF0(state->trace, &delta, position, state);
    func_033008(state, position, state->current);
    func_013878(actor, &state->heading_x_rate, &state->heading_z_rate,
                 &delta.x, cfg->heading_coefficients);
    func_014058((int)position, 0, 0, 0.4f);
    return 1;
}
