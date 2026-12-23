/* RAC5 role
 * Symbol: func_15BF88
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_15B498, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_15B498 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15BF88; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x15BF88 */
extern void func_15B498(void);

void func_15BF88(void)
{
    func_15B498();
}
