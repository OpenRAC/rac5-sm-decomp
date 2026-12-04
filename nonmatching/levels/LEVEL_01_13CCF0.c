/* LEVEL_01.REL:0x13CCF0. Advance along the target direction and resolve contact. */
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

extern int func_01F7D0(Vec3 *point, Vec3 *normal, Vec3 *end,
                       int mask, void *exclude, float height);

void func_13CCF0(Obj *obj, State *state)
{
    Vec3 heading, contact, normal;
    float distance;
    float travel;
    int hit;
    const float offset = 0.21457f;

    func_13DF00(obj, state, &heading, &distance);
    Approach(&state->speed, &state->speed_velocity, 0.7666667f, &D_0021B548.speed_gains);
    travel = state->speed < distance ? state->speed : distance;
    obj->position.x += heading.x * travel;
    obj->position.y += heading.y * travel;
    obj->position.z += heading.z * travel;

    Steer(obj, state, &heading);
    contact.x = obj->position.x + obj->up.x * offset;
    contact.y = obj->position.y + obj->up.y * offset;
    contact.z = obj->position.z + obj->up.z * offset;
    state->flags |= 8;
    hit = func_01F7D0(&contact, &normal, &contact, 0x68, 0, 0.5f);
    state->flags &= ~8;
    obj->position.x = contact.x + obj->up.x * -offset;
    obj->position.y = contact.y + obj->up.y * -offset;
    obj->position.z = contact.z + obj->up.z * -offset;
    if (hit != 0)
        func_13A5B0(obj, 0xa, 0);
}

/* Isolated link at LEVEL_01.REL 0x13CCF0 with gnu-ee-trial-divpad / gnu-ee-trial:
 * 1292 of 1332 bytes, 329 differing words, first at +0x0.
 * Establish the caller invariant for an initialized heading and distance on
 * this action path and recover the three step-loop lifetimes before retesting
 * the named sqrtf site.
 */
