/* RAC5 role
 * Symbol: func_0AFF68
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ABB10 starts the timer in D_001CD37C. DrawTargetGauge uses D_001CD388
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0B0BC0
 */
extern int D_001CD37C;
extern int D_001CD388;

void func_0AFF68(void)
{
    int *v;
    int value;

    if (D_001CD37C != 0) {
        D_001CD37C--;
    }
    v = &D_001CD388;
    if (D_001CD37C == 0) {
        value = D_001CD388 - 6;
    } else {
        value = D_001CD388 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001CD388 > hi) {
            D_001CD388 = hi;
        }
    }
    if (D_001CD388 < 0) {
        D_001CD388 = 0;
    }
}
