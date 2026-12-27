/* RAC5 role
 * Symbol: func_0B76C0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B7738 starts the timer in D_00215674. DrawTargetGauge uses D_00215690
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0B8360
 */
extern int D_00215674;
extern int D_00215690;

void func_0B76C0(void)
{
    int *v;
    int value;

    if (D_00215674 != 0) {
        D_00215674--;
    }
    v = &D_00215690;
    if (D_00215674 == 0) {
        value = D_00215690 - 6;
    } else {
        value = D_00215690 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00215690 > hi) {
            D_00215690 = hi;
        }
    }
    if (D_00215690 < 0) {
        D_00215690 = 0;
    }
}
