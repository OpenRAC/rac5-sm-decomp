/* RAC5 role
 * Symbol: func_054C20
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_056180 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x054C20, LEVEL_21.REL + 0x054C20; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x054C20 */
extern void func_056180(void *player);

void func_054C20(void *player) {
    func_056180(player);
}
