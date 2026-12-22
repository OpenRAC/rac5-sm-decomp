/* RAC5 role
 * Symbol: func_163F80
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_0020F0B8 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_09A2F0 inserts a node into a list and func_030B08 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x163F80; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x163F80 */
extern char D_0020F0B8[];
extern void func_09A2F0(void *, int);
extern void func_030B08(void *, void *, int);

void func_163F80(char *record, void *value)
{
    func_09A2F0(record, (int)D_0020F0B8);
    func_030B08(record + 0x1c, value, 0xffff);
}
