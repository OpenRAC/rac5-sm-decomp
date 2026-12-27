/* RAC5 role
 * Symbol: func_0BF118
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001EDE64 selects a handler, but the corresponding USA getter func_131770
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0BFDA8
 */
extern unsigned int func_0D5000(void);
extern int func_131770(void);
extern void func_131768(void);
extern void func_131760(void);
extern void func_0D52D8(int value);
extern void func_019DC0(int a, int b);
extern void func_0D5530(int value);

extern unsigned char D_001EDE64;

void func_0BF118(void)
{
    int v;

    switch (func_0D5000()) {
    case 2:
        func_0D52D8(0);
        break;
    case 1:
        if (D_001EDE64 != 0) {
            v = func_131770();
            if (v != 0) {
                ((void (*)(int))func_131768)(v);
            }
        } else {
            v = func_131770();
            if (v != 0) {
                ((void (*)(int))func_131760)(v);
            }
        }
        func_0D52D8(0);
        func_019DC0(4, 0);
        break;
    case 0:
    default:
        func_0D5530(1);
        break;
    }
}
