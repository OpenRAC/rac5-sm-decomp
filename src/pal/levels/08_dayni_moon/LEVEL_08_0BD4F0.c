/* RAC5 role
 * Symbol: func_0BD4F0
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0BD400 uses D_00245148 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0BE190
 */
extern int D_00245144;
extern int D_00245148;

void func_0BD4F0(void)
{
    int *p;
    int v;
    int hi;

    if (D_00245144 != 0) {
        D_00245144 = D_00245144 - 1;
    }
    p = &D_00245148;
    if (D_00245144 == 0) {
        v = D_00245148 - 3;
    } else {
        v = D_00245148 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00245148) {
        D_00245148 = hi;
    }
    if (D_00245148 < 0) {
        D_00245148 = 0;
    }
}
