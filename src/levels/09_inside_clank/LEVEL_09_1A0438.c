/* Request the probe initialization state while the actor's latch is clear. */
typedef struct {
    char pad00[0xAD];
    unsigned char probes_initialized;
} ActorState;

typedef struct {
    char pad00[0x58];
    ActorState *state;
} Actor;

enum { PROBE_INITIALIZATION = 9 };

extern void func_19FDF8(Actor *actor, unsigned char state);

void func_1A0438(Actor *actor)
{
    if (actor->state->probes_initialized == 0) {
        func_19FDF8(actor, PROBE_INITIALIZATION);
    }
}
