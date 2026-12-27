/* RAC5 role
 * Symbol: func_0B6E60
 * Name: PollPendingSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Return to state 29 if no save started. Show the saving warning while busy,
 *   then select state 31 on success or 17 on failure.
 * Evidence: func_0B6DF0 sets D_001AECAA. The busy path displays 0x1AA2 and func_10FB28
 *   supplies the result.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7B58
 */
extern unsigned char D_001AECAA;
extern unsigned char D_001AEC48;
extern int func_10FA78(int a);
extern int func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_10FB28(void);
extern int func_110558(void);
extern int func_10FBF8(void);
extern int func_0C7158(void);
extern void func_10FD70(void);
extern int func_10FB98(void);
extern void func_10FD98(int value);
extern void func_111DB0(int *p, int a1);

void func_0B6E60(int *o)
{
    if (D_001AECAA == 0) {
        func_111DB0(o, 0x1D);
        return;
    }
    if (func_10FA78(1) != 0) {
        func_0C6648(0, (const char *)(func_10F330(0x1AA2)), 0, 0);
        func_0C6680(4);
        return;
    }
    if (func_10FB28() == 0) {
        if (func_110558() != 0) {
            D_001AEC48 = 0;
            func_10FBF8();
            func_0C7158();
        }
        func_111DB0(o, 0x1F);
    } else {
        func_10FD70();
        func_10FB98();
        func_111DB0(o, 0x11);
        return;
    }
    func_10FD98(1);
}
