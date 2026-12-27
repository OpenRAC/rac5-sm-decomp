/* RAC5 role
 * Symbol: func_0B7910
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001D1EE4 selects a handler, but the corresponding USA getter func_127570
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0B8540
 */
extern unsigned int func_0CD888(void);
extern int func_127570(void);
extern void func_127568(void);
extern void func_127560(void);
extern void func_0CDB60(int value);
extern void func_019338(int a, int b);
extern void func_0CDDB8(int value);

extern unsigned char D_001D1EE4;

void func_0B7910(void)
{
    int v;

    switch (func_0CD888()) {
    case 2:
        func_0CDB60(0);
        break;
    case 1:
        if (D_001D1EE4 != 0) {
            v = func_127570();
            if (v != 0) {
                ((void (*)(int))func_127568)(v);
            }
        } else {
            v = func_127570();
            if (v != 0) {
                ((void (*)(int))func_127560)(v);
            }
        }
        func_0CDB60(0);
        func_019338(4, 0);
        break;
    case 0:
    default:
        func_0CDDB8(1);
        break;
    }
}
