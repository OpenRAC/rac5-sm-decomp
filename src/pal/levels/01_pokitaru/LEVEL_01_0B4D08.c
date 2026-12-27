/* RAC5 role
 * Symbol: func_0B4D08
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B2298 starts the timer in D_001FC364. DrawTargetGauge uses D_001FC368
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0B59C0
 */
extern int D_001FC364;
extern int D_001FC368;

void func_0B4D08(void)
{
    int *v;
    int value;

    if (D_001FC364 != 0) {
        D_001FC364--;
    }
    v = &D_001FC368;
    if (D_001FC364 == 0) {
        value = D_001FC368 - 6;
    } else {
        value = D_001FC368 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001FC368 > hi) {
            D_001FC368 = hi;
        }
    }
    if (D_001FC368 < 0) {
        D_001FC368 = 0;
    }
}
