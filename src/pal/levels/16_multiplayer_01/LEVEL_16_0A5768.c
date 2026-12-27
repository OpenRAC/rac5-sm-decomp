/* RAC5 role
 * Symbol: func_0A5768
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0C00 starts the timer in D_001AA77C. DrawTargetGauge uses D_001AA788
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A63B8
 */
extern int D_001AA77C;
extern int D_001AA788;

void func_0A5768(void)
{
    int *v;
    int value;

    if (D_001AA77C != 0) {
        D_001AA77C--;
    }
    v = &D_001AA788;
    if (D_001AA77C == 0) {
        value = D_001AA788 - 6;
    } else {
        value = D_001AA788 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AA788 > hi) {
            D_001AA788 = hi;
        }
    }
    if (D_001AA788 < 0) {
        D_001AA788 = 0;
    }
}
