/* RAC5 role
 * Symbol: func_0BA438
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001FEAE4 selects a handler, but the corresponding USA getter func_135DF8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0BB078
 */
extern unsigned int func_0D03B0(void);
extern int func_1383D8(void);
extern void func_138DB8(void);
extern void func_138D90(void);
extern void func_0D0688(int value);
extern void func_018E18(int a, int b);
extern void func_0D08E0(int value);

extern unsigned char D_001CF764;

void func_0BA438(void)
{
    int v;

    switch (func_0D03B0()) {
    case 2:
        func_0D0688(0);
        break;
    case 1:
        if (D_001CF764 != 0) {
            v = func_1383D8();
            if (v != 0) {
                ((void (*)(int))func_138DB8)(v);
            }
        } else {
            v = func_1383D8();
            if (v != 0) {
                ((void (*)(int))func_138D90)(v);
            }
        }
        func_0D0688(0);
        func_018E18(4, 0);
        break;
    case 0:
    default:
        func_0D08E0(1);
        break;
    }
}
