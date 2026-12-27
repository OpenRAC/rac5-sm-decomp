/* RAC5 role
 * Symbol: func_0A0B88
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0C00 starts the timer in D_001AA1F4. DrawTargetGauge uses D_001AA210
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A17D8
 */
extern int D_001AA1F4;
extern int D_001AA210;

void func_0A0B88(void)
{
    int *v;
    int value;

    if (D_001AA1F4 != 0) {
        D_001AA1F4--;
    }
    v = &D_001AA210;
    if (D_001AA1F4 == 0) {
        value = D_001AA210 - 6;
    } else {
        value = D_001AA210 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AA210 > hi) {
            D_001AA210 = hi;
        }
    }
    if (D_001AA210 < 0) {
        D_001AA210 = 0;
    }
}
