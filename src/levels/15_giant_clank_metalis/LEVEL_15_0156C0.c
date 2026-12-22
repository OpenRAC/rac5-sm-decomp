/* RAC5 role
 * Symbol: func_0156C0
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_0153C8 when func_012A60 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_0153C8 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012A60 itself.
 *   What func_012A60 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0156C0, LEVEL_21.REL + 0x0156C0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0156C0 */
int func_012A60(void);
void func_0153C8(void);

void func_0156C0(void)
{
    if (func_012A60())
        func_0153C8();
}
