/* RAC5 role
 * Symbol: func_0E7AF0
 * Name: RunRecordInitializer
 * Kind: descriptive
 * Subsystem: Startup / Static initialization
 * Confidence: high
 * Behavior: Calls func_0E7AB8 with 1 and 0xFFFF, which makes that function
 *   reset its global record. It takes no arguments and returns nothing.
 * Evidence: Its address is stored in a pointer list of the module, and
 *   func_0E7AB8 only acts when the second argument is 0xFFFF and the first is
 *   not zero. The purpose of the record is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0E7AF0; 6613 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0E7AF0 */
/* LEVEL_07.REL:0x1B1BA8 -- startup entry that runs the initializer of one global record. */
extern void func_0E7AB8(void *object, int priority);

void func_0E7AF0(void)
{
    func_0E7AB8((void *)1, 0xFFFF);
}
