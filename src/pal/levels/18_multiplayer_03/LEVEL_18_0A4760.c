/* RAC5 role
 * Symbol: func_0A4760
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_09FC10 starts the timer in D_001ABBFC. DrawTargetGauge uses D_001ABC08
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0A53B0
 */
extern int D_001ABBFC;
extern int D_001ABC08;

void func_0A4760(void)
{
    int *v;
    int value;

    if (D_001ABBFC != 0) {
        D_001ABBFC--;
    }
    v = &D_001ABC08;
    if (D_001ABBFC == 0) {
        value = D_001ABC08 - 6;
    } else {
        value = D_001ABC08 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001ABC08 > hi) {
            D_001ABC08 = hi;
        }
    }
    if (D_001ABC08 < 0) {
        D_001ABC08 = 0;
    }
}
