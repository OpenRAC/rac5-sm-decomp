/* RAC5 role
 * Symbol: func_0B62D8
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0B6380 sets D_00159B74 and D_00159B75. Only the second option calls
 *   func_0F00D0 before the exit.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0B7088
 */
extern unsigned int func_0B7098(void);
extern unsigned char D_00159B74;
extern unsigned char D_00159B75;
extern void func_0F4E88(int);
extern void func_0F00D0(int);
extern void func_0F4E80(int);
extern void func_0B7370(int);
extern void func_016A10(int, int);
extern void func_0B75C8(int);

void func_0B62D8(int unused)
{
    switch (func_0B7098()) {
    case 2:
        func_0B7370(0);
        break;
    case 1:
        if (D_00159B74 != 0) {
            func_0F4E88(0);
        } else if (D_00159B75 != 0) {
            func_0F00D0(0);
            func_0F4E80(0);
        }
        func_0B7370(0);
        func_016A10(4, 0);
        break;
    case 0:
    default:
        func_0B75C8(1);
        break;
    }
}
