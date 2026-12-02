/* USA REL update for the target-relative position and transition state. */
/* Pinned GCC emits a five-entry table. The linked prologue first differs at
 * +0x10. Revisit the two-tick filter and the three named sqrtf sites before
 * comparing table placement again.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved00[0x24];
    unsigned int class_id;
} TargetClass;

typedef struct TargetState TargetState;
typedef struct {
    Vec3 side;
    unsigned char reserved0c[4];
    Vec3 up;
    unsigned char reserved1c[4];
    Vec3 forward;
    unsigned char reserved2c[4];
    Vec3 position;
    unsigned char reserved3c[4];
    TargetClass *class_data;
    unsigned char reserved44[0x14];
    TargetState **owner;
} Target;

struct TargetState {
    unsigned char reserved00[0x30];
    Vec3 position;
    unsigned char reserved3c[0x9c];
    unsigned int input;
    unsigned char reserveddc[0x26];
    unsigned short pose;
    unsigned char reserved104[4];
    unsigned short phase;
    unsigned char reserved10a[0xf6];
    Vec3 forward;
    unsigned char reserved20c[4];
    Vec3 facing;
    unsigned char reserved21c[0x14];
    float param0, param1, param2;
    float filtered, desired, velocity, gain, damping, max_velocity;
    unsigned char reserved254[0x18];
    float blend;
    unsigned char reserved270[0xfc];
    unsigned int animation;
    unsigned char reserved370[0x1cc];
    int next_phase;
    Target *target;
    unsigned char reserved544[0x0c];
    int active;
    Vec3 start;
    unsigned char reserved560[4];
    float elapsed, progress;
    unsigned char reserved56c[0x30];
    void *animation_object;
};

typedef struct {
    float rows[4][4];
} Matrix;

extern void func_038590(TargetState *, float, float, float);
extern int func_04A2B8(TargetState *);
extern void func_044420(TargetState *);
extern int func_04AA28(TargetState *, unsigned int);
extern void func_04A7B8(TargetState *);
extern float func_06FAA8(void *, unsigned int);
extern float func_06FB28(void *);
extern int func_06FB50(void *, int);
extern void func_103578(float, float, float, float, Matrix *);
extern void func_104778(Vec3 *, const Matrix *, const Vec3 *);
extern void func_037D78(TargetState *);
extern const Target *func_000DD0(void);
extern void func_1360D8(Target *);
extern void func_125880(Target *, int);
extern float sqrtf(float);

extern const Vec3 D_1CCD48;
extern const Target D_1CCC80;
extern float D_1BD704;
extern const float D_1A22CC, D_1A22D0, D_1A22D4, D_1A22D8;

#define STEP_FILTER(state)                                                     \
    do {                                                                       \
        int steps = (int)(D_1BD704 * 59.998802f);                               \
        float desired = (state)->desired;                                      \
        float gain = (state)->gain;                                            \
        float damping = (state)->damping;                                      \
        float limit = (state)->max_velocity;                                   \
        if (steps >= 2)                                                        \
            steps = 2;                                                        \
        while (steps > 0) {                                                    \
            float velocity = (desired - (state)->filtered) * gain -            \
                             (state)->velocity * damping;                      \
            (state)->velocity = velocity;                                      \
            if (limit < velocity)                                              \
                (state)->velocity = limit;                                     \
            else if (velocity < -limit)                                        \
                (state)->velocity = -limit;                                    \
            (state)->filtered += (state)->velocity;                            \
            --steps;                                                           \
        }                                                                      \
    } while (0)

void func_04AA60(TargetState *state)
{
    func_038590(state, 0.1f, 0.2f, 10000.0f);
    if (!state->target && !func_04A2B8(state))
        return;

    switch (state->phase) {
    case 1: {
        Vec3 displacement;
        Vec3 normal;
        Vec3 position;
        float length_squared, inverse_length, offset, duration, fraction;

        displacement.x = state->target->position.x - state->position.x;
        displacement.y = state->target->position.y - state->position.y;
        displacement.z = state->target->position.z - state->position.z;
        normal.x = displacement.y * D_1CCD48.z - displacement.z * D_1CCD48.y;
        normal.y = displacement.z * D_1CCD48.x - displacement.x * D_1CCD48.z;
        normal.z = displacement.x * D_1CCD48.y - displacement.y * D_1CCD48.x;
        length_squared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (!(length_squared < 2.3841858e-7f)) {
            inverse_length = 1.0f / sqrtf(length_squared);
            state->facing.x = normal.x * inverse_length;
            state->facing.y = normal.y * inverse_length;
            state->facing.z = normal.z * inverse_length;
        }
        offset = D_1A22D0 / sqrtf(displacement.x * displacement.x +
                                 displacement.y * displacement.y +
                                 displacement.z * displacement.z);
        position.x = state->target->position.x - displacement.x * offset;
        position.y = state->target->position.y - displacement.y * offset;
        position.z = state->target->position.z - displacement.z * offset;
        duration = func_06FAA8(state->animation_object, state->animation);
        fraction = func_06FB28(state->animation_object) / duration;
        if (1.0f < fraction)
            fraction = 1.0f;
        state->param0 = 0.15f;
        state->desired = 0.050000004f;
        state->blend = 1.0f;
        state->position.y = (position.y - state->start.y) * fraction + state->start.y;
        state->position.x = (position.x - state->start.x) * fraction + state->start.x;
        state->position.z = (position.z - state->start.z) * fraction + state->start.z;
        func_044420(state);
        STEP_FILTER(state);
        if (func_06FB50(state->animation_object, 0))
            state->next_phase = 2;
        break;
    }
    case 2:
        if (!func_04AA28(state, state->input)) {
            func_04A7B8(state);
            if (state->active)
                state->next_phase = 4;
        }
        break;
    case 4: {
        Matrix rotation;
        Vec3 side;
        float length_squared, inverse_length;
        const Target *reference;

        if (func_04AA28(state, state->input))
            break;
        func_103578(D_1CCD48.x, D_1CCD48.y, D_1CCD48.z,
                    D_1A22CC * 3.1415927f / 180.0f, &rotation);
        state->elapsed += 0.033333335f;
        func_104778(&state->facing, &rotation, &state->forward);
        state->blend = 1.0f;
        state->desired = 0.050000004f;
        func_044420(state);
        STEP_FILTER(state);
        side.x = D_1CCD48.y * state->forward.z - D_1CCD48.z * state->forward.y;
        side.y = D_1CCD48.z * state->forward.x - D_1CCD48.x * state->forward.z;
        side.z = D_1CCD48.x * state->forward.y - D_1CCD48.y * state->forward.x;
        length_squared = side.x * side.x + side.y * side.y + side.z * side.z;
        if (!(length_squared < 2.3841858e-7f)) {
            inverse_length = 1.0f / sqrtf(length_squared);
            side.x *= inverse_length;
            side.z *= inverse_length;
            side.y *= inverse_length;
        }
        state->position.x = state->target->position.x - side.x * D_1A22D0;
        state->position.y = state->target->position.y - side.y * D_1A22D0;
        state->position.z = state->target->position.z - side.z * D_1A22D0;
        state->target->forward.x = state->forward.x;
        state->target->forward.y = state->forward.y;
        state->target->forward.z = state->forward.z;
        state->target->up.x = D_1CCD48.x;
        state->target->up.y = D_1CCD48.y;
        state->target->up.z = D_1CCD48.z;
        state->target->side.x = side.x;
        state->target->side.y = side.y;
        state->target->side.z = side.z;
        func_04A7B8(state);
        if (!state->active) {
            state->next_phase = 2;
        } else if (D_1A22D4 < state->elapsed) {
            state->next_phase = 5;
            state->progress = 1.0f;
            return;
        } else if (D_1A22D8 < state->elapsed) {
            func_037D78(state);
            reference = func_000DD0() ? func_000DD0() : &D_1CCC80;
            if (state->forward.x * reference->forward.x +
                state->forward.y * reference->forward.y +
                state->forward.z * reference->forward.z < 0.0f)
                state->elapsed -= 0.033333335f;
        }
        break;
    }
    case 5: {
        Target *target;
        unsigned int class_id;

        state->pose = 0;
        target = state->target;
        class_id = target->class_data->class_id;
        if (class_id == 0xf7886906U)
            func_1360D8(target);
        else if (class_id == 0x8eff9fa6U)
            func_125880(target, 0);
        state->progress = 1.0f;
        return;
    }
    case 3:
    default:
        break;
    }
    state->progress = state->elapsed / D_1A22D4;
    if (state->target && *state->target->owner && *state->target->owner != state)
        state->pose = 20;
}
