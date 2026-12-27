/* RAC5 role
 * Symbol: func_0174C0
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_018CA0 sets D_000304A4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018638
 */
extern int func_0205B8(int a);
extern int func_020650(void);
extern void func_020730(void);
extern char *func_01F778(int id);
extern void func_022988(void *o, int page);
extern void func_0229A0(void *o, int page);
extern void func_0229D0(void *o);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);
extern int func_013BF0(void);
extern int func_013C00(void);
extern void func_013EC0(int a);
extern int D_000304A4;
extern int D_000304A8;

void func_0174C0(void *o)
{
    int sel;

    if (func_0205B8(1)) {
        func_022988(o, 0x1C);
        return;
    }
    if (func_020650()) {
        func_020730();
        func_0229A0(o, 0x1D);
        return;
    }
    func_0140E0(1, (const char *)D_000304A4, func_01F778(0x164B), 0);
    func_014118(10);
    sel = func_013BF0();
    if (func_013C00() && sel == 1) {
        func_013EC0(0);
        if (D_000304A8 != 0x1D) {
            func_0229A0(o, 0x1E);
        } else {
            func_0229D0(o);
        }
    }
}
