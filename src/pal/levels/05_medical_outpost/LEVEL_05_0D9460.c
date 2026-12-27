/* RAC5 role
 * Symbol: func_0D9460
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0D94F8 updates the prompt. func_0261F0 checks flag 0x91 and
 *   func_026210 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0DA360
 */
extern int func_0261F0(int a, int b);
extern int func_12E728(int a);
extern int func_019E00(int a);
extern int func_0BA2D8(void);
extern void func_026210(int a, int b, int c);
extern int func_0D59E8(int key, int state, int arg);
extern unsigned char D_001F5AC8[];

void func_0D9460(void)
{
    if (func_0261F0(0x91, 0) != 0) {
        return;
    }
    if (func_12E728(0) != 3) {
        return;
    }
    if (func_019E00(6) != 0) {
        if (func_0BA2D8() == 0x38) {
            return;
        }
    }
    func_026210(0x91, 1, 0);
    func_0D59E8(3, 0x1A63, 0x164B);
    D_001F5AC8[0] = 1;
}
