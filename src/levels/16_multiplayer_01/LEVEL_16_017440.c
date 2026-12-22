/* RAC5 role
 * Symbol: func_017440
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_017148 when func_012DA8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_017148 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012DA8 itself.
 *   What func_012DA8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x017440; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x017440 */
int func_012DA8(void);
void func_017148(void);

void func_017440(void)
{
    if (func_012DA8())
        func_017148();
}
