/* RAC5 role
 * Symbol: func_0D23E8
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0D3B50 sets D_00249AE4 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3170
 */
extern int func_144130(int a);
extern int func_1441C8(void);
extern void func_1442A8(void);
extern char *func_1439E8(int id);
extern void func_146C00(void *o, int page);
extern void func_146C18(void *o, int page);
extern void func_146C48(void *o);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a);
extern int func_0E1A18(void);
extern int func_0E1A28(void);
extern void func_0E1CF0(int a);
extern int D_00249AE4;
extern int D_00249AE8;

void func_0D23E8(void *o)
{
    int sel;

    if (func_144130(1)) {
        func_146C00(o, 0x1C);
        return;
    }
    if (func_1441C8()) {
        func_1442A8();
        func_146C18(o, 0x1D);
        return;
    }
    func_0E1F10(1, (const char *)D_00249AE4, func_1439E8(0x164B), 0);
    func_0E1F48(10);
    sel = func_0E1A18();
    if (func_0E1A28() && sel == 1) {
        func_0E1CF0(0);
        if (D_00249AE8 != 0x1D) {
            func_146C18(o, 0x1E);
        } else {
            func_146C48(o);
        }
    }
}
