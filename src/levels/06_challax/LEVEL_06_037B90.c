/* RAC5 role
 * Symbol: func_037B90
 * Name: GetPlayerFrame
 * Kind: inferred
 * Subsystem: Player / Record access
 * Confidence: medium
 * Behavior: Returns the address of the block at 0x40 of the player record.
 * Evidence: func_037B88 adds 0x40 to a record address, and D_00221EC0 is the
 *   player record. LEVEL_01:0x181230, the shield of the player, copies the
 *   returned block as the frame of the shield. That the block is a transform
 *   is taken from this use.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x037B90; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x037B90 */
extern char D_00221EC0[];
extern char *func_037B88(char *value);

char *func_037B90(void) {
    return func_037B88(D_00221EC0);
}
