/* RAC5 role
 * Symbol: func_125B68
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0490 starts the timer in D_001BE628. DrawTargetGauge uses D_001BE624
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x126DA8
 */
extern int D_001BE628;
extern int D_001BE624;

void func_125B68(void)
{
    int *v;
    int value;

    if (D_001BE628 != 0) {
        D_001BE628--;
    }
    v = &D_001BE624;
    if (D_001BE628 == 0) {
        value = D_001BE624 - 6;
    } else {
        value = D_001BE624 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001BE624 > hi) {
            D_001BE624 = hi;
        }
    }
    if (D_001BE624 < 0) {
        D_001BE624 = 0;
    }
}
