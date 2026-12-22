/* RAC5 role
 * Symbol: func_162BC8
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_019710 and calls func_161B08, which
 *   places the members of a group on two circles around it.
 * Evidence: func_161B08 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x162BC8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x162BC8 */
extern void func_019710(char *);
extern void func_161B08(void *group, void *settings, char *center);

void func_162BC8(void *group, void *settings)
{
    char scratch[16];
    func_019710(scratch);
    func_161B08(group, settings, scratch);
}
