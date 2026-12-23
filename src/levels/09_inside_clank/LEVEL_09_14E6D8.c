/* RAC5 role
 * Symbol: func_14E6D8
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_14DC00, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_14DC00 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x14E6D8; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x14E6D8 */
extern void func_14DC00(void);

void func_14E6D8(void)
{
    func_14DC00();
}
