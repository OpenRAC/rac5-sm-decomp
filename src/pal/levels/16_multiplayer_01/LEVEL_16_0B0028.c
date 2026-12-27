/* RAC5 role
 * Symbol: func_0B0028
 * Name: HandleConfirmationResult
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Closes the dialog on either answer and returns to state four only on
 *   acceptance. While waiting, requests page level one.
 * Evidence: D_001ACB5C selects a handler, but the corresponding USA getter func_125868
 *   returns zero and leaves both handlers unused.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B0C60
 */
extern unsigned int func_0C6150(void);
extern int func_125868(void);
extern void func_125860(void);
extern void func_125858(void);
extern void func_0C6428(int value);
extern void func_018B98(int a, int b);
extern void func_0C6680(int value);

extern unsigned char D_001ACB5C;

void func_0B0028(void)
{
    int v;

    switch (func_0C6150()) {
    case 2:
        func_0C6428(0);
        break;
    case 1:
        if (D_001ACB5C != 0) {
            v = func_125868();
            if (v != 0) {
                ((void (*)(int))func_125860)(v);
            }
        } else {
            v = func_125868();
            if (v != 0) {
                ((void (*)(int))func_125858)(v);
            }
        }
        func_0C6428(0);
        func_018B98(4, 0);
        break;
    case 0:
    default:
        func_0C6680(1);
        break;
    }
}
