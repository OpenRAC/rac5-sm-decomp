/* RAC5 role
 * Symbol: func_0A2B78
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001AB868, which func_0A2BE0 fades.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A37C8
 */
extern char D_001AB868[];
extern void func_096550(int a0, int a1);
extern void func_096370(unsigned int a0);
extern unsigned int func_10DFE0(int a0);
extern void func_0985A0(int a0, int a1, unsigned int a2);

void func_0A2B78(void)
{
    unsigned int r;

    if (*(int *)D_001AB868 != 0) {
        func_096550(0, 0);
        func_096370((((unsigned int)*(unsigned char *)D_001AB868) << 24) | 0x00FFFFFFu);
        r = func_10DFE0(0x1727);
        func_0985A0(0x1CC, 0xFC, r);
    }
}
