/* RAC5 role
 * Symbol: func_0DC2F8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0DC390 updates the prompt. func_026D90 checks flag 0x91 and
 *   func_026DB0 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0DD208
 */
extern int func_026D90(int a, int b);
extern int func_130C10(int a);
extern int func_019EE8(int a);
extern int func_0BD078(void);
extern void func_026DB0(int a, int b, int c);
extern int func_0D8880(int key, int state, int arg);
extern unsigned char D_0020F748[];

void func_0DC2F8(void)
{
    if (func_026D90(0x91, 0) != 0) {
        return;
    }
    if (func_130C10(0) != 3) {
        return;
    }
    if (func_019EE8(6) != 0) {
        if (func_0BD078() == 0x38) {
            return;
        }
    }
    func_026DB0(0x91, 1, 0);
    func_0D8880(3, 0x1A63, 0x164B);
    D_0020F748[0] = 1;
}
