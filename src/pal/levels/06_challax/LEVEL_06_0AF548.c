/* RAC5 role
 * Symbol: func_0AF548
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ACA68 starts the timer in D_001EB264. DrawTargetGauge uses D_001EB268
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B01F0
 */
extern int D_001EB264;
extern int D_001EB268;

void func_0AF548(void)
{
    int *v;
    int value;

    if (D_001EB264 != 0) {
        D_001EB264--;
    }
    v = &D_001EB268;
    if (D_001EB264 == 0) {
        value = D_001EB268 - 6;
    } else {
        value = D_001EB268 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EB268 > hi) {
            D_001EB268 = hi;
        }
    }
    if (D_001EB268 < 0) {
        D_001EB268 = 0;
    }
}
