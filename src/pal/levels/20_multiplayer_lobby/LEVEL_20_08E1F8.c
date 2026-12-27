/* RAC5 role
 * Symbol: func_08E1F8
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_0010CAC8, which func_08E260 fades.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08EDD8
 */
extern char D_0010CAC8[];
extern void func_081C38(int a0, int a1);
extern void func_081A58(unsigned int a0);
extern unsigned int func_0E2118(int a0);
extern void func_083C88(int a0, int a1, unsigned int a2);

void func_08E1F8(void)
{
    unsigned int r;

    if (*(int *)D_0010CAC8 != 0) {
        func_081C38(0, 0);
        func_081A58((((unsigned int)*(unsigned char *)D_0010CAC8) << 24) | 0x00FFFFFFu);
        r = func_0E2118(0x1727);
        func_083C88(0x1CC, 0xFC, r);
    }
}
