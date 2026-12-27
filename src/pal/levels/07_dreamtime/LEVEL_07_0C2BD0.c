/* RAC5 role
 * Symbol: func_0C2BD0
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_00212DE4 selects a handler, but the corresponding USA getter func_138DF8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0C3870
 */
extern unsigned int func_0D8AB8(void);
extern int func_138DF8(void);
extern void func_138DF0(void);
extern void func_138DE8(void);
extern void func_0D8D90(int value);
extern void func_01AEE8(int a, int b);
extern void func_0D8FE8(int value);

extern unsigned char D_00212DE4;

void func_0C2BD0(void)
{
    int v;

    switch (func_0D8AB8()) {
    case 2:
        func_0D8D90(0);
        break;
    case 1:
        if (D_00212DE4 != 0) {
            v = func_138DF8();
            if (v != 0) {
                ((void (*)(int))func_138DF0)(v);
            }
        } else {
            v = func_138DF8();
            if (v != 0) {
                ((void (*)(int))func_138DE8)(v);
            }
        }
        func_0D8D90(0);
        func_01AEE8(4, 0);
        break;
    case 0:
    default:
        func_0D8FE8(1);
        break;
    }
}
