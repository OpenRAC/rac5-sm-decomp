/* RAC5 role
 * Symbol: func_03A028
 * Name: GetMachineTurnValue
 * Kind: inferred
 * Subsystem: Player / Machine control
 * Confidence: medium
 * Behavior: Returns the float that func_039FF8 reads from the player record
 *   D_0024FFC0.
 * Evidence: func_039FF8 returns the float at 0x568 of the record when its
 *   state test succeeds. The bolt cranker of the level uses it as a turn value
 *   between 0 and 1.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x03A028; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x03A028 */
extern char D_0024FFC0[];
extern float func_039FF8(void *value);

float func_03A028(void) {
    return func_039FF8(D_0024FFC0);
}
