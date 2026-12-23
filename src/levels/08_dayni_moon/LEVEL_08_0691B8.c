/* RAC5 role
 * Symbol: func_0691B8
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_06A718 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0691B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0691B8 */
extern void func_06A718(void *player);

void func_0691B8(void *player) {
    func_06A718(player);
}
