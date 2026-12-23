/* RAC5 role
 * Symbol: func_031068
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_031060 adds 0x40 to a record address, and D_00186D40 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x031068; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x031068 */
extern char D_00186D40[];
extern char *func_031060(char *value);

char *func_031068(void) {
    return func_031060(D_00186D40);
}
