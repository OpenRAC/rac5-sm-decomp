/* RAC5 role
 * Symbol: func_0BCFE8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B8BA8 starts the timer in D_002116BC. DrawTargetGauge uses D_002116C8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0BDCA0
 */
extern int D_002116BC;
extern int D_002116C8;

void func_0BCFE8(void)
{
    int *v;
    int value;

    if (D_002116BC != 0) {
        D_002116BC--;
    }
    v = &D_002116C8;
    if (D_002116BC == 0) {
        value = D_002116C8 - 6;
    } else {
        value = D_002116C8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_002116C8 > hi) {
            D_002116C8 = hi;
        }
    }
    if (D_002116C8 < 0) {
        D_002116C8 = 0;
    }
}
