/* RAC5 role
 * Symbol: func_0D5C98
 * Name: ResolveOptionPrompt
 * Kind: descriptive
 * Subsystem: Menu
 * Confidence: high
 * Behavior: Dismisses the prompt on either answer. Acceptance checks the pending option
 *   flags and returns to state four, while an unanswered prompt requests page level
 *   one.
 * Evidence: func_0D5D40 sets D_00204EF4 and D_00204EF5. Only the second option calls
 *   func_12ECE0 before the exit.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D6AF8
 */
extern unsigned int func_0D6A58(void);
extern unsigned char D_00204EF4;
extern unsigned char D_00204EF5;
extern void func_135FA0(int);
extern void func_12ECE0(int);
extern void func_135F98(int);
extern void func_0D6D30(int);
extern void func_01A828(int, int);
extern void func_0D6F88(int);

void func_0D5C98(int unused)
{
    switch (func_0D6A58()) {
    case 2:
        func_0D6D30(0);
        break;
    case 1:
        if (D_00204EF4 != 0) {
            func_135FA0(0);
        } else if (D_00204EF5 != 0) {
            func_12ECE0(0);
            func_135F98(0);
        }
        func_0D6D30(0);
        func_01A828(4, 0);
        break;
    case 0:
    default:
        func_0D6F88(1);
        break;
    }
}
