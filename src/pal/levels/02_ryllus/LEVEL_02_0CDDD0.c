/* RAC5 role
 * Symbol: func_0CDDD0
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0CF538 sets D_00215BE4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CEB58
 */
extern int func_138FA8(int a);
extern int func_139040(void);
extern void func_139120(void);
extern char *func_138860(int id);
extern void func_13BA78(void *o, int page);
extern void func_13BA90(void *o, int page);
extern void func_13BAC0(void *o);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DD918(int a);
extern int func_0DD3E8(void);
extern int func_0DD3F8(void);
extern void func_0DD6C0(int a);
extern int D_00215BE4;
extern int D_00215BE8;

void func_0CDDD0(void *o)
{
    int sel;

    if (func_138FA8(1)) {
        func_13BA78(o, 0x1C);
        return;
    }
    if (func_139040()) {
        func_139120();
        func_13BA90(o, 0x1D);
        return;
    }
    func_0DD8E0(1, (const char *)D_00215BE4, func_138860(0x164B), 0);
    func_0DD918(10);
    sel = func_0DD3E8();
    if (func_0DD3F8() && sel == 1) {
        func_0DD6C0(0);
        if (D_00215BE8 != 0x1D) {
            func_13BA90(o, 0x1E);
        } else {
            func_13BAC0(o);
        }
    }
}
