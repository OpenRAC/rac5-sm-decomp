/* RAC5 role
 * Symbol: func_092AE8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_092B60 starts the timer in D_00150E34. DrawTargetGauge uses D_00150E50
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0936F0
 */
extern int D_00150E34;
extern int D_00150E50;

void func_092AE8(void)
{
    int *v;
    int value;

    if (D_00150E34 != 0) {
        D_00150E34--;
    }
    v = &D_00150E50;
    if (D_00150E34 == 0) {
        value = D_00150E50 - 6;
    } else {
        value = D_00150E50 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00150E50 > hi) {
            D_00150E50 = hi;
        }
    }
    if (D_00150E50 < 0) {
        D_00150E50 = 0;
    }
}
