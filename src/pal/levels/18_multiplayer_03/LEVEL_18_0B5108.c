/* RAC5 role
 * Symbol: func_0B5108
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0B6870 sets D_001B011C and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B5E00
 */
extern int func_10E728(int a);
extern int func_10E7C0(void);
extern void func_10E888(void);
extern char *func_10DFE0(int id);
extern void func_110A48(void *o, int page);
extern void func_110A60(void *o, int page);
extern void func_110A90(void *o);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern int func_0C5128(void);
extern int func_0C5138(void);
extern void func_0C5400(int a);
extern int D_001B011C;
extern int D_001B0120;

void func_0B5108(void *o)
{
    int sel;

    if (func_10E728(1)) {
        func_110A48(o, 0x1C);
        return;
    }
    if (func_10E7C0()) {
        func_10E888();
        func_110A60(o, 0x1D);
        return;
    }
    func_0C5620(1, (const char *)D_001B011C, func_10DFE0(0x164B), 0);
    func_0C5658(10);
    sel = func_0C5128();
    if (func_0C5138() && sel == 1) {
        func_0C5400(0);
        if (D_001B0120 != 0x1D) {
            func_110A60(o, 0x1E);
        } else {
            func_110A90(o);
        }
    }
}
