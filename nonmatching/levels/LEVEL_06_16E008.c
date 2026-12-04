/* LEVEL_06:0x16E008. Update the actor's rotation towards the current target. */
typedef struct {
    char pad_00[0x38];
    float rotation[4];
} ActorState;

typedef struct Actor {
    char pad_00[0x20];
    float forward[4];
    float position[3];
    char pad_3C[9];
    unsigned char mode;
    char pad_46[0x12];
    ActorState *state;
} Actor;

extern float D_00206D18[];
extern void *memset(void *dst, int value, unsigned int size);
extern void func_018B30(float *position);
extern float func_11A070(const float *a, const float *b, unsigned char normalized);
extern int func_014338(float *a, float *b);
extern void func_1198C8(float *out, float *axis, float angle);

void func_16E008(Actor *actor)
{
    float target[4];
    float direction[4];
    ActorState *state = actor->state;

    if (actor->mode == 12) {
        float length_squared;
        float angle;
        float *forward;

        memset(target, 0, sizeof(target));
        func_018B30(target);
        memset(direction, 0, sizeof(direction));
        direction[0] = target[0] - actor->position[0];
        direction[2] = target[2] - actor->position[2];
        length_squared = direction[0] * direction[0] + direction[2] * direction[2];
        if (!(length_squared < 2.384185791015625e-7f)) {
            float inverse_length = 1.0f / __builtin_sqrtf(length_squared);
            direction[0] *= inverse_length;
            direction[2] *= inverse_length;
        }
        forward = actor->forward;
        angle = func_11A070(direction, forward, 1);
        if (func_014338(forward, direction) == 0)
            angle = -angle;
        func_1198C8(state->rotation, D_00206D18, angle);
    } else {
        state->rotation[0] = 0.0f;
        state->rotation[3] = 1.0f;
        state->rotation[1] = 0.0f;
        state->rotation[2] = 0.0f;
    }
}
