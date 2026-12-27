/* RAC5 role
 * Symbol: func_0BBEE0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B7738 starts the timer in D_00215BBC. DrawTargetGauge uses D_00215BC8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0BCB98
 */
extern int D_00215BBC;
extern int D_00215BC8;

void func_0BBEE0(void)
{
    int *v;
    int value;

    if (D_00215BBC != 0) {
        D_00215BBC--;
    }
    v = &D_00215BC8;
    if (D_00215BBC == 0) {
        value = D_00215BC8 - 6;
    } else {
        value = D_00215BC8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00215BC8 > hi) {
            D_00215BC8 = hi;
        }
    }
    if (D_00215BC8 < 0) {
        D_00215BC8 = 0;
    }
}
