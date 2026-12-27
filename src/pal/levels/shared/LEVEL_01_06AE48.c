/* RAC5 role
 * Symbol: func_06AE48
 * Name: GetAimAngleStep
 * Kind: inferred
 * Subsystem: Shared / Third person aiming
 * Confidence: medium
 * Behavior: Return a constant angular step of about 0.062832 radians, or 3.6 degrees,
 *   regardless of the object.
 * Evidence: func_1840C8 in the USA source divides a 1.5-degree angle by this value to
 *   scale a lens setting. Its exact role in aiming is uncertain.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x06AFD0
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

float func_06AE48(void *object)
{
    return (0.05235988274216652f * STEP);
}
