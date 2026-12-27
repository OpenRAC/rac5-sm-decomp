/* RAC5 role
 * Symbol: func_0C41D8
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0C4280 sets D_00164274 and D_00164275. Only the second option calls
 *   func_105968 before the exit.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C4FC8
 */
extern unsigned int func_0C4F98(void);
extern unsigned char D_00164274;
extern unsigned char D_00164275;
extern void func_130C48(int);
extern void func_105968(int);
extern void func_130A30(int);
extern void func_0C5270(int);
extern void func_016E40(int, int);
extern void func_0C54C8(int);

void func_0C41D8(int unused)
{
    switch (func_0C4F98()) {
    case 2:
        func_0C5270(0);
        break;
    case 1:
        if (D_00164274 != 0) {
            func_130C48(0);
        } else if (D_00164275 != 0) {
            func_105968(0);
            func_130A30(0);
        }
        func_0C5270(0);
        func_016E40(4, 0);
        break;
    case 0:
    default:
        func_0C54C8(1);
        break;
    }
}
