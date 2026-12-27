/* RAC5 role
 * Symbol: func_0AF900
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001ADCDC selects a handler, but the corresponding USA getter func_1261D0
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B0538
 */
extern unsigned int func_0C5A28(void);
extern int func_1261D0(void);
extern void func_1261C8(void);
extern void func_1261C0(void);
extern void func_0C5D00(int value);
extern void func_018898(int a, int b);
extern void func_0C5F58(int value);

extern unsigned char D_001ADCDC;

void func_0AF900(void)
{
    int v;

    switch (func_0C5A28()) {
    case 2:
        func_0C5D00(0);
        break;
    case 1:
        if (D_001ADCDC != 0) {
            v = func_1261D0();
            if (v != 0) {
                ((void (*)(int))func_1261C8)(v);
            }
        } else {
            v = func_1261D0();
            if (v != 0) {
                ((void (*)(int))func_1261C0)(v);
            }
        }
        func_0C5D00(0);
        func_018898(4, 0);
        break;
    case 0:
    default:
        func_0C5F58(1);
        break;
    }
}
