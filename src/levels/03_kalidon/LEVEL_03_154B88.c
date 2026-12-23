/* RAC5 role
 * Symbol: func_154B88
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_1540B0, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_1540B0 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x154B88; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x154B88 */
extern void func_1540B0(void);

void func_154B88(void)
{
    func_1540B0();
}
