/* RAC5 role
 * Symbol: func_0BB4F8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0BB590 updates the prompt. func_0214A0 checks flag 0x91 and
 *   func_0214C0 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0BC358
 */
extern int func_0214A0(int a, int b);
extern int func_0F1C78(int a);
extern int func_016A50(int a);
extern int func_09C378(void);
extern void func_0214C0(int a, int b, int c);
extern int func_0B7A80(int key, int state, int arg);
extern unsigned char D_0015B3C8[];

void func_0BB4F8(void)
{
    if (func_0214A0(0x91, 0) != 0) {
        return;
    }
    if (func_0F1C78(0) != 3) {
        return;
    }
    if (func_016A50(6) != 0) {
        if (func_09C378() == 0x38) {
            return;
        }
    }
    func_0214C0(0x91, 1, 0);
    func_0B7A80(3, 0x1A63, 0x164B);
    D_0015B3C8[0] = 1;
}
