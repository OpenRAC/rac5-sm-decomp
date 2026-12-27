/* RAC5 role
 * Symbol: func_0BDE20
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001E88E4 selects a handler, but the corresponding USA getter func_12ED90
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0BEAC0
 */
extern unsigned int func_0D3D08(void);
extern int func_12ED90(void);
extern void func_12ED88(void);
extern void func_12ED80(void);
extern void func_0D3FE0(int value);
extern void func_019C18(int a, int b);
extern void func_0D4238(int value);

extern unsigned char D_001E88E4;

void func_0BDE20(void)
{
    int v;

    switch (func_0D3D08()) {
    case 2:
        func_0D3FE0(0);
        break;
    case 1:
        if (D_001E88E4 != 0) {
            v = func_12ED90();
            if (v != 0) {
                ((void (*)(int))func_12ED88)(v);
            }
        } else {
            v = func_12ED90();
            if (v != 0) {
                ((void (*)(int))func_12ED80)(v);
            }
        }
        func_0D3FE0(0);
        func_019C18(4, 0);
        break;
    case 0:
    default:
        func_0D4238(1);
        break;
    }
}
