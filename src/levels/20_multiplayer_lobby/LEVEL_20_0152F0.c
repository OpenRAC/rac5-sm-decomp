/* RAC5 role
 * Symbol: func_0152F0
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_014FF8 when func_0127E0 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_014FF8 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_0127E0 itself.
 *   What func_0127E0 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0152F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0152F0 */
int func_0127E0(void);
void func_014FF8(void);

void func_0152F0(void)
{
    if (func_0127E0())
        func_014FF8();
}
