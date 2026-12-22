/* RAC5 role
 * Symbol: func_039FD8
 * Name: GetOperatedMachineId
 * Kind: inferred
 * Subsystem: Player / Machine control
 * Confidence: medium
 * Behavior: Returns the word that func_039FA8 reads from the player record
 *   D_0024FFC0, which is 0 when the player is not operating a machine.
 * Evidence: func_039FA8 returns the word at 0x540 of the record when the
 *   state test succeeds. The bolt cranker of the level compares the result
 *   with its own id.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x039FD8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x039FD8 */
extern char D_0024FFC0[];
extern int func_039FA8(void *value);

int func_039FD8(void) {
    return func_039FA8(D_0024FFC0);
}
