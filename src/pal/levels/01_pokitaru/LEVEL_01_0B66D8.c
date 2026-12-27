/* RAC5 role
 * Symbol: func_0B66D8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B2298 starts the timer in D_001FC6FC. DrawTargetGauge uses D_001FC708
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B7390
 */
extern int D_001FC6FC;
extern int D_001FC708;

void func_0B66D8(void)
{
    int *v;
    int value;

    if (D_001FC6FC != 0) {
        D_001FC6FC--;
    }
    v = &D_001FC708;
    if (D_001FC6FC == 0) {
        value = D_001FC708 - 6;
    } else {
        value = D_001FC708 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001FC708 > hi) {
            D_001FC708 = hi;
        }
    }
    if (D_001FC708 < 0) {
        D_001FC708 = 0;
    }
}
