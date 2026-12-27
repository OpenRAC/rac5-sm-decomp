/* RAC5 role
 * Symbol: func_11E7D0
 * Name: ShowPlayerSetupNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Shows text 0x1901 without choices and requests a display level of 75 when
 *   both setup checks allow it.
 * Evidence: func_024C08 must return zero and func_113428 must succeed.
 *   OpenPlayerSetupScreen calls this check.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11FA10
 */
extern int func_024C08(int a, int b);
extern int func_113428(void);
extern int func_0A4928(int a);
extern char *func_10F9D0(int id);
extern void func_0C5F20(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5F58(int a);
extern void func_024BD8(int a, int b, int c);

void func_11E7D0(void)
{
    char *s;

    if (func_024C08(0, 0xFF) != 0) {
        return;
    }
    if (func_113428() == 0) {
        return;
    }
    func_0A4928(1);
    s = func_10F9D0(0x1901);
    func_0C5F20(0, s, 0, 0);
    func_0C5F58(0x4B);
    func_024BD8(0, 1, 0xFF);
}
