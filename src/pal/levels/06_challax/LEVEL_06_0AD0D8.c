/* RAC5 role
 * Symbol: func_0AD0D8
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0ACFE8 uses D_001EB188 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0ADD68
 */
extern int D_001EB184;
extern int D_001EB188;

void func_0AD0D8(void)
{
    int *p;
    int v;
    int hi;

    if (D_001EB184 != 0) {
        D_001EB184 = D_001EB184 - 1;
    }
    p = &D_001EB188;
    if (D_001EB184 == 0) {
        v = D_001EB188 - 3;
    } else {
        v = D_001EB188 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001EB188) {
        D_001EB188 = hi;
    }
    if (D_001EB188 < 0) {
        D_001EB188 = 0;
    }
}
