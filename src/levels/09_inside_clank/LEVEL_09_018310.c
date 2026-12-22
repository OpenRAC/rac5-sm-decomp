/* RAC5 role
 * Symbol: func_018310
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_018018 when func_0133C0 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_018018 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0133C0 itself.
 *   What func_0133C0 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x018310; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x018310 */
int func_0133C0(void);
void func_018018(void);

void func_018310(void)
{
    if (func_0133C0())
        func_018018();
}
