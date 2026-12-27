/* RAC5 role
 * Symbol: func_0B4C80
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B0858 starts the timer in D_001EBA7C. DrawTargetGauge uses D_001EBA88
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B5928
 */
extern int D_001EBA7C;
extern int D_001EBA88;

void func_0B4C80(void)
{
    int *v;
    int value;

    if (D_001EBA7C != 0) {
        D_001EBA7C--;
    }
    v = &D_001EBA88;
    if (D_001EBA7C == 0) {
        value = D_001EBA88 - 6;
    } else {
        value = D_001EBA88 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EBA88 > hi) {
            D_001EBA88 = hi;
        }
    }
    if (D_001EBA88 < 0) {
        D_001EBA88 = 0;
    }
}
