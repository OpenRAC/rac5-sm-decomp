/* RAC5 role
 * Symbol: func_0AF568
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001A015C selects a handler, but the corresponding USA getter func_125290
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B01A0
 */
extern unsigned int func_0C5690(void);
extern int func_125290(void);
extern void func_125288(void);
extern void func_125280(void);
extern void func_0C5968(int value);
extern void func_018518(int a, int b);
extern void func_0C5BC0(int value);

extern unsigned char D_001A015C;

void func_0AF568(void)
{
    int v;

    switch (func_0C5690()) {
    case 2:
        func_0C5968(0);
        break;
    case 1:
        if (D_001A015C != 0) {
            v = func_125290();
            if (v != 0) {
                ((void (*)(int))func_125288)(v);
            }
        } else {
            v = func_125290();
            if (v != 0) {
                ((void (*)(int))func_125280)(v);
            }
        }
        func_0C5968(0);
        func_018518(4, 0);
        break;
    case 0:
    default:
        func_0C5BC0(1);
        break;
    }
}
