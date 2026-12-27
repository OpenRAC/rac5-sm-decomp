/* RAC5 role
 * Symbol: func_0ABA80
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001CF768, which func_0ABAE8 fades.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AC6C8
 */
extern char D_001CF768[];
extern void func_09FBF0(int a0, int a1);
extern void func_09FA10(unsigned int a0);
extern unsigned int func_123C28(int a0);
extern void func_0A1C10(int a0, int a1, unsigned int a2);

void func_0ABA80(void)
{
    unsigned int r;

    if (*(int *)D_001CF768 != 0) {
        func_09FBF0(0, 0);
        func_09FA10((((unsigned int)*(unsigned char *)D_001CF768) << 24) | 0x00FFFFFFu);
        r = func_123C28(0x1727);
        func_0A1C10(0x1CC, 0xFC, r);
    }
}
