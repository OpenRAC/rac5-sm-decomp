/* LEVEL_01.REL:0x13C8E8. Steer toward the current target and arm the next action. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    char pad3c[0x28];
    unsigned int flags;
    char pad68[8];
    float timer;
} Obj;

typedef struct {
    float response, damping, limit;
} Gains;

typedef struct {
    float max_distance, min_facing;
    char pad08[8];
    Gains speed_gains;
    char pad1c[4];
    Gains facing_gains;
} Tuning;

typedef struct {
    char pad00[0xc];
    unsigned short flags;
    char pad0e[0xe];
    float x_velocity, z_velocity;
    char pad24[0xc];
    float speed, speed_velocity;
    char pad38[0x34];
    Obj *target;
    char pad70[0x74];
    int countdown;
    char pad_e8[0xa];
    unsigned char timer_enabled;
    char pad_f3;
    unsigned char ready;
} State;

extern float D_001EF29C;
extern Vec3 D_00217E88;
extern Tuning D_0021B548;
extern float sqrtf(float value);
extern int func_13DF00(Obj *obj, State *state, Vec3 *heading, float *distance);
extern void func_13A5B0(Obj *obj, int next, int force);

static inline void Approach(float *value, float *velocity, float target,
                            const Gains *gains)
{
    float response = gains->response;
    float damping = gains->damping;
    float limit = gains->limit;
    int steps = (int)(D_001EF29C * 59.998802f);

    if (steps > 2)
        steps = 2;
    while (steps > 0) {
        float speed = (target - *value) * response - *velocity * damping;
        if (limit < speed)
            speed = limit;
        else if (speed < -limit)
            speed = -limit;
        *velocity = speed;
        *value += speed;
        --steps;
    }
}

static inline Vec3 Cross(const Vec3 *a, const Vec3 *b)
{
    Vec3 v;

    v.x = a->y * b->z - a->z * b->y;
    v.y = a->z * b->x - a->x * b->z;
    v.z = a->x * b->y - a->y * b->x;
    return v;
}

static inline void Steer(Obj *obj, State *state, const Vec3 *heading)
{
    const Gains *gains = &D_0021B548.facing_gains;
    float length_squared;

    Approach(&obj->forward.x, &state->x_velocity, heading->x, gains);
    obj->forward.y = 0.0f;
    Approach(&obj->forward.z, &state->z_velocity, heading->z, gains);
    length_squared = obj->forward.x * obj->forward.x + obj->forward.z * obj->forward.z;
    if (!(length_squared < 2.384185791015625e-7f)) {
        float inv_length = 1.0f / sqrtf(length_squared);
        obj->forward.x = inv_length * obj->forward.x;
        obj->forward.z = inv_length * obj->forward.z;
    }
    obj->right = Cross(&D_00217E88, &obj->forward);
    obj->up = Cross(&obj->forward, &obj->right);
}

extern void func_13D888(Obj *obj, State *state);

void func_13C8E8(Obj *obj, State *state)
{
    Vec3 heading;
    float distance;
    float facing;
    int countdown;

    func_13D888(obj, state);
    if (obj->timer < 0.0f && state->timer_enabled) {
        func_13A5B0(obj, 0xb, 0);
        return;
    }
    countdown = (int)((unsigned int)state->countdown - 1U);
    state->countdown = countdown < 0 ? 0 : countdown;
    if (state->target == 0) {
        func_13A5B0(obj, 0xf, 0);
        return;
    }
    func_13DF00(obj, state, &heading, &distance);
    Steer(obj, state, &heading);
    if (state->target != 0 && (state->target->flags & 0x40e) != 0)
        state->target = 0;

    facing = obj->forward.x * heading.x + obj->forward.z * heading.z;
    if (D_0021B548.min_facing <= facing && distance <= D_0021B548.max_distance &&
        state->countdown == 0) {
        state->countdown = 60;
        state->ready = 1;
    }
}

/* Isolated link at LEVEL_01.REL 0x13C8E8 with pinned / gnu-ee-trial:
 * 1036 of 1032 bytes, 245 differing words, first at +0x0.
 * Recover the separate lifetimes of the step-count and target-angle
 * temporaries while checking the shared gains and the sqrtf call at each
 * placement.
 */
