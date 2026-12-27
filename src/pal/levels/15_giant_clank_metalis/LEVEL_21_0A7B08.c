/* RAC5 role
 * Symbol: func_0A7B08
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0A9270 sets D_001558A4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A87E0
 */
extern int func_0F1AC0(int a);
extern int func_0F1B58(void);
extern void func_0F1C38(void);
extern char *func_0F1378(int id);
extern void func_0F4590(void *o, int page);
extern void func_0F45A8(void *o, int page);
extern void func_0F45D8(void *o);
extern void func_0B7590(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B75C8(int a);
extern int func_0B7098(void);
extern int func_0B70A8(void);
extern void func_0B7370(int a);
extern int D_001558A4;
extern int D_001558A8;

void func_0A7B08(void *o)
{
    int sel;

    if (func_0F1AC0(1)) {
        func_0F4590(o, 0x1C);
        return;
    }
    if (func_0F1B58()) {
        func_0F1C38();
        func_0F45A8(o, 0x1D);
        return;
    }
    func_0B7590(1, (const char *)D_001558A4, func_0F1378(0x164B), 0);
    func_0B75C8(10);
    sel = func_0B7098();
    if (func_0B70A8() && sel == 1) {
        func_0B7370(0);
        if (D_001558A8 != 0x1D) {
            func_0F45A8(o, 0x1E);
        } else {
            func_0F45D8(o);
        }
    }
}
