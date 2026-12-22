/* RAC5 role
 * Symbol: func_017AB8
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_0177C0 when func_013028 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_0177C0 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_013028 itself.
 *   What func_013028 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x017AB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x017AB8 */
int func_013028(void);
void func_0177C0(void);

void func_017AB8(void)
{
    if (func_013028())
        func_0177C0();
}
