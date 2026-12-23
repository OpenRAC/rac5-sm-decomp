/* RAC5 role
 * Symbol: func_0689E0
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_069F68 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0689E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0689E0 */
extern void func_069F68(void *player);

void func_0689E0(void *player)
{
    func_069F68(player);
}
