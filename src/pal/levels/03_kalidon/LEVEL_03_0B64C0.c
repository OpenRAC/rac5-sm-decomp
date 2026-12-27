/* RAC5 role
 * Symbol: func_0B64C0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B2080 starts the timer in D_00214D7C. DrawTargetGauge uses D_00214D88
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0B7178
 */
extern int D_00214D7C;
extern int D_00214D88;

void func_0B64C0(void)
{
    int *v;
    int value;

    if (D_00214D7C != 0) {
        D_00214D7C--;
    }
    v = &D_00214D88;
    if (D_00214D7C == 0) {
        value = D_00214D88 - 6;
    } else {
        value = D_00214D88 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00214D88 > hi) {
            D_00214D88 = hi;
        }
    }
    if (D_00214D88 < 0) {
        D_00214D88 = 0;
    }
}
