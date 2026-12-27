/* RAC5 role
 * Symbol: func_0B5EE0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B33B0 starts the timer in D_00205364. DrawTargetGauge uses D_00205368
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0B6B98
 */
extern int D_00205364;
extern int D_00205368;

void func_0B5EE0(void)
{
    int *v;
    int value;

    if (D_00205364 != 0) {
        D_00205364--;
    }
    v = &D_00205368;
    if (D_00205364 == 0) {
        value = D_00205368 - 6;
    } else {
        value = D_00205368 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00205368 > hi) {
            D_00205368 = hi;
        }
    }
    if (D_00205368 < 0) {
        D_00205368 = 0;
    }
}
