/* RAC5 role
 * Symbol: func_0AE580
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ABB10 starts the timer in D_001CCFE4. DrawTargetGauge uses D_001CCFE8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AF1D8
 */
extern int D_001CCFE4;
extern int D_001CCFE8;

void func_0AE580(void)
{
    int *v;
    int value;

    if (D_001CCFE4 != 0) {
        D_001CCFE4--;
    }
    v = &D_001CCFE8;
    if (D_001CCFE4 == 0) {
        value = D_001CCFE8 - 6;
    } else {
        value = D_001CCFE8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001CCFE8 > hi) {
            D_001CCFE8 = hi;
        }
    }
    if (D_001CCFE8 < 0) {
        D_001CCFE8 = 0;
    }
}
