/* RAC5 role
 * Symbol: func_015AE8
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_0157F0 when func_012C78 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_0157F0 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012C78 itself.
 *   What func_012C78 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x015AE8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x015AE8 */
int func_012C78(void);
void func_0157F0(void);

void func_015AE8(void)
{
    if (func_012C78())
        func_0157F0();
}
