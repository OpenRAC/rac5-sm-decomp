/* RAC5 role
 * Symbol: func_0E6970
 * Name: RunRecordInitializer
 * Kind: descriptive
 * Subsystem: Startup / Static initialization
 * Confidence: high
 * Behavior: Calls func_0E6938 with 1 and 0xFFFF, which makes that function
 *   reset its global record. It takes no arguments and returns nothing.
 * Evidence: Its address is stored in a pointer list of the module, and
 *   func_0E6938 only acts when the second argument is 0xFFFF and the first is
 *   not zero. The purpose of the record is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0E6970; 6613 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0E6970 */
/* LEVEL_07.REL:0x1B1BA8 -- startup entry that runs the initializer of one global record. */
extern void func_0E6938(void *object, int priority);

void func_0E6970(void)
{
    func_0E6938((void *)1, 0xFFFF);
}
