/* RAC5 role
 * Symbol: func_0D7CF8
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0D7DA0 sets D_002191F4 and D_002191F5. Only the second option calls
 *   func_131CE0 before the exit.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0D8B58
 */
extern unsigned int func_0D8AB8(void);
extern unsigned char D_002191F4;
extern unsigned char D_002191F5;
extern void func_138F30(int);
extern void func_131CE0(int);
extern void func_138F28(int);
extern void func_0D8D90(int);
extern void func_01AEE8(int, int);
extern void func_0D8FE8(int);

void func_0D7CF8(int unused)
{
    switch (func_0D8AB8()) {
    case 2:
        func_0D8D90(0);
        break;
    case 1:
        if (D_002191F4 != 0) {
            func_138F30(0);
        } else if (D_002191F5 != 0) {
            func_131CE0(0);
            func_138F28(0);
        }
        func_0D8D90(0);
        func_01AEE8(4, 0);
        break;
    case 0:
    default:
        func_0D8FE8(1);
        break;
    }
}
