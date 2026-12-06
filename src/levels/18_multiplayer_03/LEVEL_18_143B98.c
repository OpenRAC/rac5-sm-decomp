typedef struct RegistrarTarget RegistrarTarget;

typedef struct {
    char pad00[0x30];
    RegistrarTarget *target;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Actor;

RegistrarTarget *func_143B98(void *actor)
{
    return ((Actor *)actor)->state->target;
}
