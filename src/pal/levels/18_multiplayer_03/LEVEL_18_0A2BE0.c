/* RAC5 role
 * Symbol: func_0A2BE0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_09FC10 starts the timer in D_001AB864. DrawTargetGauge uses D_001AB868
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A3830
 */
extern int D_001AB864;
extern int D_001AB868;

void func_0A2BE0(void)
{
    int *v;
    int value;

    if (D_001AB864 != 0) {
        D_001AB864--;
    }
    v = &D_001AB868;
    if (D_001AB864 == 0) {
        value = D_001AB868 - 6;
    } else {
        value = D_001AB868 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AB868 > hi) {
            D_001AB868 = hi;
        }
    }
    if (D_001AB868 < 0) {
        D_001AB868 = 0;
    }
}
