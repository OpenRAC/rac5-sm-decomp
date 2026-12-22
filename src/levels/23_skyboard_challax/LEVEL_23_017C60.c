/* RAC5 role
 * Symbol: func_017C60
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_017968 when func_0133B8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_017968 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0133B8 itself.
 *   What func_0133B8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x017C60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x017C60 */
int func_0133B8(void);
void func_017968(void);

void func_017C60(void)
{
    if (func_0133B8())
        func_017968();
}
