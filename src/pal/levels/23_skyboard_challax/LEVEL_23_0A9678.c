/* RAC5 role
 * Symbol: func_0A9678
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A9588 uses D_001CF688 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AA2A8
 */
extern int D_001CF684;
extern int D_001CF688;

void func_0A9678(void)
{
    int *p;
    int v;
    int hi;

    if (D_001CF684 != 0) {
        D_001CF684 = D_001CF684 - 1;
    }
    p = &D_001CF688;
    if (D_001CF684 == 0) {
        v = D_001CF688 - 3;
    } else {
        v = D_001CF688 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001CF688) {
        D_001CF688 = hi;
    }
    if (D_001CF688 < 0) {
        D_001CF688 = 0;
    }
}
