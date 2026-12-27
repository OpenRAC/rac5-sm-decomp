/* RAC5 role
 * Symbol: func_0D57B8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0D5850 updates the prompt. func_025960 checks flag 0x91 and
 *   func_025980 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0D66B8
 */
extern int func_025960(int a, int b);
extern int func_129480(int a);
extern int func_019068(int a);
extern int func_0B6630(void);
extern void func_025980(int a, int b, int c);
extern int func_0D1D40(int key, int state, int arg);
extern unsigned char D_001F5648[];

void func_0D57B8(void)
{
    if (func_025960(0x91, 0) != 0) {
        return;
    }
    if (func_129480(0) != 3) {
        return;
    }
    if (func_019068(6) != 0) {
        if (func_0B6630() == 0x38) {
            return;
        }
    }
    func_025980(0x91, 1, 0);
    func_0D1D40(3, 0x1A63, 0x164B);
    D_001F5648[0] = 1;
}
