/* RAC5 role
 * Symbol: func_0C93F8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0C9490 updates the prompt. func_021E40 checks flag 0x91 and
 *   func_021E60 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0CA298
 */
extern int func_021E40(int a, int b);
extern int func_10A280(int a);
extern int func_016E80(int a);
extern int func_0AA1D8(void);
extern void func_021E60(int a, int b, int c);
extern int func_0C5980(int key, int state, int arg);
extern unsigned char D_00165AC8[];

void func_0C93F8(void)
{
    if (func_021E40(0x91, 0) != 0) {
        return;
    }
    if (func_10A280(0) != 3) {
        return;
    }
    if (func_016E80(6) != 0) {
        if (func_0AA1D8() == 0x38) {
            return;
        }
    }
    func_021E60(0x91, 1, 0);
    func_0C5980(3, 0x1A63, 0x164B);
    D_00165AC8[0] = 1;
}
