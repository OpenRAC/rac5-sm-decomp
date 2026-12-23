/* RAC5 role
 * Symbol: func_167BA0
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_1670A0, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_1670A0 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x167BA0; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x167BA0 */
extern void func_1670A0(void);

void func_167BA0(void)
{
    func_1670A0();
}
