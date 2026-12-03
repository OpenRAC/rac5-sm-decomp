typedef struct RegistrarTarget RegistrarTarget;

typedef struct {
    unsigned char pad_00[0x50];
    RegistrarTarget *target;
} ActorState;

typedef struct {
    unsigned char pad_00[0x58];
    ActorState *state;
} Actor;

RegistrarTarget *func_154A50(void *object)
{
    Actor *actor = object;

    return actor->state->target;
}
