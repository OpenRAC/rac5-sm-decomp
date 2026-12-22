/* RAC5 role
 * Symbol: func_016B00
 * Name: RefreshStaticObjectGrid
 * Kind: descriptive
 * Subsystem: Collision / Dynamic grid
 * Confidence: high
 * Behavior: Registers the static objects of the world in the collision grids
 *   with func_016808 when func_012E18 returns a nonzero value. Returns
 *   nothing.
 * Evidence: func_016808 walks the two static object lists and inserts every
 *   object of an active group; it makes the same test of func_012E18 itself.
 *   What func_012E18 reports is not described here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x016B00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x016B00 */
int func_012E18(void);
void func_016808(void);

void func_016B00(void)
{
    if (func_012E18())
        func_016808();
}
