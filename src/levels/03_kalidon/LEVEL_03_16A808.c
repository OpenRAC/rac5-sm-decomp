/* RAC5 role
 * Symbol: func_16A808
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_01A0B0 and calls func_169588, which
 *   places the members of a group on two circles around it.
 * Evidence: func_169588 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16A808; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x16A808 */
extern void func_01A0B0(char *);
extern void func_169588(void *group, void *settings, char *center);

void func_16A808(void *group, void *settings)
{
    char scratch[16];
    func_01A0B0(scratch);
    func_169588(group, settings, scratch);
}
