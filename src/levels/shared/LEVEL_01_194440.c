typedef struct {
    unsigned char pad_00[0x100];
    short kind;
} Owner;

typedef struct {
    const Owner *owner;
} ActorState;

typedef struct {
    unsigned char pad_00[0x58];
    const ActorState *state;
} Actor;

int func_194440(const Actor *actor)
{
    switch (actor->state->owner->kind) {
        case 0:
        case 1:
        case 2:
        case 31:
        case 35:
        case 52:
            return 1;
        default:
            return 0;
    }
}
