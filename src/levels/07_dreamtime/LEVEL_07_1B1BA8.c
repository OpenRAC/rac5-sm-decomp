/* RAC5 role
 * Symbol: func_1B1BA8
 * Name: RunRecordInitializer
 * Kind: descriptive
 * Subsystem: Startup / Static initialization
 * Confidence: high
 * Behavior: Calls func_1B1B70 with 1 and 0xFFFF, which makes that function
 *   reset its global record. It takes no arguments and returns nothing.
 * Evidence: Its address is stored in a pointer list of the module, and
 *   func_1B1B70 only acts when the second argument is 0xFFFF and the first is
 *   not zero. The purpose of the record is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1B1BA8; 6613 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1B1BA8 */
extern void func_1B1B70(void *object, int priority);

void func_1B1BA8(void)
{
    func_1B1B70((void *)1, 0xFFFF);
}
