/* RAC5 role
 * Symbol: func_162320
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_0198C0 and calls func_161260, which
 *   places the members of a group on two circles around it.
 * Evidence: func_161260 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x162320; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x162320 */
extern void func_0198C0(char *);
extern void func_161260(void *group, void *settings, char *center);

void func_162320(void *group, void *settings)
{
    char scratch[16];
    func_0198C0(scratch);
    func_161260(group, settings, scratch);
}
