/* RAC5 role
 * Symbol: func_034948
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_034940 adds 0x40 to a record address, and D_002025C0 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x034948; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x034948 */
extern char D_002025C0[];
extern char *func_034940(char *value);

char *func_034948(void) {
    return func_034940(D_002025C0);
}
