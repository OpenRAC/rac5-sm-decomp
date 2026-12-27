/* RAC5 role
 * Symbol: func_0BCDA8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0BCE20 starts the timer in D_00245074. DrawTargetGauge uses D_00245090
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0BDA48
 */
extern int D_00245074;
extern int D_00245090;

void func_0BCDA8(void)
{
    int *v;
    int value;

    if (D_00245074 != 0) {
        D_00245074--;
    }
    v = &D_00245090;
    if (D_00245074 == 0) {
        value = D_00245090 - 6;
    } else {
        value = D_00245090 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00245090 > hi) {
            D_00245090 = hi;
        }
    }
    if (D_00245090 < 0) {
        D_00245090 = 0;
    }
}
