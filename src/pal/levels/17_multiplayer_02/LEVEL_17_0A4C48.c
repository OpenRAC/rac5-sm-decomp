/* RAC5 role
 * Symbol: func_0A4C48
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A00F8 starts the timer in D_0019DD7C. DrawTargetGauge uses D_0019DD88
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0A5898
 */
extern int D_0019DD7C;
extern int D_0019DD88;

void func_0A4C48(void)
{
    int *v;
    int value;

    if (D_0019DD7C != 0) {
        D_0019DD7C--;
    }
    v = &D_0019DD88;
    if (D_0019DD7C == 0) {
        value = D_0019DD88 - 6;
    } else {
        value = D_0019DD88 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0019DD88 > hi) {
            D_0019DD88 = hi;
        }
    }
    if (D_0019DD88 < 0) {
        D_0019DD88 = 0;
    }
}
