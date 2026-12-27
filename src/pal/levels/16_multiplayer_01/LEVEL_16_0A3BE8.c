/* RAC5 role
 * Symbol: func_0A3BE8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0C00 starts the timer in D_001AA3E4. DrawTargetGauge uses D_001AA3E8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0A4838
 */
extern int D_001AA3E4;
extern int D_001AA3E8;

void func_0A3BE8(void)
{
    int *v;
    int value;

    if (D_001AA3E4 != 0) {
        D_001AA3E4--;
    }
    v = &D_001AA3E8;
    if (D_001AA3E4 == 0) {
        value = D_001AA3E8 - 6;
    } else {
        value = D_001AA3E8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001AA3E8 > hi) {
            D_001AA3E8 = hi;
        }
    }
    if (D_001AA3E8 < 0) {
        D_001AA3E8 = 0;
    }
}
