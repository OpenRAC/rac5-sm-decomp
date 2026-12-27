/* RAC5 role
 * Symbol: func_0A0210
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A0120 uses D_001AB748 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A0E60
 */
extern int D_001AB744;
extern int D_001AB748;

void func_0A0210(void)
{
    int *p;
    int v;
    int hi;

    if (D_001AB744 != 0) {
        D_001AB744 = D_001AB744 - 1;
    }
    p = &D_001AB748;
    if (D_001AB744 == 0) {
        v = D_001AB748 - 3;
    } else {
        v = D_001AB748 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001AB748) {
        D_001AB748 = hi;
    }
    if (D_001AB748 < 0) {
        D_001AB748 = 0;
    }
}
