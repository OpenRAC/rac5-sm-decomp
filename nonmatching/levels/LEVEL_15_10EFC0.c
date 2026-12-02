/* LEVEL_15:0x10EFC0. Initializes the launch displacement, travel curve and state payload. */
typedef struct { float x, y, z; } Vec3;
typedef struct {
    float first, second, third;
} AnimationRates;

typedef union {
    AnimationRates rates;
    int mode;
} AnimationConfig;

typedef struct {
    char pad_00[0xC];
    float limit, acceleration;
    char pad_14[0x44];
    AnimationConfig animation;
    char pad_64[0x68];
    char event[0x2C];
} MoveConfig;

typedef struct {
    int key;
    float weight;
    int value;
    int payload[19];
    char pad_58[0xB0];
    int first, count;
} EventQueue;

typedef struct {
    char pad_00[0xC];
    float travel, step, turn_point, decay, curve_factor;
    Vec3 displacement;
    unsigned char queued_turn;
    char pad_2D[3];
    float pose_base, pose_rate;
    char pad_38[4];
    float basis[9];
    Vec3 position;
    char pad_6C[0x90];
    EventQueue queue;
    Vec3 origin, target;
    char pad_224[0x20];
    AnimationConfig animation;
    char pad_250[0x84];
    MoveConfig *config;
    char pad_2D8[0xE0];
    float pose_time;
} Actor;

extern Vec3 D_002F3D68[3];
extern float sqrtf(float);
extern void func_0E5AD8(float *ramp, float *time, float *fraction,
                       float distance, float limit, float acceleration);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference_up, Vec3 *alternate);
extern void func_0E96C8(float *out, float *in);
extern int *func_0FCE60(EventQueue *queue, int key);
extern void func_0FD598(Actor *actor, int *payload, float weight);
extern void func_0FD520(int *payload, char *config);
extern void func_0FE8D8(char *object, int *state, int enabled);
extern void func_0FE850(AnimationRates *object, AnimationRates *config, float time, float scale);

void func_10EFC0(Actor *actor)
{
    MoveConfig *config = actor->config;
    Vec3 delta, forward, basis[3];
    float length2;
    float ramp, time, fraction, inverse_time, pose_rate, pose_base;

    delta.x = actor->target.x - actor->origin.x;
    delta.y = actor->target.y - actor->origin.y;
    delta.z = actor->target.z - actor->origin.z;
    length2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (length2 < 2.3841858e-7f) {
        forward.x = D_002F3D68[2].x;
        forward.y = D_002F3D68[2].y;
        forward.z = D_002F3D68[2].z;
    } else {
        float inv = 1.0f / sqrtf(length2);
        forward.x = inv * delta.x;
        forward.z = inv * delta.z;
        forward.y = inv * delta.y;
    }

    func_0E5AD8(&ramp, &time, &fraction,
                sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z),
                config->limit, config->acceleration);
    inverse_time = 1.0f / time;
    ramp *= inverse_time;
    pose_rate = 1.0f / (1.0f - ramp);
    pose_base = -ramp * pose_rate;
    func_0EB9C8(&basis[0], &basis[1], &forward, &D_002F3D68[1], &D_002F3D68[0]);
    basis[2].x = forward.x;
    basis[2].y = forward.y;
    basis[2].z = forward.z;
    actor->decay = 1.0f / fraction;
    actor->step = inverse_time;
    actor->turn_point = fraction;
    actor->travel = 0.0f;
    actor->curve_factor = 1.0f / (2.0f - fraction);
    actor->displacement = delta;
    actor->pose_base = pose_base;
    actor->pose_rate = pose_rate;
    actor->queued_turn = 0;
    func_0E96C8(actor->basis, &basis[0].x);

    actor->position.x = actor->origin.x;
    actor->position.y = actor->origin.y;
    actor->position.z = actor->origin.z;
    func_0FD520(func_0FCE60(&actor->queue, (int)func_0FD598), config->event);
    func_0FE8D8((char *)&actor->animation, &actor->config->animation.mode, 1);
    func_0FE850(&actor->animation.rates, &actor->config->animation.rates, 0.0f, 1.0f);
    actor->pose_time = 1.0f;
}

/* pinned, 2 linked USA placements. 708/732 bytes, 167 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Validate the queue callback contract and preserve the two distinct square-root schedules in the same transform block.
 */
