/* RAC5 role
 * Symbol: func_0A3460
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0490 starts the timer in D_001AB564. DrawTargetGauge uses D_001AB568
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A40B0
 */
extern int D_001AB564;
extern int D_001AB568;

void func_0A3460(void)
{
    int *v;
    int value;

    if (D_001AB564 != 0) {
        D_001AB564--;
    }
    v = &D_001AB568;
    if (D_001AB564 == 0) {
        value = D_001AB568 - 6;
    } else {
        value = D_001AB568 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AB568 > hi) {
            D_001AB568 = hi;
        }
    }
    if (D_001AB568 < 0) {
        D_001AB568 = 0;
    }
}
