/* RAC5 role
 * Symbol: func_0627C0
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_063D20 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0627C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0627C0 */
extern void func_063D20(void *player);

void func_0627C0(void *player)
{
    func_063D20(player);
}
