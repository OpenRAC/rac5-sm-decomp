/* RAC5 role
 * Symbol: func_0B3988
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0AF548 starts the timer in D_001E64FC. DrawTargetGauge uses D_001E6508
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B4640
 */
extern int D_001E64FC;
extern int D_001E6508;

void func_0B3988(void)
{
    int *v;
    int value;

    if (D_001E64FC != 0) {
        D_001E64FC--;
    }
    v = &D_001E6508;
    if (D_001E64FC == 0) {
        value = D_001E6508 - 6;
    } else {
        value = D_001E6508 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001E6508 > hi) {
            D_001E6508 = hi;
        }
    }
    if (D_001E6508 < 0) {
        D_001E6508 = 0;
    }
}
