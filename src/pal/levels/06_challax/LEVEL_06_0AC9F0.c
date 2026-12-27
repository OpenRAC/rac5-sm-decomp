/* RAC5 role
 * Symbol: func_0AC9F0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ACA68 starts the timer in D_001EB0B4. DrawTargetGauge uses D_001EB0D0
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0AD680
 */
extern int D_001EB0B4;
extern int D_001EB0D0;

void func_0AC9F0(void)
{
    int *v;
    int value;

    if (D_001EB0B4 != 0) {
        D_001EB0B4--;
    }
    v = &D_001EB0D0;
    if (D_001EB0B4 == 0) {
        value = D_001EB0D0 - 6;
    } else {
        value = D_001EB0D0 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EB0D0 > hi) {
            D_001EB0D0 = hi;
        }
    }
    if (D_001EB0D0 < 0) {
        D_001EB0D0 = 0;
    }
}
