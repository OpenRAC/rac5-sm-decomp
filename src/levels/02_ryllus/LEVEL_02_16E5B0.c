/* RAC5 role
 * Symbol: func_16E5B0
 * Name: AssignAttackPlacesAroundPlayer
 * Kind: inferred
 * Subsystem: Enemies / Group positions
 * Confidence: medium
 * Behavior: Reads a point with func_01AC80 and assigns places around it to
 *   the group members of one owner with func_16D3F0. Returns nothing.
 * Evidence: func_16D3F0 sorts the slots of the manager that belong to the
 *   owner into an inner and an outer circle around the point. func_01AC80
 *   copies a shared four-float vector; that this is the player position is an
 *   inference.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16E5B0; one complete USA placement
 */

/* LEVEL_02.REL:0x16E5B0 */
extern void func_01AC80(char *);
extern void func_16D3F0(char *manager, int owner, char *center);

void func_16E5B0(char *manager, int owner)
{
    char scratch[16];
    func_01AC80(scratch);
    func_16D3F0(manager, owner, scratch);
}
