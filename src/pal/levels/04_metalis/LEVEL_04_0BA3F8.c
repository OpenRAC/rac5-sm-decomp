/* RAC5 role
 * Symbol: func_0BA3F8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B7738 starts the timer in D_00215824. DrawTargetGauge uses D_00215828
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BB0B0
 */
extern int D_00215824;
extern int D_00215828;

void func_0BA3F8(void)
{
    int *v;
    int value;

    if (D_00215824 != 0) {
        D_00215824--;
    }
    v = &D_00215828;
    if (D_00215824 == 0) {
        value = D_00215828 - 6;
    } else {
        value = D_00215828 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00215828 > hi) {
            D_00215828 = hi;
        }
    }
    if (D_00215828 < 0) {
        D_00215828 = 0;
    }
}
