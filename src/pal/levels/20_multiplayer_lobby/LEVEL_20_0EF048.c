/* RAC5 role
 * Symbol: func_0EF048
 * Name: FadeTargetGauge
 * Kind: descriptive
 * Subsystem: HUD
 * Confidence: high
 * Behavior: Decrement the gauge timer if active and adjust opacity by six toward 255
 *   while time remains or toward zero once it expires.
 * Evidence: func_08B2F8 starts the timer in D_0011ABF0. DrawTargetGauge uses D_0011ABEC
 *   for the bar and label.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F0220
 */
extern int D_0011ABF0;
extern int D_0011ABEC;

void func_0EF048(void)
{
    int *v;
    int value;

    if (D_0011ABF0 != 0) {
        D_0011ABF0--;
    }
    v = &D_0011ABEC;
    if (D_0011ABF0 == 0) {
        value = D_0011ABEC - 6;
    } else {
        value = D_0011ABEC + 6;
    }
    *v = value;
    {
        int hi = 0xFF;
        if (D_0011ABEC > hi) {
            D_0011ABEC = hi;
        }
    }
    if (D_0011ABEC < 0) {
        D_0011ABEC = 0;
    }
}
