/* RAC5 role
 * Symbol: func_11CCA0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0C00 starts the timer in D_001B8550. DrawTargetGauge uses D_001B854C
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x11DED8
 */
extern int D_001B8550;
extern int D_001B854C;

void func_11CCA0(void)
{
    int *v;
    int value;

    if (D_001B8550 != 0) {
        D_001B8550--;
    }
    v = &D_001B854C;
    if (D_001B8550 == 0) {
        value = D_001B854C - 6;
    } else {
        value = D_001B854C + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001B854C > hi) {
            D_001B854C = hi;
        }
    }
    if (D_001B854C < 0) {
        D_001B854C = 0;
    }
}
