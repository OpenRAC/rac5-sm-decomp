/* RAC5 role
 * Symbol: func_0C1DC0
 * Name: HandleCardNotice
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Route a busy card to state 28 and a pending status to state 29. Otherwise
 *   show the saved notice with an OK button and handle dismissal.
 * Evidence: func_0C3528 sets D_001EFB24 and the return state. Answer 1 to text 0x164B
 *   ends the step for state 29 or selects state 30.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C2B38
 */
extern int func_1292C8(int a);
extern int func_129360(void);
extern void func_129440(void);
extern char *func_128B80(int id);
extern void func_12BD98(void *o, int page);
extern void func_12BDB0(void *o, int page);
extern void func_12BDE0(void *o);
extern void func_0D1850(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D1888(int a);
extern int func_0D1358(void);
extern int func_0D1368(void);
extern void func_0D1630(int a);
extern int D_001EFB24;
extern int D_001EFB28;

void func_0C1DC0(void *o)
{
    int sel;

    if (func_1292C8(1)) {
        func_12BD98(o, 0x1C);
        return;
    }
    if (func_129360()) {
        func_129440();
        func_12BDB0(o, 0x1D);
        return;
    }
    func_0D1850(1, (const char *)D_001EFB24, func_128B80(0x164B), 0);
    func_0D1888(10);
    sel = func_0D1358();
    if (func_0D1368() && sel == 1) {
        func_0D1630(0);
        if (D_001EFB28 != 0x1D) {
            func_12BDB0(o, 0x1E);
        } else {
            func_12BDE0(o);
        }
    }
}
