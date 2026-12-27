/* RAC5 role
 * Symbol: func_0B4CA0
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001FC368, which func_0B4D08 fades.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B5958
 */
extern char D_001FC368[];
extern void func_0A8E80(int a0, int a1);
extern void func_0A8CA0(unsigned int a0);
extern unsigned int func_1324B0(int a0);
extern void func_0AAEA0(int a0, int a1, unsigned int a2);

void func_0B4CA0(void)
{
    unsigned int r;

    if (*(int *)D_001FC368 != 0) {
        func_0A8E80(0, 0);
        func_0A8CA0((((unsigned int)*(unsigned char *)D_001FC368) << 24) | 0x00FFFFFFu);
        r = func_1324B0(0x1727);
        func_0AAEA0(0x1CC, 0xFC, r);
    }
}
