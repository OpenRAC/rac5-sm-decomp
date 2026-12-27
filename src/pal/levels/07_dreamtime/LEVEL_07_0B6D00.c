/* RAC5 role
 * Symbol: func_0B6D00
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00210668, which func_0B6D68 fades.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B79B8
 */
extern char D_00210668[];
extern void func_0AAE80(int a0, int a1);
extern void func_0AACA0(unsigned int a0);
extern unsigned int func_1354B0(int a0);
extern void func_0ACEA0(int a0, int a1, unsigned int a2);

void func_0B6D00(void)
{
    unsigned int r;

    if (*(int *)D_00210668 != 0) {
        func_0AAE80(0, 0);
        func_0AACA0((((unsigned int)*(unsigned char *)D_00210668) << 24) | 0x00FFFFFFu);
        r = func_1354B0(0x1727);
        func_0ACEA0(0x1CC, 0xFC, r);
    }
}
