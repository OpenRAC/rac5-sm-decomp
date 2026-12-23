/* RAC5 role
 * Symbol: func_055DA0
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_057300 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x055DA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x055DA0 */
extern void func_057300(void *player);

void func_055DA0(void *player) {
    func_057300(player);
}
