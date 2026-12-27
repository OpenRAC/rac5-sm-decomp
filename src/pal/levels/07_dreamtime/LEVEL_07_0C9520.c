/* RAC5 role
 * Symbol: func_0C9520
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0CAC88 sets D_00214F24 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA2A8
 */
extern int func_135BF8(int a);
extern int func_135C90(void);
extern void func_135D70(void);
extern char *func_1354B0(int id);
extern void func_1386C8(void *o, int page);
extern void func_1386E0(void *o, int page);
extern void func_138710(void *o);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int a);
extern int func_0D8AB8(void);
extern int func_0D8AC8(void);
extern void func_0D8D90(int a);
extern int D_00214F24;
extern int D_00214F28;

void func_0C9520(void *o)
{
    int sel;

    if (func_135BF8(1)) {
        func_1386C8(o, 0x1C);
        return;
    }
    if (func_135C90()) {
        func_135D70();
        func_1386E0(o, 0x1D);
        return;
    }
    func_0D8FB0(1, (const char *)D_00214F24, func_1354B0(0x164B), 0);
    func_0D8FE8(10);
    sel = func_0D8AB8();
    if (func_0D8AC8() && sel == 1) {
        func_0D8D90(0);
        if (D_00214F28 != 0x1D) {
            func_1386E0(o, 0x1E);
        } else {
            func_138710(o);
        }
    }
}
