/* RAC5 role
 * Symbol: func_PAL_FE_015920
 * Name: RunMenuInitializer
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Calls the initializer with enable set and priority 65535.
 * Evidence: The startup table points here and the callee checks both arguments.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015920
 */

extern void func_PAL_FE_0158E8(int a0, int a1);

void func_PAL_FE_015920(void)
{
    func_PAL_FE_0158E8(1, 0xFFFF);
}
