/* RAC5 role
 * Symbol: func_159F48
 * Name: ShutDownObstruction
 * Kind: descriptive
 * Subsystem: Multiplayer / Obstruction
 * Confidence: high
 * Behavior: Shuts the object down at once with func_06F940. Returns nothing.
 * Evidence: The class table names this function LunaObstruction::update, so
 *   the object ends on its first update in this module. func_06F940 calls the
 *   release callback of the class and marks the object as ended.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x159F48; one complete USA placement
 */

/* LEVEL_16.REL:0x159F48 */
extern void func_06F940(void *, int);

void func_159F48(void *item)
{
    func_06F940(item, 1);
}
