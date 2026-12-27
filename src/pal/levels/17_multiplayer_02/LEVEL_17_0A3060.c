/* RAC5 role
 * Symbol: func_0A3060
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_0019D9E8, which func_0A30C8 fades.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A3CB0
 */
extern char D_0019D9E8[];
extern void func_096A38(int a0, int a1);
extern void func_096858(unsigned int a0);
extern unsigned int func_10E8A8(int a0);
extern void func_098A88(int a0, int a1, unsigned int a2);

void func_0A3060(void)
{
    unsigned int r;

    if (*(int *)D_0019D9E8 != 0) {
        func_096A38(0, 0);
        func_096858((((unsigned int)*(unsigned char *)D_0019D9E8) << 24) | 0x00FFFFFFu);
        r = func_10E8A8(0x1727);
        func_098A88(0x1CC, 0xFC, r);
    }
}
