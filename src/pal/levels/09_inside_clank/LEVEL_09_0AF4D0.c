/* RAC5 role
 * Symbol: func_0AF4D0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0AF548 starts the timer in D_001E5FB4. DrawTargetGauge uses D_001E5FD0
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0B0170
 */
extern int D_001E5FB4;
extern int D_001E5FD0;

void func_0AF4D0(void)
{
    int *v;
    int value;

    if (D_001E5FB4 != 0) {
        D_001E5FB4--;
    }
    v = &D_001E5FD0;
    if (D_001E5FB4 == 0) {
        value = D_001E5FD0 - 6;
    } else {
        value = D_001E5FD0 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001E5FD0 > hi) {
            D_001E5FD0 = hi;
        }
    }
    if (D_001E5FD0 < 0) {
        D_001E5FD0 = 0;
    }
}
