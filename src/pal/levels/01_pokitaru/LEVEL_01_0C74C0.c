/* RAC5 role
 * Symbol: func_0C74C0
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0C8C28 sets D_00200C24 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8248
 */
extern int func_132BF8(int a);
extern int func_132C90(void);
extern void func_132D70(void);
extern char *func_1324B0(int id);
extern void func_1356C8(void *o, int page);
extern void func_1356E0(void *o, int page);
extern void func_135710(void *o);
extern void func_0D6F50(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D6F88(int a);
extern int func_0D6A58(void);
extern int func_0D6A68(void);
extern void func_0D6D30(int a);
extern int D_00200C24;
extern int D_00200C28;

void func_0C74C0(void *o)
{
    int sel;

    if (func_132BF8(1)) {
        func_1356C8(o, 0x1C);
        return;
    }
    if (func_132C90()) {
        func_132D70();
        func_1356E0(o, 0x1D);
        return;
    }
    func_0D6F50(1, (const char *)D_00200C24, func_1324B0(0x164B), 0);
    func_0D6F88(10);
    sel = func_0D6A58();
    if (func_0D6A68() && sel == 1) {
        func_0D6D30(0);
        if (D_00200C28 != 0x1D) {
            func_1356E0(o, 0x1E);
        } else {
            func_135710(o);
        }
    }
}
