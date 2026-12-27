/* RAC5 role
 * Symbol: func_0AF020
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_0015DE64 selects a handler, but the corresponding USA getter func_10D2D0
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0AFC50
 */
extern unsigned int func_0C4F98(void);
extern int func_10D2D0(void);
extern void func_10D2C8(void);
extern void func_10D2C0(void);
extern void func_0C5270(int value);
extern void func_016E40(int a, int b);
extern void func_0C54C8(int value);

extern unsigned char D_0015DE64;

void func_0AF020(void)
{
    int v;

    switch (func_0C4F98()) {
    case 2:
        func_0C5270(0);
        break;
    case 1:
        if (D_0015DE64 != 0) {
            v = func_10D2D0();
            if (v != 0) {
                ((void (*)(int))func_10D2C8)(v);
            }
        } else {
            v = func_10D2D0();
            if (v != 0) {
                ((void (*)(int))func_10D2C0)(v);
            }
        }
        func_0C5270(0);
        func_016E40(4, 0);
        break;
    case 0:
    default:
        func_0C54C8(1);
        break;
    }
}
