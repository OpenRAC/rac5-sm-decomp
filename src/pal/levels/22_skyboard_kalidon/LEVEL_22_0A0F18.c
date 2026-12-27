/* RAC5 role
 * Symbol: func_0A0F18
 * Name: FadeHudIcon
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the icon timer and fade in by three while it remains active. Fade
 *   out by three at expiry and keep opacity between zero and 255.
 * Evidence: func_0A0E28 uses D_0015B608 as the alpha for sprite list 0x0A and an optional
 *   icon in rectangle 0x3E. The icon's meaning is unclear.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A1B48
 */
extern int D_0015B604;
extern int D_0015B608;

void func_0A0F18(void)
{
    int *p;
    int v;
    int hi;

    if (D_0015B604 != 0) {
        D_0015B604 = D_0015B604 - 1;
    }
    p = &D_0015B608;
    if (D_0015B604 == 0) {
        v = D_0015B608 - 3;
    } else {
        v = D_0015B608 + 3;
    }
    *p = v;
    hi = 255;
    if (hi < D_0015B608) {
        D_0015B608 = hi;
    }
    if (D_0015B608 < 0) {
        D_0015B608 = 0;
    }
}
