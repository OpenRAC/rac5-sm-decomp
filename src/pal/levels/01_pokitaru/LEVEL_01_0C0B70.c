/* RAC5 role
 * Symbol: func_0C0B70
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001FEAE4 selects a handler, but the corresponding USA getter func_135DF8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C1810
 */
extern unsigned int func_0D6A58(void);
extern int func_135DF8(void);
extern void func_135DF0(void);
extern void func_135DE8(void);
extern void func_0D6D30(int value);
extern void func_01A828(int a, int b);
extern void func_0D6F88(int value);

extern unsigned char D_001FEAE4;

void func_0C0B70(void)
{
    int v;

    switch (func_0D6A58()) {
    case 2:
        func_0D6D30(0);
        break;
    case 1:
        if (D_001FEAE4 != 0) {
            v = func_135DF8();
            if (v != 0) {
                ((void (*)(int))func_135DF0)(v);
            }
        } else {
            v = func_135DF8();
            if (v != 0) {
                ((void (*)(int))func_135DE8)(v);
            }
        }
        func_0D6D30(0);
        func_01A828(4, 0);
        break;
    case 0:
    default:
        func_0D6F88(1);
        break;
    }
}
