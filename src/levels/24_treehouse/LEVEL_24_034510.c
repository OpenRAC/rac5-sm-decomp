/* RAC5 role
 * Symbol: func_034510
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_034508 adds 0x40 to a record address, and D_00201040 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x034510; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x034510 */
extern char D_00201040[];
extern char *func_034508(char *value);

char *func_034510(void) {
    return func_034508(D_00201040);
}
