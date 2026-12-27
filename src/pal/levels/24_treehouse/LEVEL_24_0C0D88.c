/* RAC5 role
 * Symbol: func_0C0D88
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0C24F0 sets D_001D18A4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C1AB0
 */
extern int func_1286F8(int a);
extern int func_128790(void);
extern void func_128870(void);
extern char *func_127FB0(int id);
extern void func_12B1C8(void *o, int page);
extern void func_12B1E0(void *o, int page);
extern void func_12B210(void *o);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a);
extern int func_0D03B0(void);
extern int func_0D03C0(void);
extern void func_0D0688(int a);
extern int D_001D18A4;
extern int D_001D18A8;

void func_0C0D88(void *o)
{
    int sel;

    if (func_1286F8(1)) {
        func_12B1C8(o, 0x1C);
        return;
    }
    if (func_128790()) {
        func_128870();
        func_12B1E0(o, 0x1D);
        return;
    }
    func_0D08A8(1, (const char *)D_001D18A4, func_127FB0(0x164B), 0);
    func_0D08E0(10);
    sel = func_0D03B0();
    if (func_0D03C0() && sel == 1) {
        func_0D0688(0);
        if (D_001D18A8 != 0x1D) {
            func_12B1E0(o, 0x1E);
        } else {
            func_12B210(o);
        }
    }
}
