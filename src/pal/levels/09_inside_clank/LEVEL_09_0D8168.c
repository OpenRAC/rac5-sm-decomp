/* RAC5 role
 * Symbol: func_0D8168
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0D8200 updates the prompt. func_0264B8 checks flag 0x91 and
 *   func_0264D8 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0D9078
 */
extern int func_0264B8(int a, int b);
extern int func_12BD48(int a);
extern int func_019C58(int a);
extern int func_0B8FE0(void);
extern void func_0264D8(int a, int b, int c);
extern int func_0D46F0(int key, int state, int arg);
extern unsigned char D_001F0548[];

void func_0D8168(void)
{
    if (func_0264B8(0x91, 0) != 0) {
        return;
    }
    if (func_12BD48(0) != 3) {
        return;
    }
    if (func_019C58(6) != 0) {
        if (func_0B8FE0() == 0x38) {
            return;
        }
    }
    func_0264D8(0x91, 1, 0);
    func_0D46F0(3, 0x1A63, 0x164B);
    D_001F0548[0] = 1;
}
