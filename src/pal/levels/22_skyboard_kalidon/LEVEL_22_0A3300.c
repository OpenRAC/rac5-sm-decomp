/* RAC5 role
 * Symbol: func_0A3300
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0918 starts the timer in D_0015B6E4. DrawTargetGauge uses D_0015B6E8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A3F48
 */
extern int D_0015B6E4;
extern int D_0015B6E8;

void func_0A3300(void)
{
    int *v;
    int value;

    if (D_0015B6E4 != 0) {
        D_0015B6E4--;
    }
    v = &D_0015B6E8;
    if (D_0015B6E4 == 0) {
        value = D_0015B6E8 - 6;
    } else {
        value = D_0015B6E8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0015B6E8 > hi) {
            D_0015B6E8 = hi;
        }
    }
    if (D_0015B6E8 < 0) {
        D_0015B6E8 = 0;
    }
}
