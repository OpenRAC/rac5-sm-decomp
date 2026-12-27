/* RAC5 role
 * Symbol: func_09FB98
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_09FC10 starts the timer in D_001AB674. DrawTargetGauge uses D_001AB690
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A07E8
 */
extern int D_001AB674;
extern int D_001AB690;

void func_09FB98(void)
{
    int *v;
    int value;

    if (D_001AB674 != 0) {
        D_001AB674--;
    }
    v = &D_001AB690;
    if (D_001AB674 == 0) {
        value = D_001AB690 - 6;
    } else {
        value = D_001AB690 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AB690 > hi) {
            D_001AB690 = hi;
        }
    }
    if (D_001AB690 < 0) {
        D_001AB690 = 0;
    }
}
