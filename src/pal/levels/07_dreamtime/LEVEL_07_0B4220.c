/* RAC5 role
 * Symbol: func_0B4220
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_0B4298 starts the timer in D_002104B4. DrawTargetGauge uses D_002104D0
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0B4EC0
 */
extern int D_002104B4;
extern int D_002104D0;

void func_0B4220(void)
{
    int *v;
    int value;

    if (D_002104B4 != 0) {
        D_002104B4--;
    }
    v = &D_002104D0;
    if (D_002104B4 == 0) {
        value = D_002104D0 - 6;
    } else {
        value = D_002104D0 + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_002104D0 > hi) {
            D_002104D0 = hi;
        }
    }
    if (D_002104D0 < 0) {
        D_002104D0 = 0;
    }
}
