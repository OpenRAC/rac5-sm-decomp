/* RAC5 role
 * Symbol: func_0C8900
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0CA068 sets D_00209C24 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9688
 */
extern int func_130A58(int a);
extern int func_130AF0(void);
extern void func_130BD0(void);
extern char *func_130310(int id);
extern void func_133548(void *o, int page);
extern void func_133560(void *o, int page);
extern void func_133590(void *o);
extern void func_0D8390(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D83C8(int a);
extern int func_0D7E98(void);
extern int func_0D7EA8(void);
extern void func_0D8170(int a);
extern int D_00209C24;
extern int D_00209C28;

void func_0C8900(void *o)
{
    int sel;

    if (func_130A58(1)) {
        func_133548(o, 0x1C);
        return;
    }
    if (func_130AF0()) {
        func_130BD0();
        func_133560(o, 0x1D);
        return;
    }
    func_0D8390(1, (const char *)D_00209C24, func_130310(0x164B), 0);
    func_0D83C8(10);
    sel = func_0D7E98();
    if (func_0D7EA8() && sel == 1) {
        func_0D8170(0);
        if (D_00209C28 != 0x1D) {
            func_133560(o, 0x1E);
        } else {
            func_133590(o);
        }
    }
}
