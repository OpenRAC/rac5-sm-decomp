/* RAC5 role
 * Symbol: func_0B8B30
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B8BA8 starts the timer in D_00211174. DrawTargetGauge uses D_00211190
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0B97D0
 */
extern int D_00211174;
extern int D_00211190;

void func_0B8B30(void)
{
    int *v;
    int value;

    if (D_00211174 != 0) {
        D_00211174--;
    }
    v = &D_00211190;
    if (D_00211174 == 0) {
        value = D_00211190 - 6;
    } else {
        value = D_00211190 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00211190 > hi) {
            D_00211190 = hi;
        }
    }
    if (D_00211190 < 0) {
        D_00211190 = 0;
    }
}
