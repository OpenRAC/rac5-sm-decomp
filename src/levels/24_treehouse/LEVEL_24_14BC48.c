/* RAC5 role
 * Symbol: func_14BC48
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_14B170, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_14B170 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x14BC48; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x14BC48 */
extern void func_14B170(void);

void func_14BC48(void)
{
    func_14B170();
}
