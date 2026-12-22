/* RAC5 role
 * Symbol: func_183408
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_01AC80 and calls func_182348, which
 *   places the members of a group on two circles around it.
 * Evidence: func_182348 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x183408; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x183408 */
extern void func_01AC80(char *);
extern void func_182348(void *group, void *settings, char *center);

void func_183408(void *group, void *settings)
{
    char scratch[16];
    func_01AC80(scratch);
    func_182348(group, settings, scratch);
}
