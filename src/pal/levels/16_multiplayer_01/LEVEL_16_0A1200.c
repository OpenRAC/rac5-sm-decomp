/* RAC5 role
 * Symbol: func_0A1200
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A1110 uses D_001AA2C8 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A1E50
 */
extern int D_001AA2C4;
extern int D_001AA2C8;

void func_0A1200(void)
{
    int *p;
    int v;
    int hi;

    if (D_001AA2C4 != 0) {
        D_001AA2C4 = D_001AA2C4 - 1;
    }
    p = &D_001AA2C8;
    if (D_001AA2C4 == 0) {
        v = D_001AA2C8 - 3;
    } else {
        v = D_001AA2C8 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001AA2C8) {
        D_001AA2C8 = hi;
    }
    if (D_001AA2C8 < 0) {
        D_001AA2C8 = 0;
    }
}
