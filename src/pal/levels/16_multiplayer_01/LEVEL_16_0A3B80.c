/* RAC5 role
 * Symbol: func_0A3B80
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001AA3E8, which func_0A3BE8 fades.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A47D0
 */
extern char D_001AA3E8[];
extern void func_097540(int a0, int a1);
extern void func_097360(unsigned int a0);
extern unsigned int func_10F330(int a0);
extern void func_099590(int a0, int a1, unsigned int a2);

void func_0A3B80(void)
{
    unsigned int r;

    if (*(int *)D_001AA3E8 != 0) {
        func_097540(0, 0);
        func_097360((((unsigned int)*(unsigned char *)D_001AA3E8) << 24) | 0x00FFFFFFu);
        r = func_10F330(0x1727);
        func_099590(0x1CC, 0xFC, r);
    }
}
