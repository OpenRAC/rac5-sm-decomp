typedef struct RegistrarTarget RegistrarTarget;

typedef struct {
    unsigned char pad_00[0x5C];
    RegistrarTarget *target;
} ActorState;

typedef struct {
    unsigned char pad_00[0x58];
    ActorState *state;
} Actor;

RegistrarTarget *func_137E10(void *object)
{
    Actor *actor = object;

    return actor->state->target;
}
