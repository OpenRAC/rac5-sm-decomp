/* RAC5 role
 * Symbol: func_0D1CE8
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0D1D80 updates the prompt. func_025208 checks flag 0x91 and
 *   func_025228 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0D2B88
 */
extern int func_025208(int a, int b);
extern int func_124528(int a);
extern int func_019378(int a);
extern int func_0B2AC8(void);
extern void func_025228(int a, int b, int c);
extern int func_0CE270(int key, int state, int arg);
extern unsigned char D_001D9B48[];

void func_0D1CE8(void)
{
    if (func_025208(0x91, 0) != 0) {
        return;
    }
    if (func_124528(0) != 3) {
        return;
    }
    if (func_019378(6) != 0) {
        if (func_0B2AC8() == 0x38) {
            return;
        }
    }
    func_025228(0x91, 1, 0);
    func_0CE270(3, 0x1A63, 0x164B);
    D_001D9B48[0] = 1;
}
