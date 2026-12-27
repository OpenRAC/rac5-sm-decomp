/* RAC5 role
 * Symbol: func_0B07E0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B0858 starts the timer in D_001EB534. DrawTargetGauge uses D_001EB550
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B1470
 */
extern int D_001EB534;
extern int D_001EB550;

void func_0B07E0(void)
{
    int *v;
    int value;

    if (D_001EB534 != 0) {
        D_001EB534--;
    }
    v = &D_001EB550;
    if (D_001EB534 == 0) {
        value = D_001EB550 - 6;
    } else {
        value = D_001EB550 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EB550 > hi) {
            D_001EB550 = hi;
        }
    }
    if (D_001EB550 < 0) {
        D_001EB550 = 0;
    }
}
