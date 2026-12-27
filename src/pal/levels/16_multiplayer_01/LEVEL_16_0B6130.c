/* RAC5 role
 * Symbol: func_0B6130
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0B7898 sets D_001AEC9C and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B6E28
 */
extern int func_10FA78(int a);
extern int func_10FB10(void);
extern void func_10FBD8(void);
extern char *func_10F330(int id);
extern void func_111D98(void *o, int page);
extern void func_111DB0(void *o, int page);
extern void func_111DE0(void *o);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern int func_0C6150(void);
extern int func_0C6160(void);
extern void func_0C6428(int a);
extern int D_001AEC9C;
extern int D_001AECA0;

void func_0B6130(void *o)
{
    int sel;

    if (func_10FA78(1)) {
        func_111D98(o, 0x1C);
        return;
    }
    if (func_10FB10()) {
        func_10FBD8();
        func_111DB0(o, 0x1D);
        return;
    }
    func_0C6648(1, (const char *)D_001AEC9C, func_10F330(0x164B), 0);
    func_0C6680(10);
    sel = func_0C6150();
    if (func_0C6160() && sel == 1) {
        func_0C6428(0);
        if (D_001AECA0 != 0x1D) {
            func_111DB0(o, 0x1E);
        } else {
            func_111DE0(o);
        }
    }
}
