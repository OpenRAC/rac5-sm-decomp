/* RAC5 role
 * Symbol: func_0B91A8
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B90B8 uses D_00211248 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0B9E48
 */
extern int D_00211244;
extern int D_00211248;

void func_0B91A8(void)
{
    int *p;
    int v;
    int hi;

    if (D_00211244 != 0) {
        D_00211244 = D_00211244 - 1;
    }
    p = &D_00211248;
    if (D_00211244 == 0) {
        v = D_00211248 - 3;
    } else {
        v = D_00211248 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00211248) {
        D_00211248 = hi;
    }
    if (D_00211248 < 0) {
        D_00211248 = 0;
    }
}
