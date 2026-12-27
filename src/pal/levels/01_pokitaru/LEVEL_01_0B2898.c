/* RAC5 role
 * Symbol: func_0B2898
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B27A8 uses D_001FC288 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B3538
 */
extern int D_001FC284;
extern int D_001FC288;

void func_0B2898(void)
{
    int *p;
    int v;
    int hi;

    if (D_001FC284 != 0) {
        D_001FC284 = D_001FC284 - 1;
    }
    p = &D_001FC288;
    if (D_001FC284 == 0) {
        v = D_001FC288 - 3;
    } else {
        v = D_001FC288 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001FC288) {
        D_001FC288 = hi;
    }
    if (D_001FC288 < 0) {
        D_001FC288 = 0;
    }
}
