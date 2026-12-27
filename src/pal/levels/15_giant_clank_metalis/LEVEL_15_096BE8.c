/* RAC5 role
 * Symbol: func_096BE8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_092B60 starts the timer in D_0015137C. DrawTargetGauge uses D_00151388
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0977F0
 */
extern int D_0015137C;
extern int D_00151388;

void func_096BE8(void)
{
    int *v;
    int value;

    if (D_0015137C != 0) {
        D_0015137C--;
    }
    v = &D_00151388;
    if (D_0015137C == 0) {
        value = D_00151388 - 6;
    } else {
        value = D_00151388 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00151388 > hi) {
            D_00151388 = hi;
        }
    }
    if (D_00151388 < 0) {
        D_00151388 = 0;
    }
}
