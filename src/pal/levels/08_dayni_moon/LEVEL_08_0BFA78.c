/* RAC5 role
 * Symbol: func_0BFA78
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00245228, which func_0BFAE0 fades.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C0730
 */
extern char D_00245228[];
extern void func_0B37B8(int a0, int a1);
extern void func_0B35D8(unsigned int a0);
extern unsigned int func_1439E8(int a0);
extern void func_0B57D8(int a0, int a1, unsigned int a2);

void func_0BFA78(void)
{
    unsigned int r;

    if (*(int *)D_00245228 != 0) {
        func_0B37B8(0, 0);
        func_0B35D8((((unsigned int)*(unsigned char *)D_00245228) << 24) | 0x00FFFFFFu);
        r = func_1439E8(0x1727);
        func_0B57D8(0x1CC, 0xFC, r);
    }
}
