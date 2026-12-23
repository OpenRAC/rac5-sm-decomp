/* RAC5 role
 * Symbol: func_05D148
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_05E6A8 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x05D148; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x05D148 */
extern void func_05E6A8(void *player);

void func_05D148(void *player) {
    func_05E6A8(player);
}
