/* RAC5 role
 * Symbol: func_0C15C8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0BCE20 starts the timer in D_002455BC. DrawTargetGauge uses D_002455C8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0C2280
 */
extern int D_002455BC;
extern int D_002455C8;

void func_0C15C8(void)
{
    int *v;
    int value;

    if (D_002455BC != 0) {
        D_002455BC--;
    }
    v = &D_002455C8;
    if (D_002455BC == 0) {
        value = D_002455C8 - 6;
    } else {
        value = D_002455C8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_002455C8 > hi) {
            D_002455C8 = hi;
        }
    }
    if (D_002455C8 < 0) {
        D_002455C8 = 0;
    }
}
