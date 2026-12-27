/* RAC5 role
 * Symbol: func_0E0778
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0E0810 updates the prompt. func_027140 checks flag 0x91 and
 *   func_027160 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0E1680
 */
extern int func_027140(int a, int b);
extern int func_13F230(int a);
extern int func_01A4E8(int a);
extern int func_0C1540(void);
extern void func_027160(int a, int b, int c);
extern int func_0DCD00(int key, int state, int arg);
extern unsigned char D_0021FC08[];

void func_0E0778(void)
{
    if (func_027140(0x91, 0) != 0) {
        return;
    }
    if (func_13F230(0) != 3) {
        return;
    }
    if (func_01A4E8(6) != 0) {
        if (func_0C1540() == 0x38) {
            return;
        }
    }
    func_027160(0x91, 1, 0);
    func_0DCD00(3, 0x1A63, 0x164B);
    D_0021FC08[0] = 1;
}
