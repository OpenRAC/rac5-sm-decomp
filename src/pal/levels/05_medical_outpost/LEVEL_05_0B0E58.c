/* RAC5 role
 * Symbol: func_0B0E58
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B0D68 uses D_001EB608 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B1AE8
 */
extern int D_001EB604;
extern int D_001EB608;

void func_0B0E58(void)
{
    int *p;
    int v;
    int hi;

    if (D_001EB604 != 0) {
        D_001EB604 = D_001EB604 - 1;
    }
    p = &D_001EB608;
    if (D_001EB604 == 0) {
        v = D_001EB608 - 3;
    } else {
        v = D_001EB608 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001EB608) {
        D_001EB608 = hi;
    }
    if (D_001EB608 < 0) {
        D_001EB608 = 0;
    }
}
