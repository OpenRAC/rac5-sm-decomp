/* RAC5 role
 * Symbol: func_0CCCD8
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0CE440 sets D_0021A0E4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CDA60
 */
extern int func_13F078(int a);
extern int func_13F110(void);
extern void func_13F1F0(void);
extern char *func_13E930(int id);
extern void func_141B48(void *o, int page);
extern void func_141B60(void *o, int page);
extern void func_141B90(void *o);
extern void func_0DC800(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0DC838(int a);
extern int func_0DC308(void);
extern int func_0DC318(void);
extern void func_0DC5E0(int a);
extern int D_0021A0E4;
extern int D_0021A0E8;

void func_0CCCD8(void *o)
{
    int sel;

    if (func_13F078(1)) {
        func_141B48(o, 0x1C);
        return;
    }
    if (func_13F110()) {
        func_13F1F0();
        func_141B60(o, 0x1D);
        return;
    }
    func_0DC800(1, (const char *)D_0021A0E4, func_13E930(0x164B), 0);
    func_0DC838(10);
    sel = func_0DC308();
    if (func_0DC318() && sel == 1) {
        func_0DC5E0(0);
        if (D_0021A0E8 != 0x1D) {
            func_141B60(o, 0x1E);
        } else {
            func_141B90(o);
        }
    }
}
