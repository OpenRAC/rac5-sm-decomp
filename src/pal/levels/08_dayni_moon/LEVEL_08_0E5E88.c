/* RAC5 role
 * Symbol: func_0E5E88
 * Name: ShowSavePromptOnce
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Shows message 0x1A63 with choice 0x164B when card status is three and the
 *   prompt has not been shown. Skips it in menu 0x38 during state six.
 * Evidence: func_0E5F20 updates the prompt. func_027AD8 checks flag 0x91 and
 *   func_027AF8 sets it before the dialog opens.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0E6D90
 */
extern int func_027AD8(int a, int b);
extern int func_1442E8(int a);
extern int func_01B1E0(int a);
extern int func_0C6C50(void);
extern void func_027AF8(int a, int b, int c);
extern int func_0E2410(int key, int state, int arg);
extern unsigned char D_0024F608[];

void func_0E5E88(void)
{
    if (func_027AD8(0x91, 0) != 0) {
        return;
    }
    if (func_1442E8(0) != 3) {
        return;
    }
    if (func_01B1E0(6) != 0) {
        if (func_0C6C50() == 0x38) {
            return;
        }
    }
    func_027AF8(0x91, 1, 0);
    func_0E2410(3, 0x1A63, 0x164B);
    D_0024F608[0] = 1;
}
