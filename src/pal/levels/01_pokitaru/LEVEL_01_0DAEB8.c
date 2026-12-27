/* RAC5 role
 * Symbol: func_0DAEB8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0DAF50 updates the prompt. func_0274B0 checks flag 0x91 and
 *   func_0274D0 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0DBDC8
 */
extern int func_0274B0(int a, int b);
extern int func_132DB0(int a);
extern int func_01A868(int a);
extern int func_0BBD30(void);
extern void func_0274D0(int a, int b, int c);
extern int func_0D7440(int key, int state, int arg);
extern unsigned char D_00206748[];

void func_0DAEB8(void)
{
    if (func_0274B0(0x91, 0) != 0) {
        return;
    }
    if (func_132DB0(0) != 3) {
        return;
    }
    if (func_01A868(6) != 0) {
        if (func_0BBD30() == 0x38) {
            return;
        }
    }
    func_0274D0(0x91, 1, 0);
    func_0D7440(3, 0x1A63, 0x164B);
    D_00206748[0] = 1;
}
