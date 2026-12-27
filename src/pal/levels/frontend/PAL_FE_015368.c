/* RAC5 role
 * Symbol: func_PAL_FE_015368
 * Name: ReloadMenuStrings
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Calls func_01FFC0 without arguments.
 * Evidence: The callee fills menu string tables after selection.
 * Scope: SCES_550.19, FRONTEND.REL + 0x015368
 */

extern void func_01FFC0(void);

void func_PAL_FE_015368(void)
{
    func_01FFC0();
}
