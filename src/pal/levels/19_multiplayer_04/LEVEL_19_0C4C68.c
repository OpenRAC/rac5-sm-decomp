/* RAC5 role
 * Symbol: func_0C4C68
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0C4D10 sets D_001B3F24 and D_001B3F25. Only the second option calls
 *   func_10C1C0 before the exit.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0C5A38
 */
extern unsigned int func_0C5A28(void);
extern unsigned char D_001B3F24;
extern unsigned char D_001B3F25;
extern void func_126348(int);
extern void func_10C1C0(int);
extern void func_126340(int);
extern void func_0C5D00(int);
extern void func_018898(int, int);
extern void func_0C5F58(int);

void func_0C4C68(int unused)
{
    switch (func_0C5A28()) {
    case 2:
        func_0C5D00(0);
        break;
    case 1:
        if (D_001B3F24 != 0) {
            func_126348(0);
        } else if (D_001B3F25 != 0) {
            func_10C1C0(0);
            func_126340(0);
        }
        func_0C5D00(0);
        func_018898(4, 0);
        break;
    case 0:
    default:
        func_0C5F58(1);
        break;
    }
}
