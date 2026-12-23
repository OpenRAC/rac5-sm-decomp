/* RAC5 role
 * Symbol: func_03B418
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_03B410 adds 0x40 to a record address, and D_00235140 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x03B418; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x03B418 */
extern char D_00235140[];
extern char *func_03B410(char *value);

char *func_03B418(void) {
    return func_03B410(D_00235140);
}
