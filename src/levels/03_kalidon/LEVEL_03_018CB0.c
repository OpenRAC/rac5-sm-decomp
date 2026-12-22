/* RAC5 role
 * Symbol: func_018CB0
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_0189B8 when func_0133E0 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_0189B8 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0133E0 itself.
 *   What func_0133E0 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x018CB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x018CB0 */
int func_0133E0(void);
void func_0189B8(void);

void func_018CB0(void)
{
    if (func_0133E0())
        func_0189B8();
}
