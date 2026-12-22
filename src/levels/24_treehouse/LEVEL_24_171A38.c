/* RAC5 role
 * Symbol: func_171A38
 * Name: CanSeeTurretTarget
 * Kind: descriptive
 * Subsystem: Moby classes / Mini turret
 * Confidence: medium
 * Behavior: Tests whether a turret can still hit its current target. Passes
 *   the target of the turret with a range of 10 and a limit of 0.9 to
 *   func_172EF8 and returns its result.
 * Evidence: func_172EF8 checks the distance to a target and traces a ray to
 *   it. The update function of the turret looks for a new target when the
 *   result is 0. The meaning of the value 0.9 is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x171A38; one complete USA placement
 */

/* LEVEL_24.REL:0x171A38 */
extern int func_172EF8(float *out, void *a, void *b, float r1, float r2);

int func_171A38(char *record)
{
    float scratch[4];
    char *nested = *(char **)(record + 0x58);
    return func_172EF8(scratch, record, *(void **)(nested + 4), 10.0f, 0.9f);
}
