/* RAC5 role
 * Symbol: func_0AD4A0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A9078 starts the timer in D_001CFAFC. DrawTargetGauge uses D_001CFB08
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AE0E8
 */
extern int D_001CFAFC;
extern int D_001CFB08;

void func_0AD4A0(void)
{
    int *v;
    int value;

    if (D_001CFAFC != 0) {
        D_001CFAFC--;
    }
    v = &D_001CFB08;
    if (D_001CFAFC == 0) {
        value = D_001CFB08 - 6;
    } else {
        value = D_001CFB08 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001CFB08 > hi) {
            D_001CFB08 = hi;
        }
    }
    if (D_001CFB08 < 0) {
        D_001CFB08 = 0;
    }
}
