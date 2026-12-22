/* RAC5 role
 * Symbol: func_162C48
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_001F2E38 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_096860 inserts a node into a list and func_02D890 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x162C48; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x162C48 */
extern char D_001F2E38[];
extern void func_096860(void *, int);
extern void func_02D890(void *, void *, int);

void func_162C48(char *record, void *value)
{
    func_096860(record, (int)D_001F2E38);
    func_02D890(record + 0x1c, value, 0xffff);
}
