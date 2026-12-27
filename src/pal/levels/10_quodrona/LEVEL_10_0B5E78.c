/* RAC5 role
 * Symbol: func_0B5E78
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00205368, which func_0B5EE0 fades.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B6B30
 */
extern char D_00205368[];
extern void func_0A9F98(int a0, int a1);
extern void func_0A9DB8(unsigned int a0);
extern unsigned int func_130310(int a0);
extern void func_0ABFB8(int a0, int a1, unsigned int a2);

void func_0B5E78(void)
{
    unsigned int r;

    if (*(int *)D_00205368 != 0) {
        func_0A9F98(0, 0);
        func_0A9DB8((((unsigned int)*(unsigned char *)D_00205368) << 24) | 0x00FFFFFFu);
        r = func_130310(0x1727);
        func_0ABFB8(0x1CC, 0xFC, r);
    }
}
