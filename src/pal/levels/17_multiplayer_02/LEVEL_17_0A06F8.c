/* RAC5 role
 * Symbol: func_0A06F8
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A0608 uses D_0019D8C8 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A1348
 */
extern int D_0019D8C4;
extern int D_0019D8C8;

void func_0A06F8(void)
{
    int *p;
    int v;
    int hi;

    if (D_0019D8C4 != 0) {
        D_0019D8C4 = D_0019D8C4 - 1;
    }
    p = &D_0019D8C8;
    if (D_0019D8C4 == 0) {
        v = D_0019D8C8 - 3;
    } else {
        v = D_0019D8C8 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_0019D8C8) {
        D_0019D8C8 = hi;
    }
    if (D_0019D8C8 < 0) {
        D_0019D8C8 = 0;
    }
}
