/* RAC5 role
 * Symbol: func_018538
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_018240 when func_013168 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_018240 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_013168 itself.
 *   What func_013168 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x018538; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x018538 */
int func_013168(void);
void func_018240(void);

void func_018538(void)
{
    if (func_013168())
        func_018240();
}
