/* RAC5 role
 * Symbol: func_0C48D0
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0C4978 sets D_001A63A4 and D_001A63A5. Only the second option calls
 *   func_10B098 before the exit.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0C56A0
 */
extern unsigned int func_0C5690(void);
extern unsigned char D_001A63A4;
extern unsigned char D_001A63A5;
extern void func_125458(int);
extern void func_10B098(int);
extern void func_125450(int);
extern void func_0C5968(int);
extern void func_018518(int, int);
extern void func_0C5BC0(int);

void func_0C48D0(int unused)
{
    switch (func_0C5690()) {
    case 2:
        func_0C5968(0);
        break;
    case 1:
        if (D_001A63A4 != 0) {
            func_125458(0);
        } else if (D_001A63A5 != 0) {
            func_10B098(0);
            func_125450(0);
        }
        func_0C5968(0);
        func_018518(4, 0);
        break;
    case 0:
    default:
        func_0C5BC0(1);
        break;
    }
}
