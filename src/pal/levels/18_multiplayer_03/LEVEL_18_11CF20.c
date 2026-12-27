/* RAC5 role
 * Symbol: func_11CF20
 * Name: ShowPlayerSetupNotice
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Shows text 0x1901 without choices and requests a display level of 75 when
 *   both setup checks allow it.
 * Evidence: func_024610 must return zero and func_111A38 must succeed.
 *   OpenPlayerSetupScreen calls this check.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11E160
 */
extern int func_024610(int a, int b);
extern int func_111A38(void);
extern int func_0A40A8(int a);
extern char *func_10DFE0(int id);
extern void func_0C5620(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0C5658(int a);
extern void func_0245E0(int a, int b, int c);

void func_11CF20(void)
{
    char *s;

    if (func_024610(0, 0xFF) != 0) {
        return;
    }
    if (func_111A38() == 0) {
        return;
    }
    func_0A40A8(1);
    s = func_10DFE0(0x1901);
    func_0C5620(0, s, 0, 0);
    func_0C5658(0x4B);
    func_0245E0(0, 1, 0xFF);
}
