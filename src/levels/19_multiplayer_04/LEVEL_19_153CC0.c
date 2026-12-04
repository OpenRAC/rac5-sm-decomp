typedef struct RegistrarTarget RegistrarTarget;

typedef struct {
    unsigned char pad_00[0x40];
    RegistrarTarget *target;
} ActorState;

typedef struct {
    unsigned char pad_00[0x58];
    ActorState *state;
} Actor;

RegistrarTarget *func_153CC0(void *object)
{
    Actor *actor = object;

    return actor->state->target;
}
