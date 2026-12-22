/* RAC5 role
 * Symbol: func_17A050
 * Name: PlaceGroupAroundPlayer
 * Kind: inferred
 * Subsystem: AI / Group positions
 * Confidence: medium
 * Behavior: Gets a position with func_019F78 and calls func_178F90, which
 *   places the members of a group on two circles around it.
 * Evidence: func_178F90 takes the group, its settings with the two radii and
 *   the center point. That the position is that of the player is an inference.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17A050; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17A050 */
extern void func_019F78(char *);
extern void func_178F90(void *group, void *settings, char *center);

void func_17A050(void *group, void *settings)
{
    char scratch[16];
    func_019F78(scratch);
    func_178F90(group, settings, scratch);
}
