/* RAC5 role
 * Symbol: func_0CCAC8
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0CCB70 sets D_001D82F4 and D_001D82F5. Only the second option calls
 *   func_11FC10 before the exit.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0CD8B8
 */
extern unsigned int func_0CD888(void);
extern unsigned char D_001D82F4;
extern unsigned char D_001D82F5;
extern void func_17D928(int);
extern void func_11FC10(int);
extern void func_17D710(int);
extern void func_0CDB60(int);
extern void func_019338(int, int);
extern void func_0CDDB8(int);

void func_0CCAC8(int unused)
{
    switch (func_0CD888()) {
    case 2:
        func_0CDB60(0);
        break;
    case 1:
        if (D_001D82F4 != 0) {
            func_17D928(0);
        } else if (D_001D82F5 != 0) {
            func_11FC10(0);
            func_17D710(0);
        }
        func_0CDB60(0);
        func_019338(4, 0);
        break;
    case 0:
    default:
        func_0CDDB8(1);
        break;
    }
}
