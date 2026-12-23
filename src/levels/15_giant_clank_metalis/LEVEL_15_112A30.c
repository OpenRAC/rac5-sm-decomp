/* RAC5 role
 * Symbol: func_112A30
 * Name: UpdateSeekingBeam
 * Kind: descriptive
 * Subsystem: Giant Clank / Beam particles
 * Confidence: high
 * Behavior: Moves one beam particle toward its target point. It mixes the
 *   launch direction with an acceleration toward the target, damps and limits
 *   the speed, and builds the axes from the acceleration and the reversed
 *   heading. When the particle is near, or has flown sideways for too long, it
 *   starts a timed approach that blends position and axes into the target; at
 *   the end it leaves its state and enters state 3 of the table D_00170328.
 * Evidence: func_110B20 aims the stored direction at D_002ECBA8, func_0ED388
 *   blends two directions, func_0EB9C8 builds the axes, and func_0FCE88 queues
 *   the callback func_0FD0E0 when the approach starts. The state records and
 *   their enter and leave hooks are those of LEVEL_15_110E90.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x112A30, LEVEL_21.REL + 0x112A30; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x112A30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle Particle;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad_00[8];
    void (*enter)(Particle *o);
    void (*leave)(Particle *o);
    char pad_10[0xC];
} State;

typedef struct {
    char pad_00[0x18];
    float acceleration_18;
    float speed_limit_1C;
    char pad_20[0x18];
    float near_38;
    float time_lo_3C;
    float time_hi_40;
    float damping_44;
    float launch_step_48;
    float ratio_4C;
} Config;

struct Particle {
    char pad_00[4];
    int state_04;
    Vec3 position_08;
    Vec3 velocity_14;
    Vec3 launch_20;
    float launch_time_2C;
    float approach_30;
    float approach_step_34;
    float patience_38;
    unsigned char approaching_3C;
    char pad_3D[0x3F];
    Transform basis_7C;
    Transform rotation_AC;
    Transform transform_DC;
    char pad_10C[4];
    char queue_110[0x110];
    char pad_220[0xC];
    Vec3 target_22C;
    Vec3 aim_238;
    float scale_244;
    char pad_248[0xC];
    Config *config_254;
    char pad_258[0x74];
    float strength_2CC;
};

typedef struct {
    State states[5];
} StateTable;

typedef struct {
    StateTable *table;
} StateSlot;

extern StateSlot D_00170328;
extern Vec3 D_0016C5F8;
extern Vec3 D_002ECBA8;
extern Vec3 D_002F3D68[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_110B20(Particle *o, Vec3 *point);
extern void func_0ED388(Vec3 *out, Vec3 *from, Vec3 *to, float fraction);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *up_hint, Vec3 *right_hint);
extern char *func_0FCE88(char *queue, void (*callback)(void *out, void *entry, float weight), float step);
extern void func_0FD0E0(void *out, void *entry, float weight);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);
extern void func_0ECE10(int flag, Transform *m, float x, float y, float z);

static __inline__ void Copy(Vec3 *o, Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void Add(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *o, float k, Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ void ScaleBy(Vec3 *o, float k)
{
    o->x = o->x * k;
    o->y = o->y * k;
    o->z = o->z * k;
}

static __inline__ void Negate(Vec3 *o, Vec3 *v)
{
    o->x = -v->x;
    o->y = -v->y;
    o->z = -v->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Blend(Vec3 *o, Vec3 *a, Vec3 *b, float t)
{
    float s = 1.0f - t;

    o->x = a->x * s + b->x * t;
    o->y = a->y * s + b->y * t;
    o->z = a->z * s + b->z * t;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float AtLeastZero(float x)
{
    return (x + fabsf(x)) * 0.5f;
}

/* Limits a value without a branch. */
static __inline__ float Clamp(float x, float lo, float hi)
{
    float top = hi + hi;
    float raised = x + lo + fabsf(lo - x);

    return (raised + top - fabsf(top - raised)) * 0.25f;
}

static __inline__ float NormalizeOr(Vec3 *o, Vec3 *v, Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;
    float inverse;

    if (square < 2.3841858e-07f) {
        Copy(o, fallback);
        return 0.0f;
    }
    length = Sqrt(square);
    inverse = 1.0f / length;
    Scale(o, inverse, v);
    return length;
}

static __inline__ float EaseInOut(float t)
{
    float s;

    if (t < 0.5f) {
        return (t + t) * t;
    }
    s = 1.0f - t;
    return 1.0f - (s + s) * s;
}

void func_112A30(Particle *o)
{
    Vec3 offset;
    Vec3 direction;
    Vec3 steer;
    Vec3 force;
    Vec3 heading;
    Vec3 forward;
    Vec3 up;
    Vec3 blended_forward;
    Vec3 blended_up;
    Vec3 *world = D_002F3D68;
    Config *config = o->config_254;
    unsigned char approaching = o->approaching_3C;
    float t = 0.0f;
    float launch;
    float distance;
    float inverse;
    float speed;
    float patience;
    float time;

    if (approaching) {
        t = o->approach_30 + o->approach_step_34;
        if (t > 1.0f) {
            Copy(&o->basis_7C.position, &o->target_22C);
            if (D_00170328.table->states[o->state_04].leave != 0) {
                D_00170328.table->states[o->state_04].leave(o);
            }
            o->state_04 = 3;
            if (D_00170328.table->states[3].enter != 0) {
                D_00170328.table->states[3].enter(o);
            }
            return;
        }
        o->approach_30 = t;
    }
    launch = AtLeastZero(o->launch_time_2C - config->launch_step_48);
    o->launch_time_2C = launch;
    Sub(&offset, &o->target_22C, &o->position_08);
    distance = Length(&offset);
    if (distance > 0.00048828125f) {
        inverse = 1.0f / distance;
        Scale(&direction, inverse, &offset);
        Scale(&steer, config->acceleration_18, &direction);
    } else {
        Copy(&direction, &o->basis_7C.axis[2]);
        Copy(&steer, &D_0016C5F8);
    }
    Blend(&force, &steer, &o->launch_20, launch);
    ScaleBy(&o->velocity_14, config->damping_44);
    Add(&o->velocity_14, &o->velocity_14, &force);
    speed = NormalizeOr(&heading, &o->velocity_14, &o->basis_7C.axis[2]);
    if (config->speed_limit_1C < speed) {
        Scale(&o->velocity_14, config->speed_limit_1C, &heading);
        o->strength_2CC = 1.0f;
    } else {
        o->strength_2CC = speed * config->ratio_4C;
    }
    Add(&o->position_08, &o->position_08, &o->velocity_14);
    NormalizeOr(&forward, &force, &o->basis_7C.axis[2]);
    Negate(&up, &heading);
    if (approaching) {
        float eased = EaseInOut(t);

        Blend(&o->basis_7C.position, &o->position_08, &o->target_22C, eased);
        func_110B20(o, &D_002ECBA8);
        func_0ED388(&blended_forward, &forward, &o->aim_238, eased);
        func_0ED388(&blended_up, &up, &world[1], eased);
        func_0EB9C8(&o->basis_7C.axis[0], &o->basis_7C.axis[1], &blended_forward, &blended_up, &o->basis_7C.axis[0]);
        Copy(&o->basis_7C.axis[2], &blended_forward);
        o->strength_2CC = (1.0f - eased) * 0.0f + 1.0f;
    } else {
        Copy(&o->basis_7C.position, &o->position_08);
        func_0EB9C8(&o->basis_7C.axis[0], &o->basis_7C.axis[1], &forward, &up, &o->basis_7C.axis[0]);
        Copy(&o->basis_7C.axis[2], &forward);
        if (fabsf(Dot(&direction, &heading)) < 0.17f) {
            patience = o->patience_38 - 1.0f;
        } else {
            patience = 30.0f;
        }
        o->patience_38 = patience;
        if (distance <= config->near_38 || patience < 0.0f) {
            o->approaching_3C = 1;
            time = Clamp(distance * config->ratio_4C, config->time_lo_3C, config->time_hi_40);
            o->approach_30 = 0.0f;
            o->approach_step_34 = 1.0f / time;
            func_0FCE88(o->queue_110, func_0FD0E0, o->approach_step_34);
        }
    }
    func_0EC3A0(&o->transform_DC, &o->rotation_AC, &o->basis_7C);
    func_0ECE10(0, &o->transform_DC, o->scale_244, o->scale_244, o->scale_244);
}
