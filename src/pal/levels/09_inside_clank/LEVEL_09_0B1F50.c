/* RAC5 role
 * Symbol: func_0B1F50
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001E6168, which func_0B1FB8 fades.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B2C08
 */
extern char D_001E6168[];
extern void func_0A6130(int a0, int a1);
extern void func_0A5F50(unsigned int a0);
extern unsigned int func_12B448(int a0);
extern void func_0A8150(int a0, int a1, unsigned int a2);

void func_0B1F50(void)
{
    unsigned int r;

    if (*(int *)D_001E6168 != 0) {
        func_0A6130(0, 0);
        func_0A5F50((((unsigned int)*(unsigned char *)D_001E6168) << 24) | 0x00FFFFFFu);
        r = func_12B448(0x1727);
        func_0A8150(0x1CC, 0xFC, r);
    }
}
