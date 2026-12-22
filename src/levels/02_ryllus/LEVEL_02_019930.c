/* RAC5 role
 * Symbol: func_019930
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_019638 when func_0133A8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_019638 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0133A8 itself.
 *   What func_0133A8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x019930; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x019930 */
int func_0133A8(void);
void func_019638(void);

void func_019930(void)
{
    if (func_0133A8())
        func_019638();
}
