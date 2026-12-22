/* RAC5 role
 * Symbol: func_171950
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_0023A6C8 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_09F8A0 inserts a node into a list and func_0322F8 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x171950; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x171950 */
extern char D_0023A6C8[];
extern void func_09F8A0(void *, int);
extern void func_0322F8(void *, void *, int);

void func_171950(char *record, void *value)
{
    func_09F8A0(record, (int)D_0023A6C8);
    func_0322F8(record + 0x1c, value, 0xffff);
}
