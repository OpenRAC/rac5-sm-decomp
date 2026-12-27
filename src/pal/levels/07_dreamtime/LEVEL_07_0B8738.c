/* RAC5 role
 * Symbol: func_0B8738
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B4298 starts the timer in D_002109FC. DrawTargetGauge uses D_00210A08
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B93F0
 */
extern int D_002109FC;
extern int D_00210A08;

void func_0B8738(void)
{
    int *v;
    int value;

    if (D_002109FC != 0) {
        D_002109FC--;
    }
    v = &D_00210A08;
    if (D_002109FC == 0) {
        value = D_00210A08 - 6;
    } else {
        value = D_00210A08 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00210A08 > hi) {
            D_00210A08 = hi;
        }
    }
    if (D_00210A08 < 0) {
        D_00210A08 = 0;
    }
}
