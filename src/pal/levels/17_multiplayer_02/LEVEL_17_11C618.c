/* RAC5 role
 * Symbol: func_11C618
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0A00F8 starts the timer in D_001ABB48. DrawTargetGauge uses D_001ABB44
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x11D850
 */
extern int D_001ABB48;
extern int D_001ABB44;

void func_11C618(void)
{
    int *v;
    int value;

    if (D_001ABB48 != 0) {
        D_001ABB48--;
    }
    v = &D_001ABB44;
    if (D_001ABB48 == 0) {
        value = D_001ABB44 - 6;
    } else {
        value = D_001ABB44 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_001ABB44 > hi) {
            D_001ABB44 = hi;
        }
    }
    if (D_001ABB44 < 0) {
        D_001ABB44 = 0;
    }
}
