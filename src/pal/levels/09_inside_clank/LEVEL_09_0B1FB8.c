/* RAC5 role
 * Symbol: func_0B1FB8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0AF548 starts the timer in D_001E6164. DrawTargetGauge uses D_001E6168
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B2C70
 */
extern int D_001E6164;
extern int D_001E6168;

void func_0B1FB8(void)
{
    int *v;
    int value;

    if (D_001E6164 != 0) {
        D_001E6164--;
    }
    v = &D_001E6168;
    if (D_001E6164 == 0) {
        value = D_001E6168 - 6;
    } else {
        value = D_001E6168 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001E6168 > hi) {
            D_001E6168 = hi;
        }
    }
    if (D_001E6168 < 0) {
        D_001E6168 = 0;
    }
}
