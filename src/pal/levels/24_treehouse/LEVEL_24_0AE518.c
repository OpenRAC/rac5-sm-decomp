/* RAC5 role
 * Symbol: func_0AE518
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001CCFE8, which func_0AE580 fades.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AF170
 */
extern char D_001CCFE8[];
extern void func_0A26F8(int a0, int a1);
extern void func_0A2518(unsigned int a0);
extern unsigned int func_127FB0(int a0);
extern void func_0A4718(int a0, int a1, unsigned int a2);

void func_0AE518(void)
{
    unsigned int r;

    if (*(int *)D_001CCFE8 != 0) {
        func_0A26F8(0, 0);
        func_0A2518((((unsigned int)*(unsigned char *)D_001CCFE8) << 24) | 0x00FFFFFFu);
        r = func_127FB0(0x1727);
        func_0A4718(0x1CC, 0xFC, r);
    }
}
