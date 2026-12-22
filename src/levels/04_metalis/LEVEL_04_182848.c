/* RAC5 role
 * Symbol: func_182848
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_0023B280 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_0A4D30 inserts a node into a list and func_035700 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x182848; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x182848 */
extern char D_0023B280[];
extern void func_0A4D30(void *, int);
extern void func_035700(void *, void *, int);

void func_182848(char *record, void *value)
{
    func_0A4D30(record, (int)D_0023B280);
    func_035700(record + 0x1c, value, 0xffff);
}
