/* RAC5 role
 * Symbol: func_0C5390
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0C5438 sets D_001B2DA4 and D_001B2DA5. Only the second option calls
 *   func_10BB20 before the exit.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C6160
 */
extern unsigned int func_0C6150(void);
extern unsigned char D_001B2DA4;
extern unsigned char D_001B2DA5;
extern void func_125A10(int);
extern void func_10BB20(int);
extern void func_125A08(int);
extern void func_0C6428(int);
extern void func_018B98(int, int);
extern void func_0C6680(int);

void func_0C5390(int unused)
{
    switch (func_0C6150()) {
    case 2:
        func_0C6428(0);
        break;
    case 1:
        if (D_001B2DA4 != 0) {
            func_125A10(0);
        } else if (D_001B2DA5 != 0) {
            func_10BB20(0);
            func_125A08(0);
        }
        func_0C6428(0);
        func_018B98(4, 0);
        break;
    case 0:
    default:
        func_0C6680(1);
        break;
    }
}
