/* RAC5 role
 * Symbol: func_19D7D8
 * Name: ClaimTorsoArenaSlot
 * Kind: descriptive
 * Subsystem: Enemies / Heavy torso
 * Confidence: medium
 * Behavior: Claims a slot of the arena for a HeavyTorso01 actor with the
 *   limits 0.75 and 1.0 and stores the slot number in its state. It then
 *   clears the flags 0x20 and 0x400 of the actor. Returns nothing.
 * Evidence: The function at LEVEL_08:0x19B438, the activation of
 *   HeavyTorso01, hands this function to the controller as its callback and
 *   makes the same func_183368 call itself. What the two flags mean is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19D7D8; one complete USA placement
 */

/* LEVEL_08.REL:0x19D7D8 */
typedef struct Actor Actor;

typedef struct {
    char pad00[0x92];
    unsigned char slot;
} State;

typedef struct {
    char pad00[0x2C];
    Actor *arena;
} Settings;

struct Actor {
    char pad00[0x54];
    Settings *settings;
    State *state;
    char pad5C[8];
    int flags;
};

extern int func_183368(Actor *arena, Actor *actor, Settings *settings, float near, float far);

void func_19D7D8(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    state->slot = func_183368(settings->arena, actor, settings, 0.75f, 1.0f);
    actor->flags &= ~0x20;
    actor->flags &= ~0x400;
}
