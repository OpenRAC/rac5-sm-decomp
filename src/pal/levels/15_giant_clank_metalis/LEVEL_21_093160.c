/* RAC5 role
 * Symbol: func_093160
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_093070 uses D_00150F08 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x093D68
 */
extern int D_00150F04;
extern int D_00150F08;

void func_093160(void)
{
    int *p;
    int v;
    int hi;

    if (D_00150F04 != 0) {
        D_00150F04 = D_00150F04 - 1;
    }
    p = &D_00150F08;
    if (D_00150F04 == 0) {
        v = D_00150F08 - 3;
    } else {
        v = D_00150F08 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00150F08) {
        D_00150F08 = hi;
    }
    if (D_00150F08 < 0) {
        D_00150F08 = 0;
    }
}
