/* RAC5 role
 * Symbol: func_08B280
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_08B2F8 starts the timer in D_0010C8D4. DrawTargetGauge uses D_0010C8F0
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x08BE60
 */
extern int D_0010C8D4;
extern int D_0010C8F0;

void func_08B280(void)
{
    int *v;
    int value;

    if (D_0010C8D4 != 0) {
        D_0010C8D4--;
    }
    v = &D_0010C8F0;
    if (D_0010C8D4 == 0) {
        value = D_0010C8F0 - 6;
    } else {
        value = D_0010C8F0 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0010C8F0 > hi) {
            D_0010C8F0 = hi;
        }
    }
    if (D_0010C8F0 < 0) {
        D_0010C8F0 = 0;
    }
}
