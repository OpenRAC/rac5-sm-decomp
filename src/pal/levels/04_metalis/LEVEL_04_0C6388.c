/* RAC5 role
 * Symbol: func_0C6388
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001FEAE4 selects a handler, but the corresponding USA getter func_135DF8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0C7028
 */
extern unsigned int func_0DC308(void);
extern int func_14ED08(void);
extern void func_14F6E8(void);
extern void func_14F6C0(void);
extern void func_0DC5E0(int value);
extern void func_01A4A8(int a, int b);
extern void func_0DC838(int value);

extern unsigned char D_00217FA4;

void func_0C6388(void)
{
    int v;

    switch (func_0DC308()) {
    case 2:
        func_0DC5E0(0);
        break;
    case 1:
        if (D_00217FA4 != 0) {
            v = func_14ED08();
            if (v != 0) {
                ((void (*)(int))func_14F6E8)(v);
            }
        } else {
            v = func_14ED08();
            if (v != 0) {
                ((void (*)(int))func_14F6C0)(v);
            }
        }
        func_0DC5E0(0);
        func_01A4A8(4, 0);
        break;
    case 0:
    default:
        func_0DC838(1);
        break;
    }
}
