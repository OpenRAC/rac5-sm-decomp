/* RAC5 role
 * Symbol: func_154240
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_153728, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_153728 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x154240; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x154240 */
extern void func_153728(void);

void func_154240(void)
{
    func_153728();
}
