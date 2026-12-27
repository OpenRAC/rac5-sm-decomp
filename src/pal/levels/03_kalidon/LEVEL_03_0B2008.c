/* RAC5 role
 * Symbol: func_0B2008
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B2080 starts the timer in D_00214834. DrawTargetGauge uses D_00214850
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B2CA8
 */
extern int D_00214834;
extern int D_00214850;

void func_0B2008(void)
{
    int *v;
    int value;

    if (D_00214834 != 0) {
        D_00214834--;
    }
    v = &D_00214850;
    if (D_00214834 == 0) {
        value = D_00214850 - 6;
    } else {
        value = D_00214850 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00214850 > hi) {
            D_00214850 = hi;
        }
    }
    if (D_00214850 < 0) {
        D_00214850 = 0;
    }
}
