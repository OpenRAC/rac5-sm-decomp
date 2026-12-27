/* RAC5 role
 * Symbol: func_0A4FE0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0490 starts the timer in D_001AB8FC. DrawTargetGauge uses D_001AB908
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0A5C30
 */
extern int D_001AB8FC;
extern int D_001AB908;

void func_0A4FE0(void)
{
    int *v;
    int value;

    if (D_001AB8FC != 0) {
        D_001AB8FC--;
    }
    v = &D_001AB908;
    if (D_001AB8FC == 0) {
        value = D_001AB908 - 6;
    } else {
        value = D_001AB908 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AB908 > hi) {
            D_001AB908 = hi;
        }
    }
    if (D_001AB908 < 0) {
        D_001AB908 = 0;
    }
}
