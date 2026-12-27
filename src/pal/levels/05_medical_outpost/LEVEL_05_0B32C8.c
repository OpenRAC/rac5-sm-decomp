/* RAC5 role
 * Symbol: func_0B32C8
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B0858 starts the timer in D_001EB6E4. DrawTargetGauge uses D_001EB6E8
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0B3F70
 */
extern int D_001EB6E4;
extern int D_001EB6E8;

void func_0B32C8(void)
{
    int *v;
    int value;

    if (D_001EB6E4 != 0) {
        D_001EB6E4--;
    }
    v = &D_001EB6E8;
    if (D_001EB6E4 == 0) {
        value = D_001EB6E8 - 6;
    } else {
        value = D_001EB6E8 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EB6E8 > hi) {
            D_001EB6E8 = hi;
        }
    }
    if (D_001EB6E8 < 0) {
        D_001EB6E8 = 0;
    }
}
