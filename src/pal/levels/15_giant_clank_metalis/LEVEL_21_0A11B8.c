/* RAC5 role
 * Symbol: func_0A11B8
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_00153764 selects a handler, but the corresponding USA getter func_0F4CC8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A1DA8
 */
extern unsigned int func_0B7098(void);
extern int func_0F4CC8(void);
extern void func_0F4CC0(void);
extern void func_0F4CB8(void);
extern void func_0B7370(int value);
extern void func_016A10(int a, int b);
extern void func_0B75C8(int value);

extern unsigned char D_00153764;

void func_0A11B8(void)
{
    int v;

    switch (func_0B7098()) {
    case 2:
        func_0B7370(0);
        break;
    case 1:
        if (D_00153764 != 0) {
            v = func_0F4CC8();
            if (v != 0) {
                ((void (*)(int))func_0F4CC0)(v);
            }
        } else {
            v = func_0F4CC8();
            if (v != 0) {
                ((void (*)(int))func_0F4CB8)(v);
            }
        }
        func_0B7370(0);
        func_016A10(4, 0);
        break;
    case 0:
    default:
        func_0B75C8(1);
        break;
    }
}
