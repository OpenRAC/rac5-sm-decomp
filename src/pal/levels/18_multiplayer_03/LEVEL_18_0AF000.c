/* RAC5 role
 * Symbol: func_0AF000
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001ADFDC selects a handler, but the corresponding USA getter func_124920
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0AFC38
 */
extern unsigned int func_0C5128(void);
extern int func_124920(void);
extern void func_124918(void);
extern void func_124910(void);
extern void func_0C5400(int value);
extern void func_0181E0(int a, int b);
extern void func_0C5658(int value);

extern unsigned char D_001ADFDC;

void func_0AF000(void)
{
    int v;

    switch (func_0C5128()) {
    case 2:
        func_0C5400(0);
        break;
    case 1:
        if (D_001ADFDC != 0) {
            v = func_124920();
            if (v != 0) {
                ((void (*)(int))func_124918)(v);
            }
        } else {
            v = func_124920();
            if (v != 0) {
                ((void (*)(int))func_124910)(v);
            }
        }
        func_0C5400(0);
        func_0181E0(4, 0);
        break;
    case 0:
    default:
        func_0C5658(1);
        break;
    }
}
