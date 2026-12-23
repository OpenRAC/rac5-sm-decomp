/* RAC5 role
 * Symbol: func_0653F8
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_066958 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0653F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0653F8 */
extern void func_066958(void *player);

void func_0653F8(void *player)
{
    func_066958(player);
}
