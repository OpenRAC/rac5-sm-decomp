/* RAC5 role
 * Symbol: func_018C08
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_018910 when func_0131D8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_018910 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0131D8 itself.
 *   What func_0131D8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x018C08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x018C08 */
int func_0131D8(void);
void func_018910(void);

void func_018C08(void)
{
    if (func_0131D8())
        func_018910();
}
