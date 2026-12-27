/* RAC5 role
 * Symbol: func_0DCF18
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0DCFB0 updates the prompt. func_027810 checks flag 0x91 and
 *   func_027830 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0DDE28
 */
extern int func_027810(int a, int b);
extern int func_135DB0(int a);
extern int func_01AF28(int a);
extern int func_0BDD90(void);
extern void func_027830(int a, int b, int c);
extern int func_0D94A0(int key, int state, int arg);
extern unsigned char D_0021AA48[];

void func_0DCF18(void)
{
    if (func_027810(0x91, 0) != 0) {
        return;
    }
    if (func_135DB0(0) != 3) {
        return;
    }
    if (func_01AF28(6) != 0) {
        if (func_0BDD90() == 0x38) {
            return;
        }
    }
    func_027830(0x91, 1, 0);
    func_0D94A0(3, 0x1A63, 0x164B);
    D_0021AA48[0] = 1;
}
