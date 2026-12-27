/* RAC5 role
 * Symbol: func_0BFAE0
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0BCE20 starts the timer in D_00245224. DrawTargetGauge uses D_00245228
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C0798
 */
extern int D_00245224;
extern int D_00245228;

void func_0BFAE0(void)
{
    int *v;
    int value;

    if (D_00245224 != 0) {
        D_00245224--;
    }
    v = &D_00245228;
    if (D_00245224 == 0) {
        value = D_00245228 - 6;
    } else {
        value = D_00245228 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_00245228 > hi) {
            D_00245228 = hi;
        }
    }
    if (D_00245228 < 0) {
        D_00245228 = 0;
    }
}
