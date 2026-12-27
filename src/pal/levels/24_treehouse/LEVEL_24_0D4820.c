/* RAC5 role
 * Symbol: func_0D4820
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0D48B8 updates the prompt. func_024DE0 checks flag 0x91 and
 *   func_024E00 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0D56C8
 */
extern int func_024DE0(int a, int b);
extern int func_1288B0(int a);
extern int func_018E58(int a);
extern int func_0B55F0(void);
extern void func_024E00(int a, int b, int c);
extern int func_0D0DA8(int key, int state, int arg);
extern unsigned char D_001D73C8[];

void func_0D4820(void)
{
    if (func_024DE0(0x91, 0) != 0) {
        return;
    }
    if (func_1288B0(0) != 3) {
        return;
    }
    if (func_018E58(6) != 0) {
        if (func_0B55F0() == 0x38) {
            return;
        }
    }
    func_024E00(0x91, 1, 0);
    func_0D0DA8(3, 0x1A63, 0x164B);
    D_001D73C8[0] = 1;
}
