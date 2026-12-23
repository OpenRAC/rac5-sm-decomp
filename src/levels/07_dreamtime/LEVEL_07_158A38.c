/* RAC5 role
 * Symbol: func_158A38
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_157F48, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_157F48 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x158A38; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x158A38 */
extern void func_157F48(void);

void func_158A38(void)
{
    func_157F48();
}
