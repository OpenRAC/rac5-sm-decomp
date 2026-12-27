/* RAC5 role
 * Symbol: func_0CBA98
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001FEAE4 selects a handler, but the corresponding USA getter func_135DF8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0CC738
 */
extern unsigned int func_0E1A18(void);
extern int func_153DA0(void);
extern void func_154780(void);
extern void func_154758(void);
extern void func_0E1CF0(int value);
extern void func_01B1A0(int a, int b);
extern void func_0E1F48(int value);

extern unsigned char D_002479A4;

void func_0CBA98(void)
{
    int v;

    switch (func_0E1A18()) {
    case 2:
        func_0E1CF0(0);
        break;
    case 1:
        if (D_002479A4 != 0) {
            v = func_153DA0();
            if (v != 0) {
                ((void (*)(int))func_154780)(v);
            }
        } else {
            v = func_153DA0();
            if (v != 0) {
                ((void (*)(int))func_154758)(v);
            }
        }
        func_0E1CF0(0);
        func_01B1A0(4, 0);
        break;
    case 0:
    default:
        func_0E1F48(1);
        break;
    }
}
