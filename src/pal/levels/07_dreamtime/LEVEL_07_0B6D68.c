/* RAC5 role
 * Symbol: func_0B6D68
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B4298 starts the timer in D_00210664. DrawTargetGauge uses D_00210668
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B7A20
 */
extern int D_00210664;
extern int D_00210668;

void func_0B6D68(void)
{
    int *v;
    int value;

    if (D_00210664 != 0) {
        D_00210664--;
    }
    v = &D_00210668;
    if (D_00210664 == 0) {
        value = D_00210668 - 6;
    } else {
        value = D_00210668 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00210668 > hi) {
            D_00210668 = hi;
        }
    }
    if (D_00210668 < 0) {
        D_00210668 = 0;
    }
}
