/* RAC5 role
 * Symbol: func_0B78B0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B33B0 starts the timer in D_002056FC. DrawTargetGauge uses D_00205708
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B8568
 */
extern int D_002056FC;
extern int D_00205708;

void func_0B78B0(void)
{
    int *v;
    int value;

    if (D_002056FC != 0) {
        D_002056FC--;
    }
    v = &D_00205708;
    if (D_002056FC == 0) {
        value = D_00205708 - 6;
    } else {
        value = D_00205708 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00205708 > hi) {
            D_00205708 = hi;
        }
    }
    if (D_00205708 < 0) {
        D_00205708 = 0;
    }
}
