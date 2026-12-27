/* RAC5 role
 * Symbol: func_0BA390
 * Name: DrawLoadingNotice
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Draw the localized loading notice in white at the current opacity, ending at
 *   x 460 and y 252. Skip it when the opacity word is zero.
 * Evidence: Text 0x1727 asks the player to wait while loading. DrawTextEndingAt uses the
 *   color set from D_00215828, which func_0BA3F8 fades.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BB048
 */
extern char D_00215828[];
extern void func_0AE0D0(int a0, int a1);
extern void func_0ADEF0(unsigned int a0);
extern unsigned int func_13E930(int a0);
extern void func_0B00F0(int a0, int a1, unsigned int a2);

void func_0BA390(void)
{
    unsigned int r;

    if (*(int *)D_00215828 != 0) {
        func_0AE0D0(0, 0);
        func_0ADEF0((((unsigned int)*(unsigned char *)D_00215828) << 24) | 0x00FFFFFFu);
        r = func_13E930(0x1727);
        func_0B00F0(0x1CC, 0xFC, r);
    }
}
