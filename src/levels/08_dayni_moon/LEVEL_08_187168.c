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
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x187168; one complete USA placement
 */

/* LEVEL_08.REL:0x187168 */
typedef struct {
    float level;
} ChargeState;

typedef struct {
    char pad_00[0x58];
    ChargeState *state;
} ChargeObject;

int func_187168(ChargeObject *object)
{
    return object->state->level >= 0.16666667f;
}
