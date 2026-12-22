/* RAC5 role
 * Symbol: func_177590
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_01A9F0 and calls func_1764D0, which
 *   places the members of a group on two circles around it.
 * Evidence: func_1764D0 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x177590; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x177590 */
extern void func_01A9F0(char *);
extern void func_1764D0(void *group, void *settings, char *center);

void func_177590(void *group, void *settings)
{
    char scratch[16];
    func_01A9F0(scratch);
    func_1764D0(group, settings, scratch);
}
