/* RAC5 role
 * Symbol: func_0ABA98
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0ABB10 starts the timer in D_001CCE34. DrawTargetGauge uses D_001CCE50
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0AC6D8
 */
extern int D_001CCE34;
extern int D_001CCE50;

void func_0ABA98(void)
{
    int *v;
    int value;

    if (D_001CCE34 != 0) {
        D_001CCE34--;
    }
    v = &D_001CCE50;
    if (D_001CCE34 == 0) {
        value = D_001CCE50 - 6;
    } else {
        value = D_001CCE50 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001CCE50 > hi) {
            D_001CCE50 = hi;
        }
    }
    if (D_001CCE50 < 0) {
        D_001CCE50 = 0;
    }
}
