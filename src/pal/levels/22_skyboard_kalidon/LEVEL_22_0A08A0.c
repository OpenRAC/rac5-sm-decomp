/* RAC5 role
 * Symbol: func_0A08A0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0918 starts the timer in D_0015B534. DrawTargetGauge uses D_0015B550
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A14D0
 */
extern int D_0015B534;
extern int D_0015B550;

void func_0A08A0(void)
{
    int *v;
    int value;

    if (D_0015B534 != 0) {
        D_0015B534--;
    }
    v = &D_0015B550;
    if (D_0015B534 == 0) {
        value = D_0015B550 - 6;
    } else {
        value = D_0015B550 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0015B550 > hi) {
            D_0015B550 = hi;
        }
    }
    if (D_0015B550 < 0) {
        D_0015B550 = 0;
    }
}
