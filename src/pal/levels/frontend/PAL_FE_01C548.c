/* RAC5 role
 * Symbol: func_PAL_FE_01C548
 * Name: DispatchEmptyLanguageHook
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Calls func_PAL_FE_0158E0 without arguments.
 * Evidence: The frontend dispatcher calls this in place of the USA empty hook.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01C548
 */

extern void func_PAL_FE_0158E0(void);

void func_PAL_FE_01C548(void)
{
    func_PAL_FE_0158E0();
}
