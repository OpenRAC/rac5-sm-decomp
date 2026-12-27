/* RAC5 role
 * Symbol: func_08E260
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_08B2F8 starts the timer in D_0010CAC4. DrawTargetGauge uses D_0010CAC8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08EE40
 */
extern int D_0010CAC4;
extern int D_0010CAC8;

void func_08E260(void)
{
    int *v;
    int value;

    if (D_0010CAC4 != 0) {
        D_0010CAC4--;
    }
    v = &D_0010CAC8;
    if (D_0010CAC4 == 0) {
        value = D_0010CAC8 - 6;
    } else {
        value = D_0010CAC8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0010CAC8 > hi) {
            D_0010CAC8 = hi;
        }
    }
    if (D_0010CAC8 < 0) {
        D_0010CAC8 = 0;
    }
}
