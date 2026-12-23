/* RAC5 role
 * Symbol: func_187A78
 * Name: ClaimMedicBotSlot
 * Kind: descriptive
 * Subsystem: Actors / Medic bot
 * Confidence: high
 * Behavior: Calls func_15BD78 with the target of the actor settings, the
 *   actor, the settings and the two distances 0.75 and 1.0, stores the
 *   returned slot number in the actor state, and clears the bits 0x20 and
 *   0x400 of the actor flags. Returns nothing.
 * Evidence: The activation function of the medic bot, LEVEL_06:0x1840A0,
 *   installs this function as the callback for its linked owner and makes the
 *   same func_15BD78 call directly when there is no owner. The meaning of the
 *   two flag bits is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x187A78; one complete USA placement
 */

/* LEVEL_06.REL:0x187A78 */
typedef struct {
    char pad_00[0x2C];
    int target;
} Settings;

typedef struct {
    char pad_00[0xD6];
    unsigned char slot;
} State;

typedef struct {
    char pad_00[0x54];
    Settings *settings;
    State *state;
    char pad_5C[0x08];
    int flags;
} Actor;

extern int func_15BD78(int target, Actor *actor, Settings *settings, float near, float far);

void func_187A78(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    state->slot = func_15BD78(settings->target, actor, settings, 0.75f, 1.0f);
    actor->flags &= ~0x20;
    actor->flags &= ~0x400;
}
