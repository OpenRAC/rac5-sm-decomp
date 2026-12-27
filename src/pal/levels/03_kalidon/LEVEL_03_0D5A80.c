/* RAC5 role
 * Symbol: func_0D5A80
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0D5B28 sets D_0021D574 and D_0021D575. Only the second option calls
 *   func_12CFE0 before the exit.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0D68E0
 */
extern unsigned int func_0D6840(void);
extern unsigned char D_0021D574;
extern unsigned char D_0021D575;
extern void func_134300(int);
extern void func_12CFE0(int);
extern void func_1342F8(int);
extern void func_0D6B18(int);
extern void func_01A590(int, int);
extern void func_0D6D70(int);

void func_0D5A80(int unused)
{
    switch (func_0D6840()) {
    case 2:
        func_0D6B18(0);
        break;
    case 1:
        if (D_0021D574 != 0) {
            func_134300(0);
        } else if (D_0021D575 != 0) {
            func_12CFE0(0);
            func_1342F8(0);
        }
        func_0D6B18(0);
        func_01A590(4, 0);
        break;
    case 0:
    default:
        func_0D6D70(1);
        break;
    }
}
