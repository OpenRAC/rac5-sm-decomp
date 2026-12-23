/* RAC5 role
 * Symbol: func_064698
 * Name: LeaveMovementMode
 * Kind: descriptive
 * Subsystem: Player / Movement mode
 * Confidence: medium
 * Behavior: Leaves one movement mode of the player: it only stops the
 *   looping sound of that mode.
 * Evidence: func_065BF8 stops the sound whose handle is in the request
 *   record of the mode. LEVEL_01:0x03BE58 calls the function with the player
 *   when state 0x21 is switched off.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x064698; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x064698 */
extern void func_065BF8(void *player);

void func_064698(void *player)
{
    func_065BF8(player);
}
