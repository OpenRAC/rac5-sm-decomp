/* RAC5 role
 * Symbol: func_037948
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_037940 adds 0x40 to a record address, and D_0021C8C0 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x037948; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x037948 */
extern char D_0021C8C0[];
extern char *func_037940(char *value);

char *func_037948(void) {
    return func_037940(D_0021C8C0);
}
