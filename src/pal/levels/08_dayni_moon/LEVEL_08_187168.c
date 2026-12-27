/* RAC5 role
 * Symbol: func_187168
 * Name: IsChargeReady
 * Kind: descriptive
 * Subsystem: Objects / State tests
 * Confidence: medium
 * Behavior: Reads the first float of the state record of the object and
 *   returns 1 when it is at least one sixth, otherwise 0.
 * Evidence: The state record hangs at offset 0x58 of the object, like the
 *   state of the neighbouring setup and update functions of the same module.
 *   The meaning of the value as a charge or contact level is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1884A8
 */

/* LEVEL_08.REL:0x1884A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float level;
} ChargeState;

typedef struct {
    char pad_00[0x58];
    ChargeState *state;
} ChargeObject;

int func_187168(ChargeObject *object)
{
    return object->state->level >= (0.16666667f * STEP);
}
