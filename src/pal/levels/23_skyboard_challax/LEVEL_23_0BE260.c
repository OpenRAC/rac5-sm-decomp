/* RAC5 role
 * Symbol: func_0BE260
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0BF9C8 sets D_001D4024 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BEF78
 */
extern int func_124370(int a);
extern int func_124408(void);
extern void func_1244E8(void);
extern char *func_123C28(int id);
extern void func_126E40(void *o, int page);
extern void func_126E58(void *o, int page);
extern void func_126E88(void *o);
extern void func_0CDD80(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0CDDB8(int a);
extern int func_0CD888(void);
extern int func_0CD898(void);
extern void func_0CDB60(int a);
extern int D_001D4024;
extern int D_001D4028;

void func_0BE260(void *o)
{
    int sel;

    if (func_124370(1)) {
        func_126E40(o, 0x1C);
        return;
    }
    if (func_124408()) {
        func_1244E8();
        func_126E58(o, 0x1D);
        return;
    }
    func_0CDD80(1, (const char *)D_001D4024, func_123C28(0x164B), 0);
    func_0CDDB8(10);
    sel = func_0CD888();
    if (func_0CD898() && sel == 1) {
        func_0CDB60(0);
        if (D_001D4028 != 0x1D) {
            func_126E58(o, 0x1E);
        } else {
            func_126E88(o);
        }
    }
}
