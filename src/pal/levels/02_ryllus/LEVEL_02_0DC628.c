/* RAC5 role
 * Symbol: func_0DC628
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0DC6D0 sets D_00219EB4 and D_00219EB5. Only the second option calls
 *   func_135090 before the exit.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0DD488
 */
extern unsigned int func_0DD3E8(void);
extern unsigned char D_00219EB4;
extern unsigned char D_00219EB5;
extern void func_13C338(int);
extern void func_135090(int);
extern void func_13C330(int);
extern void func_0DD6C0(int);
extern void func_01B188(int, int);
extern void func_0DD918(int);

void func_0DC628(int unused)
{
    switch (func_0DD3E8()) {
    case 2:
        func_0DD6C0(0);
        break;
    case 1:
        if (D_00219EB4 != 0) {
            func_13C338(0);
        } else if (D_00219EB5 != 0) {
            func_135090(0);
            func_13C330(0);
        }
        func_0DD6C0(0);
        func_01B188(4, 0);
        break;
    case 0:
    default:
        func_0DD918(1);
        break;
    }
}
