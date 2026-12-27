/* RAC5 role
 * Symbol: func_0B2680
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B2590 uses D_00214908 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B3320
 */
extern int D_00214904;
extern int D_00214908;

void func_0B2680(void)
{
    int *p;
    int v;
    int hi;

    if (D_00214904 != 0) {
        D_00214904 = D_00214904 - 1;
    }
    p = &D_00214908;
    if (D_00214904 == 0) {
        v = D_00214908 - 3;
    } else {
        v = D_00214908 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00214908) {
        D_00214908 = hi;
    }
    if (D_00214908 < 0) {
        D_00214908 = 0;
    }
}
