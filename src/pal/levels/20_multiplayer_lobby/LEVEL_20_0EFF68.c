/* RAC5 role
 * Symbol: func_0EFF68
 * Name: ShowPlayerSetupNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Shows text 0x1901 without choices and requests a display level of 75 when
 *   both setup checks allow it.
 * Evidence: func_021BD8 must return zero and func_0E57F0 must succeed.
 *   OpenPlayerSetupScreen calls this check.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F1148
 */
extern int func_021BD8(int a, int b);
extern int func_0E57F0(void);
extern int func_08F6B0(int a);
extern char *func_0E2118(int id);
extern void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0B0BB0(int a);
extern void func_021BA8(int a, int b, int c);

void func_0EFF68(void)
{
    char *s;

    if (func_021BD8(0, 0xFF) != 0) {
        return;
    }
    if (func_0E57F0() == 0) {
        return;
    }
    func_08F6B0(1);
    s = func_0E2118(0x1901);
    func_0B0B78(0, s, 0, 0);
    func_0B0BB0(0x4B);
    func_021BA8(0, 1, 0xFF);
}
