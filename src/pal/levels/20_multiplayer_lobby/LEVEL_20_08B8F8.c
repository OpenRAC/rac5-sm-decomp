/* RAC5 role
 * Symbol: func_08B8F8
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_08B808 uses D_0010C9A8 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08C4D8
 */
extern int D_0010C9A4;
extern int D_0010C9A8;

void func_08B8F8(void)
{
    int *p;
    int v;
    int hi;

    if (D_0010C9A4 != 0) {
        D_0010C9A4 = D_0010C9A4 - 1;
    }
    p = &D_0010C9A8;
    if (D_0010C9A4 == 0) {
        v = D_0010C9A8 - 3;
    } else {
        v = D_0010C9A8 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_0010C9A8) {
        D_0010C9A8 = hi;
    }
    if (D_0010C9A8 < 0) {
        D_0010C9A8 = 0;
    }
}
