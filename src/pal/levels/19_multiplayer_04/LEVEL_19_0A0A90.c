/* RAC5 role
 * Symbol: func_0A0A90
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A09A0 uses D_001AB448 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A16E0
 */
extern int D_001AB444;
extern int D_001AB448;

void func_0A0A90(void)
{
    int *p;
    int v;
    int hi;

    if (D_001AB444 != 0) {
        D_001AB444 = D_001AB444 - 1;
    }
    p = &D_001AB448;
    if (D_001AB444 == 0) {
        v = D_001AB448 - 3;
    } else {
        v = D_001AB448 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_001AB448) {
        D_001AB448 = hi;
    }
    if (D_001AB448 < 0) {
        D_001AB448 = 0;
    }
}
