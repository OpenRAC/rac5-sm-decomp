/* RAC5 role
 * Symbol: func_11D890
 * Name: ShowPlayerSetupNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Shows text 0x1901 without choices and requests a display level of 75 when
 *   both setup checks allow it.
 * Evidence: func_0249E0 must return zero and func_112410 must succeed.
 *   OpenPlayerSetupScreen calls this check.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x11EAD0
 */
extern int func_0249E0(int a, int b);
extern int func_112410(void);
extern int func_0A4590(int a);
extern char *func_10E8A8(int id);
extern void func_0C5B88(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5BC0(int a);
extern void func_0249B0(int a, int b, int c);

void func_11D890(void)
{
    char *s;

    if (func_0249E0(0, 0xFF) != 0) {
        return;
    }
    if (func_112410() == 0) {
        return;
    }
    func_0A4590(1);
    s = func_10E8A8(0x1901);
    func_0C5B88(0, s, 0, 0);
    func_0C5BC0(0x4B);
    func_0249B0(0, 1, 0xFF);
}
