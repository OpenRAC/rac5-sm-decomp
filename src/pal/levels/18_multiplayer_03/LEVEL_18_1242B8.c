/* RAC5 role
 * Symbol: func_1242B8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_09FC10 starts the timer in D_001BE930. DrawTargetGauge uses D_001BE92C
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x1254F8
 */
extern int D_001BE930;
extern int D_001BE92C;

void func_1242B8(void)
{
    int *v;
    int value;

    if (D_001BE930 != 0) {
        D_001BE930--;
    }
    v = &D_001BE92C;
    if (D_001BE930 == 0) {
        value = D_001BE92C - 6;
    } else {
        value = D_001BE92C + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001BE92C > hi) {
            D_001BE92C = hi;
        }
    }
    if (D_001BE92C < 0) {
        D_001BE92C = 0;
    }
}
