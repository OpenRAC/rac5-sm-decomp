/* RAC5 role
 * Symbol: func_0AF4E0
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_001EB268, which func_0AF548 fades.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B0188
 */
extern char D_001EB268[];
extern void func_0A3650(int a0, int a1);
extern void func_0A3470(unsigned int a0);
extern unsigned int func_128B80(int a0);
extern void func_0A5670(int a0, int a1, unsigned int a2);

void func_0AF4E0(void)
{
    unsigned int r;

    if (*(int *)D_001EB268 != 0) {
        func_0A3650(0, 0);
        func_0A3470((((unsigned int)*(unsigned char *)D_001EB268) << 24) | 0x00FFFFFFu);
        r = func_128B80(0x1727);
        func_0A5670(0x1CC, 0xFC, r);
    }
}
