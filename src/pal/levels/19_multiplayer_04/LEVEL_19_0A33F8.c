/* RAC5 role
 * Symbol: func_0A33F8
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001AB568, which func_0A3460 fades.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A4048
 */
extern char D_001AB568[];
extern void func_096DD0(int a0, int a1);
extern void func_096BF0(unsigned int a0);
extern unsigned int func_10F9D0(int a0);
extern void func_098E20(int a0, int a1, unsigned int a2);

void func_0A33F8(void)
{
    unsigned int r;

    if (*(int *)D_001AB568 != 0) {
        func_096DD0(0, 0);
        func_096BF0((((unsigned int)*(unsigned char *)D_001AB568) << 24) | 0x00FFFFFFu);
        r = func_10F9D0(0x1727);
        func_098E20(0x1CC, 0xFC, r);
    }
}
