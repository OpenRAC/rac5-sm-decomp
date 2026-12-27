/* RAC5 role
 * Symbol: func_0A0080
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A00F8 starts the timer in D_0019D7F4. DrawTargetGauge uses D_0019D810
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A0CD0
 */
extern int D_0019D7F4;
extern int D_0019D810;

void func_0A0080(void)
{
    int *v;
    int value;

    if (D_0019D7F4 != 0) {
        D_0019D7F4--;
    }
    v = &D_0019D810;
    if (D_0019D7F4 == 0) {
        value = D_0019D810 - 6;
    } else {
        value = D_0019D810 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0019D810 > hi) {
            D_0019D810 = hi;
        }
    }
    if (D_0019D810 < 0) {
        D_0019D810 = 0;
    }
}
