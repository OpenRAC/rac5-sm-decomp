/* RAC5 role
 * Symbol: func_0B3260
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001EB6E8, which func_0B32C8 fades.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B3F08
 */
extern char D_001EB6E8[];
extern void func_0A7440(int a0, int a1);
extern void func_0A7260(unsigned int a0);
extern unsigned int func_12DE28(int a0);
extern void func_0A9460(int a0, int a1, unsigned int a2);

void func_0B3260(void)
{
    unsigned int r;

    if (*(int *)D_001EB6E8 != 0) {
        func_0A7440(0, 0);
        func_0A7260((((unsigned int)*(unsigned char *)D_001EB6E8) << 24) | 0x00FFFFFFu);
        r = func_12DE28(0x1727);
        func_0A9460(0x1CC, 0xFC, r);
    }
}
