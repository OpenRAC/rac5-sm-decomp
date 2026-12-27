/* RAC5 role
 * Symbol: func_08FD68
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_08B2F8 starts the timer in D_0010CE5C. DrawTargetGauge uses D_0010CE68
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x090948
 */
extern int D_0010CE5C;
extern int D_0010CE68;

void func_08FD68(void)
{
    int *v;
    int value;

    if (D_0010CE5C != 0) {
        D_0010CE5C--;
    }
    v = &D_0010CE68;
    if (D_0010CE5C == 0) {
        value = D_0010CE68 - 6;
    } else {
        value = D_0010CE68 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0010CE68 > hi) {
            D_0010CE68 = hi;
        }
    }
    if (D_0010CE68 < 0) {
        D_0010CE68 = 0;
    }
}
