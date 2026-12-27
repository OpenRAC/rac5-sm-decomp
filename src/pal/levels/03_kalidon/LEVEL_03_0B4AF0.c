/* RAC5 role
 * Symbol: func_0B4AF0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B2080 starts the timer in D_002149E4. DrawTargetGauge uses D_002149E8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B57A8
 */
extern int D_002149E4;
extern int D_002149E8;

void func_0B4AF0(void)
{
    int *v;
    int value;

    if (D_002149E4 != 0) {
        D_002149E4--;
    }
    v = &D_002149E8;
    if (D_002149E4 == 0) {
        value = D_002149E8 - 6;
    } else {
        value = D_002149E8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_002149E8 > hi) {
            D_002149E8 = hi;
        }
    }
    if (D_002149E8 < 0) {
        D_002149E8 = 0;
    }
}
