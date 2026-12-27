/* RAC5 role
 * Symbol: func_0B7E08
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0B7D18 uses D_00215748 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0B8AA8
 */
extern int D_00215744;
extern int D_00215748;

void func_0B7E08(void)
{
    int *p;
    int v;
    int hi;

    if (D_00215744 != 0) {
        D_00215744 = D_00215744 - 1;
    }
    p = &D_00215748;
    if (D_00215744 == 0) {
        v = D_00215748 - 3;
    } else {
        v = D_00215748 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_00215748) {
        D_00215748 = hi;
    }
    if (D_00215748 < 0) {
        D_00215748 = 0;
    }
}
