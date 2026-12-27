/* RAC5 role
 * Symbol: func_0A4C28
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A0918 starts the timer in D_0015BA7C. DrawTargetGauge uses D_0015BA88
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0A5870
 */
extern int D_0015BA7C;
extern int D_0015BA88;

void func_0A4C28(void)
{
    int *v;
    int value;

    if (D_0015BA7C != 0) {
        D_0015BA7C--;
    }
    v = &D_0015BA88;
    if (D_0015BA7C == 0) {
        value = D_0015BA88 - 6;
    } else {
        value = D_0015BA88 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0015BA88 > hi) {
            D_0015BA88 = hi;
        }
    }
    if (D_0015BA88 < 0) {
        D_0015BA88 = 0;
    }
}
