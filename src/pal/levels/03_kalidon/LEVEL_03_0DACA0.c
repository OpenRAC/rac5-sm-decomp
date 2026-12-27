/* RAC5 role
 * Symbol: func_0DACA0
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0DAD38 updates the prompt. func_027390 checks flag 0x91 and
 *   func_0273B0 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0DBBB0
 */
extern int func_027390(int a, int b);
extern int func_131178(int a);
extern int func_01A5D0(int a);
extern int func_0BBB18(void);
extern void func_0273B0(int a, int b, int c);
extern int func_0D7228(int key, int state, int arg);
extern unsigned char D_0021EDC8[];

void func_0DACA0(void)
{
    if (func_027390(0x91, 0) != 0) {
        return;
    }
    if (func_131178(0) != 3) {
        return;
    }
    if (func_01A5D0(6) != 0) {
        if (func_0BBB18() == 0x38) {
            return;
        }
    }
    func_0273B0(0x91, 1, 0);
    func_0D7228(3, 0x1A63, 0x164B);
    D_0021EDC8[0] = 1;
}
