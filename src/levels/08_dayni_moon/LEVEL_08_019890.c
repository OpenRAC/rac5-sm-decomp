/* RAC5 role
 * Symbol: func_019890
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_019598 when func_013428 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_019598 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_013428 itself.
 *   What func_013428 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x019890; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x019890 */
int func_013428(void);
void func_019598(void);

void func_019890(void)
{
    if (func_013428())
        func_019598();
}
