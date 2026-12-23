/* RAC5 role
 * Symbol: func_03CEA8
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_03CEA0 adds 0x40 to a record address, and D_0024F950 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x03CEA8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x03CEA8 */
extern char D_0024F950[];
extern char *func_03CEA0(char *value);

char *func_03CEA8(void) {
    return func_03CEA0(D_0024F950);
}
