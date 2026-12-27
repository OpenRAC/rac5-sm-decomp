/* RAC5 role
 * Symbol: func_0A0418
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0490 starts the timer in D_001AB374. DrawTargetGauge uses D_001AB390
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A1068
 */
extern int D_001AB374;
extern int D_001AB390;

void func_0A0418(void)
{
    int *v;
    int value;

    if (D_001AB374 != 0) {
        D_001AB374--;
    }
    v = &D_001AB390;
    if (D_001AB374 == 0) {
        value = D_001AB390 - 6;
    } else {
        value = D_001AB390 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AB390 > hi) {
            D_001AB390 = hi;
        }
    }
    if (D_001AB390 < 0) {
        D_001AB390 = 0;
    }
}
