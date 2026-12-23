/* RAC5 role
 * Symbol: func_063990
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_064EF0 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x063990; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x063990 */
extern void func_064EF0(void *player);

void func_063990(void *player) {
    func_064EF0(player);
}
