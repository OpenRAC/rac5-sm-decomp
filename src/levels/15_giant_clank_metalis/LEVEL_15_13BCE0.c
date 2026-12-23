/* RAC5 role
 * Symbol: func_13BCE0
 * Name: RunRecordInitializer
 * Kind: descriptive
 * Subsystem: Startup / Static initialization
 * Confidence: high
 * Behavior: Calls func_13BCA8 with 1 and 0xFFFF, which makes that function
 *   reset its global record. It takes no arguments and returns nothing.
 * Evidence: Its address is stored in a pointer list of the module, and
 *   func_13BCA8 only acts when the second argument is 0xFFFF and the first is
 *   not zero. The purpose of the record is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x13BCE0, LEVEL_21.REL + 0x13BCE0; 6613
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x13BCE0 */
/* LEVEL_07.REL:0x1B1BA8 -- startup entry that runs the initializer of one global record. */
extern void func_13BCA8(void *object, int priority);

void func_13BCE0(void)
{
    func_13BCA8((void *)1, 0xFFFF);
}
