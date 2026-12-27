/* RAC5 role
 * Symbol: func_0B4A88
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_002149E8, which func_0B4AF0 fades.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B5740
 */
extern char D_002149E8[];
extern void func_0A8C00(int a0, int a1);
extern void func_0A8A20(unsigned int a0);
extern unsigned int func_130878(int a0);
extern void func_0AAC20(int a0, int a1, unsigned int a2);

void func_0B4A88(void)
{
    unsigned int r;

    if (*(int *)D_002149E8 != 0) {
        func_0A8C00(0, 0);
        func_0A8A20((((unsigned int)*(unsigned char *)D_002149E8) << 24) | 0x00FFFFFFu);
        r = func_130878(0x1727);
        func_0AAC20(0x1CC, 0xFC, r);
    }
}
