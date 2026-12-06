/* Clear the actor state's flag when the callback receives an active argument. */
typedef struct {
    unsigned char prefix[0x40];
    unsigned char flag;
} State;

typedef struct {
    unsigned char prefix[0x58];
    State *state;
} Actor;

void func_19B380(Actor *actor, int active)
{
    if (active != 0)
        actor->state->flag = 0;
}
