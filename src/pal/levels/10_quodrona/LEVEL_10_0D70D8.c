/* RAC5 role
 * Symbol: func_0D70D8
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0D7180 sets D_0020DEF4 and D_0020DEF5. Only the second option calls
 *   func_12CB40 before the exit.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0D7F38
 */
extern unsigned int func_0D7E98(void);
extern unsigned char D_0020DEF4;
extern unsigned char D_0020DEF5;
extern void func_133D78(int);
extern void func_12CB40(int);
extern void func_133D70(int);
extern void func_0D8170(int);
extern void func_019EA8(int, int);
extern void func_0D83C8(int);

void func_0D70D8(int unused)
{
    switch (func_0D7E98()) {
    case 2:
        func_0D8170(0);
        break;
    case 1:
        if (D_0020DEF4 != 0) {
            func_133D78(0);
        } else if (D_0020DEF5 != 0) {
            func_12CB40(0);
            func_133D70(0);
        }
        func_0D8170(0);
        func_019EA8(4, 0);
        break;
    case 0:
    default:
        func_0D83C8(1);
        break;
    }
}
