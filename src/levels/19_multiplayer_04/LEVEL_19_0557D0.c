/* RAC5 role
 * Symbol: func_0557D0
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_056D30 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0557D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0557D0 */
extern void func_056D30(void *player);

void func_0557D0(void *player) {
    func_056D30(player);
}
