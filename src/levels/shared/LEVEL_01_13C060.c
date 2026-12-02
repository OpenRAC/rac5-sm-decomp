/* Mark the actor state expired and update its flags. */
typedef struct {
    char reserved[0xF6];
    unsigned char expired;
} ActorState;

typedef struct {
    char reserved[0x58];
    ActorState *state;
    char reserved_5C[8];
    unsigned int flags;
} Actor;

void func_13C060(char *object)
{
    Actor *actor = (Actor *)object;
    unsigned int flags = actor->flags;
    ActorState *state = actor->state;

    actor->flags = flags | 0x40008u;
    state->expired = 1;
}
