/* RAC5 role
 * Symbol: func_0A3298
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_0015B6E8, which func_0A3300 fades.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A3EE0
 */
extern char D_0015B6E8[];
extern void func_097490(int a0, int a1);
extern void func_0972B0(unsigned int a0);
extern unsigned int func_109980(int a0);
extern void func_0994B0(int a0, int a1, unsigned int a2);

void func_0A3298(void)
{
    unsigned int r;

    if (*(int *)D_0015B6E8 != 0) {
        func_097490(0, 0);
        func_0972B0((((unsigned int)*(unsigned char *)D_0015B6E8) << 24) | 0x00FFFFFFu);
        r = func_109980(0x1727);
        func_0994B0(0x1CC, 0xFC, r);
    }
}
