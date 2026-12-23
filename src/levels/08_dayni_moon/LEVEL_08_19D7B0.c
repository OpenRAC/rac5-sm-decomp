/* RAC5 role
 * Symbol: func_19D7B0
 * Name: SelectTorsoMode
 * Kind: descriptive
 * Subsystem: Enemies / Heavy torso
 * Confidence: medium
 * Behavior: Stores one of two mode numbers in the state of a heavy torso
 *   actor: 9 when an int of the actor settings at offset 0x3C is not zero,
 *   else 10. Returns nothing.
 * Evidence: LEVEL_08:0x19B438, the activation function of the HeavyTorso01
 *   actor, calls this routine with its actor. The meaning of the two modes and
 *   of the settings value is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19D7B0; one complete USA placement
 */

/* LEVEL_08.REL:0x19D7B0 */
typedef struct {
    char pad_00[0x3C];
    int alternate;
} Settings;

typedef struct {
    char pad_00[0x90];
    unsigned char mode;
} State;

typedef struct {
    char pad_00[0x54];
    Settings *settings;
    State *state;
} Actor;

void func_19D7B0(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;

    if (settings->alternate != 0) {
        state->mode = 9;
    } else {
        state->mode = 10;
    }
}
