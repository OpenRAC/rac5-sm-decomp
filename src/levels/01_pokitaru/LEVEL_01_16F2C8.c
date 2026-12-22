/* RAC5 role
 * Symbol: func_16F2C8
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_01A2A0 and calls func_16E110, which
 *   places the members of a group on two circles around it.
 * Evidence: func_16E110 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x16F2C8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x16F2C8 */
extern void func_01A2A0(char *);
extern void func_16E110(void *group, void *settings, char *center);

void func_16F2C8(void *group, void *settings)
{
    char scratch[16];
    func_01A2A0(scratch);
    func_16E110(group, settings, scratch);
}
