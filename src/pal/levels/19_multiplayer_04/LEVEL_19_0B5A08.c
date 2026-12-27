/* RAC5 role
 * Symbol: func_0B5A08
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0B7170 sets D_001AFE1C and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6700
 */
extern int func_110118(int a);
extern int func_1101B0(void);
extern void func_110278(void);
extern char *func_10F9D0(int id);
extern void func_112438(void *o, int page);
extern void func_112450(void *o, int page);
extern void func_112480(void *o);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern int func_0C5A28(void);
extern int func_0C5A38(void);
extern void func_0C5D00(int a);
extern int D_001AFE1C;
extern int D_001AFE20;

void func_0B5A08(void *o)
{
    int sel;

    if (func_110118(1)) {
        func_112438(o, 0x1C);
        return;
    }
    if (func_1101B0()) {
        func_110278();
        func_112450(o, 0x1D);
        return;
    }
    func_0C5F20(1, (const char *)D_001AFE1C, func_10F9D0(0x164B), 0);
    func_0C5F58(10);
    sel = func_0C5A28();
    if (func_0C5A38() && sel == 1) {
        func_0C5D00(0);
        if (D_001AFE20 != 0x1D) {
            func_112450(o, 0x1E);
        } else {
            func_112480(o);
        }
    }
}
