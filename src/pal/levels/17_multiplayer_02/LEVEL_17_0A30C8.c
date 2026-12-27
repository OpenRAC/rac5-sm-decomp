/* RAC5 role
 * Symbol: func_0A30C8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A00F8 starts the timer in D_0019D9E4. DrawTargetGauge uses D_0019D9E8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A3D18
 */
extern int D_0019D9E4;
extern int D_0019D9E8;

void func_0A30C8(void)
{
    int *v;
    int value;

    if (D_0019D9E4 != 0) {
        D_0019D9E4--;
    }
    v = &D_0019D9E8;
    if (D_0019D9E4 == 0) {
        value = D_0019D9E8 - 6;
    } else {
        value = D_0019D9E8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0019D9E8 > hi) {
            D_0019D9E8 = hi;
        }
    }
    if (D_0019D9E8 < 0) {
        D_0019D9E8 = 0;
    }
}
