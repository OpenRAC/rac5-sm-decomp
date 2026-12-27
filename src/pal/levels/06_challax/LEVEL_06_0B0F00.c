/* RAC5 role
 * Symbol: func_0B0F00
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ACA68 starts the timer in D_001EB5FC. DrawTargetGauge uses D_001EB608
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0B1BA8
 */
extern int D_001EB5FC;
extern int D_001EB608;

void func_0B0F00(void)
{
    int *v;
    int value;

    if (D_001EB5FC != 0) {
        D_001EB5FC--;
    }
    v = &D_001EB608;
    if (D_001EB5FC == 0) {
        value = D_001EB608 - 6;
    } else {
        value = D_001EB608 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001EB608 > hi) {
            D_001EB608 = hi;
        }
    }
    if (D_001EB608 < 0) {
        D_001EB608 = 0;
    }
}
