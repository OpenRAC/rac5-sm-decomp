/* RAC5 role
 * Symbol: func_11BC90
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_09FC10 starts the timer in D_001B99D0. DrawTargetGauge uses D_001B99CC
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11CEC8
 */
extern int D_001B99D0;
extern int D_001B99CC;

void func_11BC90(void)
{
    int *v;
    int value;

    if (D_001B99D0 != 0) {
        D_001B99D0--;
    }
    v = &D_001B99CC;
    if (D_001B99D0 == 0) {
        value = D_001B99CC - 6;
    } else {
        value = D_001B99CC + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001B99CC > hi) {
            D_001B99CC = hi;
        }
    }
    if (D_001B99CC < 0) {
        D_001B99CC = 0;
    }
}
