/* RAC5 role
 * Symbol: func_167390
 * Name: DestroyPowerCell
 * Kind: descriptive
 * Subsystem: Multiplayer / Power cell
 * Confidence: high
 * Behavior: Starts the effect D_001D66B8 at the position of the object with
 *   func_15DD20 and shuts the object down with func_06F940.
 * Evidence: func_15DD20 creates an object at a point from a descriptor. The
 *   falling step of the power cell calls this function when the cell drops out
 *   of the level.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x167390; one complete USA placement
 */

/* LEVEL_16.REL:0x167390 */
extern char D_001D66B8[];
extern void func_15DD20(void *, void *);
extern void func_06F940(void *, int);

void func_167390(char *record)
{
    func_15DD20(record + 0x30, D_001D66B8);
    func_06F940(record, 1);
}
