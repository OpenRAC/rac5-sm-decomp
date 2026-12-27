/* RAC5 role
 * Symbol: func_0B48F8
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B4808 uses D_00210588 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B5598
 */
extern int D_00210584;
extern int D_00210588;

void func_0B48F8(void)
{
    int *p;
    int v;
    int hi;

    if (D_00210584 != 0) {
        D_00210584 = D_00210584 - 1;
    }
    p = &D_00210588;
    if (D_00210584 == 0) {
        v = D_00210588 - 3;
    } else {
        v = D_00210588 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00210588) {
        D_00210588 = hi;
    }
    if (D_00210588 < 0) {
        D_00210588 = 0;
    }
}
