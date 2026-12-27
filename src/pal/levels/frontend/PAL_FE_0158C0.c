/* RAC5 role
 * Symbol: func_PAL_FE_0158C0
 * Name: DrawLanguageScreen
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Calls func_PAL_FE_015608 without arguments.
 * Evidence: The callee draws the icon grid and labels.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0158C0
 */

extern void func_PAL_FE_015608(void);

void func_PAL_FE_0158C0(void)
{
    func_PAL_FE_015608();
}
