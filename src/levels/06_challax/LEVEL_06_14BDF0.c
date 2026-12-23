/* RAC5 role
 * Symbol: func_14BDF0
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_14B318, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_14B318 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14BDF0; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14BDF0 */
extern void func_14B318(void);

void func_14BDF0(void)
{
    func_14B318();
}
