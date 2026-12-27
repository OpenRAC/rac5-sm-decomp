/* RAC5 role
 * Symbol: func_0C0958
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_00217164 selects a handler, but the corresponding USA getter func_1341C8
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C15F8
 */
extern unsigned int func_0D6840(void);
extern int func_1341C8(void);
extern void func_1341C0(void);
extern void func_1341B8(void);
extern void func_0D6B18(int value);
extern void func_01A590(int a, int b);
extern void func_0D6D70(int value);

extern unsigned char D_00217164;

void func_0C0958(void)
{
    int v;

    switch (func_0D6840()) {
    case 2:
        func_0D6B18(0);
        break;
    case 1:
        if (D_00217164 != 0) {
            v = func_1341C8();
            if (v != 0) {
                ((void (*)(int))func_1341C0)(v);
            }
        } else {
            v = func_1341C8();
            if (v != 0) {
                ((void (*)(int))func_1341B8)(v);
            }
        }
        func_0D6B18(0);
        func_01A590(4, 0);
        break;
    case 0:
    default:
        func_0D6D70(1);
        break;
    }
}
