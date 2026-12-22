/* RAC5 role
 * Symbol: func_16C9F8
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_019938 and calls func_16B778, which
 *   places the members of a group on two circles around it.
 * Evidence: func_16B778 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x16C9F8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x16C9F8 */
extern void func_019938(char *);
extern void func_16B778(void *group, void *settings, char *center);

void func_16C9F8(void *group, void *settings)
{
    char scratch[16];
    func_019938(scratch);
    func_16B778(group, settings, scratch);
}
