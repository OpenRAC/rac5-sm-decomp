/* RAC5 role
 * Symbol: func_0171B0
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_016EB8 when func_012DA8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_016EB8 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012DA8 itself.
 *   What func_012DA8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0171B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0171B0 */
int func_012DA8(void);
void func_016EB8(void);

void func_0171B0(void)
{
    if (func_012DA8())
        func_016EB8();
}
