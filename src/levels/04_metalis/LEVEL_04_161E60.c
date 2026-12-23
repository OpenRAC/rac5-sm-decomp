/* RAC5 role
 * Symbol: func_161E60
 * Name: RunGroupResetHandler
 * Kind: descriptive
 * Subsystem: Callbacks / Reset
 * Confidence: medium
 * Behavior: Calls func_161370, which clears one global byte, and does
 *   nothing else.
 * Evidence: The accepted function that follows it in the module registers
 *   this address as a handler. func_161370 is a single store of zero; what the
 *   byte stands for is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x161E60; 31 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x161E60 */
extern void func_161370(void);

void func_161E60(void)
{
    func_161370();
}
