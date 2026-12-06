typedef struct RegistrarTarget RegistrarTarget;

typedef struct {
    char pad00[0xA8];
    RegistrarTarget *target;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Actor;

RegistrarTarget *func_179088(void *actor)
{
    return ((Actor *)actor)->state->target;
}
