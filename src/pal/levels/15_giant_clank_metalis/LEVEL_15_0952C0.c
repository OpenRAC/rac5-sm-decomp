/* RAC5 role
 * Symbol: func_0952C0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_092B60 starts the timer in D_00150FE4. DrawTargetGauge uses D_00150FE8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x095EC8
 */
extern int D_00150FE4;
extern int D_00150FE8;

void func_0952C0(void)
{
    int *v;
    int value;

    if (D_00150FE4 != 0) {
        D_00150FE4--;
    }
    v = &D_00150FE8;
    if (D_00150FE4 == 0) {
        value = D_00150FE8 - 6;
    } else {
        value = D_00150FE8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00150FE8 > hi) {
            D_00150FE8 = hi;
        }
    }
    if (D_00150FE8 < 0) {
        D_00150FE8 = 0;
    }
}
