/* RAC5 role
 * Symbol: func_18CBE8
 * Name: InitFlyingCarSlot
 * Kind: descriptive
 * Subsystem: Lightweight models / Flying cars
 * Confidence: medium
 * Behavior: Prepares one slot of a table of flying cars. Links the slot into
 *   the list D_00238D10 and sets up its lightweight model from the given
 *   resource with all parts enabled.
 * Evidence: func_0A6408 inserts a node into a list and func_038B00 fills a
 *   model instance from a resource; 0xFFFF is the mask of its parts. The
 *   source folder names of the callers are FlyingCarLightweight classes.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18CBE8; 18 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x18CBE8 */
extern char D_00238D10[];
extern void func_0A6408(void *, int);
extern void func_038B00(void *, void *, int);

void func_18CBE8(char *record, void *value)
{
    func_0A6408(record, (int)D_00238D10);
    func_038B00(record + 0x1c, value, 0xffff);
}
