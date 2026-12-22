/* RAC5 role
 * Symbol: func_127DC8
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_0017AAC0 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_08E1C8 inserts a node into a list and func_02A2B0 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x127DC8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x127DC8 */
extern char D_0017AAC0[];
extern void func_08E1C8(void *, int);
extern void func_02A2B0(void *, void *, int);

void func_127DC8(char *record, void *value)
{
    func_08E1C8(record, (int)D_0017AAC0);
    func_02A2B0(record + 0x1c, value, 0xffff);
}
