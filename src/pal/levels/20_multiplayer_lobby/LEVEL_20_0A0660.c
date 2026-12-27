/* RAC5 role
 * Symbol: func_0A0660
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0A1DC8 sets D_0011137C and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A12E8
 */
extern int func_0E2860(int a);
extern int func_0E28F8(void);
extern void func_0E29C0(void);
extern char *func_0E2118(int id);
extern void func_0E4B80(void *o, int page);
extern void func_0E4B98(void *o, int page);
extern void func_0E4BC8(void *o);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern int func_0B0680(void);
extern int func_0B0690(void);
extern void func_0B0958(int a);
extern int D_0011137C;
extern int D_00111380;

void func_0A0660(void *o)
{
    int sel;

    if (func_0E2860(1)) {
        func_0E4B80(o, 0x1C);
        return;
    }
    if (func_0E28F8()) {
        func_0E29C0();
        func_0E4B98(o, 0x1D);
        return;
    }
    func_0B0B78(1, (const char *)D_0011137C, func_0E2118(0x164B), 0);
    func_0B0BB0(10);
    sel = func_0B0680();
    if (func_0B0690() && sel == 1) {
        func_0B0958(0);
        if (D_00111380 != 0x1D) {
            func_0E4B98(o, 0x1E);
        } else {
            func_0E4BC8(o);
        }
    }
}
