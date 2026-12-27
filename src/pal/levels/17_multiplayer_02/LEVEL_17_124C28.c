/* RAC5 role
 * Symbol: func_124C28
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A00F8 starts the timer in D_001B0AA8. DrawTargetGauge uses D_001B0AA4
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x125E68
 */
extern int D_001B0AA8;
extern int D_001B0AA4;

void func_124C28(void)
{
    int *v;
    int value;

    if (D_001B0AA8 != 0) {
        D_001B0AA8--;
    }
    v = &D_001B0AA4;
    if (D_001B0AA8 == 0) {
        value = D_001B0AA4 - 6;
    } else {
        value = D_001B0AA4 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001B0AA4 > hi) {
            D_001B0AA4 = hi;
        }
    }
    if (D_001B0AA4 < 0) {
        D_001B0AA4 = 0;
    }
}
