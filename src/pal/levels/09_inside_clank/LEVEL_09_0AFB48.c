/* RAC5 role
 * Symbol: func_0AFB48
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0AFA58 uses D_001E6088 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B07E8
 */
extern int D_001E6084;
extern int D_001E6088;

void func_0AFB48(void)
{
    int *p;
    int v;
    int hi;

    if (D_001E6084 != 0) {
        D_001E6084 = D_001E6084 - 1;
    }
    p = &D_001E6088;
    if (D_001E6084 == 0) {
        v = D_001E6088 - 3;
    } else {
        v = D_001E6088 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001E6088) {
        D_001E6088 = hi;
    }
    if (D_001E6088 < 0) {
        D_001E6088 = 0;
    }
}
