/* RAC5 role
 * Symbol: func_1510E8
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_150610, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_150610 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1510E8; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1510E8 */
extern void func_150610(void);

void func_1510E8(void)
{
    func_150610();
}
