/* RAC5 role
 * Symbol: func_163C50
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_001F30F0 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_096860 inserts a node into a list and func_02D890 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x163C50; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x163C50 */
extern char D_001F30F0[];
extern void func_096860(void *, int);
extern void func_02D890(void *, void *, int);

void func_163C50(char *record, void *value)
{
    func_096860(record, (int)D_001F30F0);
    func_02D890(record + 0x1c, value, 0xffff);
}
