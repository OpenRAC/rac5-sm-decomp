/* RAC5 role
 * Symbol: func_0ABAE8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A9078 starts the timer in D_001CF764. DrawTargetGauge uses D_001CF768
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0AC730
 */
extern int D_001CF764;
extern int D_001CF768;

void func_0ABAE8(void)
{
    int *v;
    int value;

    if (D_001CF764 != 0) {
        D_001CF764--;
    }
    v = &D_001CF768;
    if (D_001CF764 == 0) {
        value = D_001CF768 - 6;
    } else {
        value = D_001CF768 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001CF768 > hi) {
            D_001CF768 = hi;
        }
    }
    if (D_001CF768 < 0) {
        D_001CF768 = 0;
    }
}
