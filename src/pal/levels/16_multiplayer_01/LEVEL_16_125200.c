/* RAC5 role
 * Symbol: func_125200
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0C00 starts the timer in D_001BD4B0. DrawTargetGauge uses D_001BD4AC
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x126440
 */
extern int D_001BD4B0;
extern int D_001BD4AC;

void func_125200(void)
{
    int *v;
    int value;

    if (D_001BD4B0 != 0) {
        D_001BD4B0--;
    }
    v = &D_001BD4AC;
    if (D_001BD4B0 == 0) {
        value = D_001BD4AC - 6;
    } else {
        value = D_001BD4AC + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001BD4AC > hi) {
            D_001BD4AC = hi;
        }
    }
    if (D_001BD4AC < 0) {
        D_001BD4AC = 0;
    }
}
