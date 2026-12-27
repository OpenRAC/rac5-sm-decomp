/* RAC5 role
 * Symbol: func_0B5970
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0B70D8 sets D_0015FFA4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6688
 */
extern int func_10A0C8(int a);
extern int func_10A160(void);
extern void func_10A240(void);
extern char *func_109980(int id);
extern void func_10CB98(void *o, int page);
extern void func_10CBB0(void *o, int page);
extern void func_10CBE0(void *o);
extern void func_0C5490(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C54C8(int a);
extern int func_0C4F98(void);
extern int func_0C4FA8(void);
extern void func_0C5270(int a);
extern int D_0015FFA4;
extern int D_0015FFA8;

void func_0B5970(void *o)
{
    int sel;

    if (func_10A0C8(1)) {
        func_10CB98(o, 0x1C);
        return;
    }
    if (func_10A160()) {
        func_10A240();
        func_10CBB0(o, 0x1D);
        return;
    }
    func_0C5490(1, (const char *)D_0015FFA4, func_109980(0x164B), 0);
    func_0C54C8(10);
    sel = func_0C4F98();
    if (func_0C4FA8() && sel == 1) {
        func_0C5270(0);
        if (D_0015FFA8 != 0x1D) {
            func_10CBB0(o, 0x1E);
        } else {
            func_10CBE0(o);
        }
    }
}
