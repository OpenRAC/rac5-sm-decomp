/* RAC5 role
 * Symbol: func_0BB470
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001ED9E4 selects a handler, but the corresponding USA getter func_12C4C8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0BC100
 */
extern unsigned int func_0D1358(void);
extern int func_12C4C8(void);
extern void func_12C4C0(void);
extern void func_12C4B8(void);
extern void func_0D1630(int value);
extern void func_019028(int a, int b);
extern void func_0D1888(int value);

extern unsigned char D_001ED9E4;

void func_0BB470(void)
{
    int v;

    switch (func_0D1358()) {
    case 2:
        func_0D1630(0);
        break;
    case 1:
        if (D_001ED9E4 != 0) {
            v = func_12C4C8();
            if (v != 0) {
                ((void (*)(int))func_12C4C0)(v);
            }
        } else {
            v = func_12C4C8();
            if (v != 0) {
                ((void (*)(int))func_12C4B8)(v);
            }
        }
        func_0D1630(0);
        func_019028(4, 0);
        break;
    case 0:
    default:
        func_0D1888(1);
        break;
    }
}
