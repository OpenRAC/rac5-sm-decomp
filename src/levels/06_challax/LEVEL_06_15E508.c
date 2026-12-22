/* RAC5 role
 * Symbol: func_15E508
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_018B30 and calls func_15D0A0, which
 *   places the members of a group on two circles around it.
 * Evidence: func_15D0A0 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x15E508; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x15E508 */
extern void func_018B30(char *);
extern void func_15D0A0(void *group, void *settings, char *center);

void func_15E508(void *group, void *settings)
{
    char scratch[16];
    func_018B30(scratch);
    func_15D0A0(group, settings, scratch);
}
