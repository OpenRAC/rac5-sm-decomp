/* RAC5 role
 * Symbol: func_1556F8
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_154C20, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_154C20 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1556F8; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1556F8 */
extern void func_154C20(void);

void func_1556F8(void)
{
    func_154C20();
}
