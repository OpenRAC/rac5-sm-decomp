/* RAC5 role
 * Symbol: func_060590
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_061AF0 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x060590; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x060590 */
extern void func_061AF0(void *player);

void func_060590(void *player) {
    func_061AF0(player);
}
