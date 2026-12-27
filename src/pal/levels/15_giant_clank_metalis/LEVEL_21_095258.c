/* RAC5 role
 * Symbol: func_095258
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00150FE8, which func_0952C0 fades.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x095E60
 */
extern char D_00150FE8[];
extern void func_089748(int a0, int a1);
extern void func_089568(unsigned int a0);
extern unsigned int func_0F1378(int a0);
extern void func_08B768(int a0, int a1, unsigned int a2);

void func_095258(void)
{
    unsigned int r;

    if (*(int *)D_00150FE8 != 0) {
        func_089748(0, 0);
        func_089568((((unsigned int)*(unsigned char *)D_00150FE8) << 24) | 0x00FFFFFFu);
        r = func_0F1378(0x1727);
        func_08B768(0x1CC, 0xFC, r);
    }
}
