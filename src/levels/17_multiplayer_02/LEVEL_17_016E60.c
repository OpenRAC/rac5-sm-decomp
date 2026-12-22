/* RAC5 role
 * Symbol: func_016E60
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_016B68 when func_012DA8 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_016B68 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012DA8 itself.
 *   What func_012DA8 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x016E60; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x016E60 */
int func_012DA8(void);
void func_016B68(void);

void func_016E60(void)
{
    if (func_012DA8())
        func_016B68();
}
