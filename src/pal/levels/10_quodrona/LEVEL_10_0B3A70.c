/* RAC5 role
 * Symbol: func_0B3A70
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B3980 uses D_00205288 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B4710
 */
extern int D_00205284;
extern int D_00205288;

void func_0B3A70(void)
{
    int *p;
    int v;
    int hi;

    if (D_00205284 != 0) {
        D_00205284 = D_00205284 - 1;
    }
    p = &D_00205288;
    if (D_00205284 == 0) {
        v = D_00205288 - 3;
    } else {
        v = D_00205288 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00205288) {
        D_00205288 = hi;
    }
    if (D_00205288 < 0) {
        D_00205288 = 0;
    }
}
