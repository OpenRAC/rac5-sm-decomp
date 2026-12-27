/* RAC5 role
 * Symbol: func_0AC110
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0AC020 uses D_001CCF08 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0ACD50
 */
extern int D_001CCF04;
extern int D_001CCF08;

void func_0AC110(void)
{
    int *p;
    int v;
    int hi;

    if (D_001CCF04 != 0) {
        D_001CCF04 = D_001CCF04 - 1;
    }
    p = &D_001CCF08;
    if (D_001CCF04 == 0) {
        v = D_001CCF08 - 3;
    } else {
        v = D_001CCF08 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001CCF08) {
        D_001CCF08 = hi;
    }
    if (D_001CCF08 < 0) {
        D_001CCF08 = 0;
    }
}
