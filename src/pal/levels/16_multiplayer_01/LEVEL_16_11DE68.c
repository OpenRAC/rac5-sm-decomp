/* RAC5 role
 * Symbol: func_11DE68
 * Name: ShowPlayerSetupNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Shows text 0x1901 without choices and requests a display level of 75 when
 *   both setup checks allow it.
 * Evidence: func_025060 must return zero and func_112C80 must succeed.
 *   OpenPlayerSetupScreen calls this check.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x11F0A8
 */
extern int func_025060(int a, int b);
extern int func_112C80(void);
extern int func_0A50B0(int index);
extern char *func_10F330(int id);
extern void func_0C6648(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C6680(int a);
extern void func_025030(int a, int b, int c);

void func_11DE68(void)
{
    char *s;

    if (func_025060(0, 0xFF) != 0) {
        return;
    }
    if (func_112C80() == 0) {
        return;
    }
    func_0A50B0(1);
    s = func_10F330(0x1901);
    func_0C6648(0, s, 0, 0);
    func_0C6680(0x4B);
    func_025030(0, 1, 0xFF);
}
