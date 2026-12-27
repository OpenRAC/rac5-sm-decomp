/* RAC5 role
 * Symbol: func_0C4770
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0C5ED8 sets D_001EAA24 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C54F8
 */
extern int func_12BB90(int a);
extern int func_12BC28(void);
extern void func_12BD08(void);
extern char *func_12B448(int id);
extern void func_12E660(void *o, int page);
extern void func_12E678(void *o, int page);
extern void func_12E6A8(void *o);
extern void func_0D4200(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D4238(int a);
extern int func_0D3D08(void);
extern int func_0D3D18(void);
extern void func_0D3FE0(int a);
extern int D_001EAA24;
extern int D_001EAA28;

void func_0C4770(void *o)
{
    int sel;

    if (func_12BB90(1)) {
        func_12E660(o, 0x1C);
        return;
    }
    if (func_12BC28()) {
        func_12BD08();
        func_12E678(o, 0x1D);
        return;
    }
    func_0D4200(1, (const char *)D_001EAA24, func_12B448(0x164B), 0);
    func_0D4238(10);
    sel = func_0D3D08();
    if (func_0D3D18() && sel == 1) {
        func_0D3FE0(0);
        if (D_001EAA28 != 0x1D) {
            func_12E678(o, 0x1E);
        } else {
            func_12E6A8(o);
        }
    }
}
