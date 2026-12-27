/* RAC5 role
 * Symbol: func_09A558
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_0010F23C selects a handler, but the corresponding USA getter func_0F7938
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x09B120
 */
extern unsigned int func_0B0680(void);
extern int func_0F7938(void);
extern void func_0F7930(void);
extern void func_0F7928(void);
extern void func_0B0958(int value);
extern void func_016950(int a, int b);
extern void func_0B0BB0(int value);

extern unsigned char D_0010F23C;

void func_09A558(void)
{
    int v;

    switch (func_0B0680()) {
    case 2:
        func_0B0958(0);
        break;
    case 1:
        if (D_0010F23C != 0) {
            v = func_0F7938();
            if (v != 0) {
                ((void (*)(int))func_0F7930)(v);
            }
        } else {
            v = func_0F7938();
            if (v != 0) {
                ((void (*)(int))func_0F7928)(v);
            }
        }
        func_0B0958(0);
        func_016950(4, 0);
        break;
    case 0:
    default:
        func_0B0BB0(1);
        break;
    }
}
