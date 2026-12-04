/* USA LEVEL_01.REL:0x030518, 660-byte body.
 * gnu-ee-trial-divpad / gnu-ee-trial links 664 bytes.
 * 139 differing words, first at +0x4.
 * Reopen with a four-argument trace-wrapper contract and a form that keeps
 * the original vector lifetimes and mixed sqrt/division spacing.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x20];
    Vec3 heading;
} Heading;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Actor;

typedef struct {
    float x, z;
    float spring_x, spring_z;
    void *volume;
    void *wall;
    void *trace;
    char pad1c[8];
    float vertical_step;
    char pad28;
    unsigned char mode;
} MoveState;

extern float sqrtf(float);
extern float fabsf(float);
extern int func_02F968(MoveState *state, float *end, Vec3 *position);
extern int func_084890(void *volume, float *position);
/* The callers prepare all four arguments. The current callee body only reads
 * the first argument and forwards the trace member to its helper. */
extern void func_031740(MoveState *state, float *delta, Vec3 *position, float *end);
extern void func_013878(Heading *heading, float *vx, float *vz, float *target, float *coefficients);
extern int func_111600(Vec3 *position, float *out);

int func_030518(MoveState *state, Actor *actor, Vec3 *offset, float *other,
                 unsigned long flags, float amount)
{
    float end[2] __attribute__((aligned(16)));
    float delta[3] __attribute__((aligned(16)));
    float query;
    Vec3 *position = &actor->pos;
    float distance;
    float limit;
    float height;
    int free_move;

    free_move = func_02F968(state, end, position);
    delta[0] = end[0] - position->x;
    delta[1] = 0.0f;
    delta[2] = end[1] - position->z;
    distance = sqrtf(delta[0] * delta[0] + delta[2] * delta[2]);
    limit = sqrtf(offset->x * offset->x + offset->z * offset->z);
    if (free_move && distance <= limit) {
        position->x = state->x;
        position->z = state->z;
    } else {
        unsigned char settled;

        position->x += offset->x;
        position->y += offset->y;
        position->z += offset->z;
        if (state->volume != 0 && ((flags ^ 1) & 1) != 0)
            func_084890(state->volume, &position->x);
        if (state->trace != 0 && (flags & 2) == 0)
            func_031740(state, delta, position, end);
        settled = fabsf(distance) <= 1.0e-5f;
        if (settled)
            return 1;
        {
            float inv = 1.0f / distance;

            delta[0] *= inv;
            delta[1] *= inv;
            delta[2] *= inv;
        }
        func_013878((Heading *)actor, &state->spring_x, &state->spring_z, delta, other + 3);
    }
    if (func_111600(position, &query) != -1 && query <= -state->vertical_step) {
        position->y -= query;
        state->mode = 0;
        return 5;
    }
    height = state->vertical_step;
    position->y += height;
    state->vertical_step = height - other[7];
    return 4;
}
