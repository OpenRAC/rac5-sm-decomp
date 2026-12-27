/* RAC5 role
 * Symbol: func_11D610
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0490 starts the timer in D_001B96C8. DrawTargetGauge uses D_001B96C4
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11E848
 */
extern int D_001B96C8;
extern int D_001B96C4;

void func_11D610(void)
{
    int *v;
    int value;

    if (D_001B96C8 != 0) {
        D_001B96C8--;
    }
    v = &D_001B96C4;
    if (D_001B96C8 == 0) {
        value = D_001B96C4 - 6;
    } else {
        value = D_001B96C4 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001B96C4 > hi) {
            D_001B96C4 = hi;
        }
    }
    if (D_001B96C4 < 0) {
        D_001B96C4 = 0;
    }
}
