/* RAC5 role
 * Symbol: func_0F7300
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_08B2F8 starts the timer in D_0011FB50. DrawTargetGauge uses D_0011FB4C
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F84E0
 */
extern int D_0011FB50;
extern int D_0011FB4C;

void func_0F7300(void)
{
    int *v;
    int value;

    if (D_0011FB50 != 0) {
        D_0011FB50--;
    }
    v = &D_0011FB4C;
    if (D_0011FB50 == 0) {
        value = D_0011FB4C - 6;
    } else {
        value = D_0011FB4C + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0011FB4C > hi) {
            D_0011FB4C = hi;
        }
    }
    if (D_0011FB4C < 0) {
        D_0011FB4C = 0;
    }
}
