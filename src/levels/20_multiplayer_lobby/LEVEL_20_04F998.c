/* RAC5 role
 * Symbol: func_04F998
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_050EF8 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x04F998; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x04F998 */
extern void func_050EF8(void *player);

void func_04F998(void *player) {
    func_050EF8(player);
}
