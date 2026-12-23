/* RAC5 role
 * Symbol: func_059598
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_05AAF8 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x059598; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x059598 */
extern void func_05AAF8(void *player);

void func_059598(void *player) {
    func_05AAF8(player);
}
