/* RAC5 role
 * Symbol: func_039F88
 * Name: IsPlayerAtMachine
 * Kind: inferred
 * Subsystem: Player / Machine control
 * Confidence: medium
 * Behavior: Returns whether the player is in the state that operates a
 *   machine: the result of func_039F78 for the player record D_0024FFC0.
 * Evidence: func_039F78 returns 1 when the halfword at 0x100 of the record
 *   is 0x16. The bolt cranker of the level tests the result before it reads
 *   the id and the turn value. The name of the state is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x039F88; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x039F88 */
extern char D_0024FFC0[];
extern int func_039F78(void *value);

int func_039F88(void) {
    return func_039F78(D_0024FFC0);
}
