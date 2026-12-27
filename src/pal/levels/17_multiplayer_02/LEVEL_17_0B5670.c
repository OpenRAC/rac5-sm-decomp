/* RAC5 role
 * Symbol: func_0B5670
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0B6DD8 sets D_001A229C and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6368
 */
extern int func_10EFF0(int a);
extern int func_10F088(void);
extern void func_10F150(void);
extern char *func_10E8A8(int id);
extern void func_111310(void *o, int page);
extern void func_111328(void *o, int page);
extern void func_111358(void *o);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern int func_0C5690(void);
extern int func_0C56A0(void);
extern void func_0C5968(int a);
extern int D_001A229C;
extern int D_001A22A0;

void func_0B5670(void *o)
{
    int sel;

    if (func_10EFF0(1)) {
        func_111310(o, 0x1C);
        return;
    }
    if (func_10F088()) {
        func_10F150();
        func_111328(o, 0x1D);
        return;
    }
    func_0C5B88(1, (const char *)D_001A229C, func_10E8A8(0x164B), 0);
    func_0C5BC0(10);
    sel = func_0C5690();
    if (func_0C56A0() && sel == 1) {
        func_0C5968(0);
        if (D_001A22A0 != 0x1D) {
            func_111328(o, 0x1E);
        } else {
            func_111358(o);
        }
    }
}
