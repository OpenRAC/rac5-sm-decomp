/* RAC5 role
 * Symbol: func_176358
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_00221898 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_09FB18 inserts a node into a list and func_0340B8 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x176358; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x176358 */
extern char D_00221898[];
extern void func_09FB18(void *, int);
extern void func_0340B8(void *, void *, int);

void func_176358(char *record, void *value)
{
    func_09FB18(record, (int)D_00221898);
    func_0340B8(record + 0x1c, value, 0xffff);
}
