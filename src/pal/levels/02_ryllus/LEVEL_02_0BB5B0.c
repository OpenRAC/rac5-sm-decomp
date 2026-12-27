/* RAC5 role
 * Symbol: func_0BB5B0
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00211328, which func_0BB618 fades.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0BC268
 */
extern char D_00211328[];
extern void func_0AF790(int a0, int a1);
extern void func_0AF5B0(unsigned int a0);
extern unsigned int func_138860(int a0);
extern void func_0B17B0(int a0, int a1, unsigned int a2);

void func_0BB5B0(void)
{
    unsigned int r;

    if (*(int *)D_00211328 != 0) {
        func_0AF790(0, 0);
        func_0AF5B0((((unsigned int)*(unsigned char *)D_00211328) << 24) | 0x00FFFFFFu);
        r = func_138860(0x1727);
        func_0B17B0(0x1CC, 0xFC, r);
    }
}
