/* RAC5 role
 * Symbol: func_039658
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_039650 adds 0x40 to a record address, and D_0024FFC0 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x039658; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x039658 */
extern char D_0024FFC0[];
extern char *func_039650(char *value);

char *func_039658(void) {
    return func_039650(D_0024FFC0);
}
