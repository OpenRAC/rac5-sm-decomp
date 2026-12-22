/* RAC5 role
 * Symbol: func_11D7D0
 * Name: UpdateFadingGauges
 * Kind: descriptive
 * Subsystem: HUD / Gauges
 * Confidence: medium
 * Behavior: Advances two gauges. While the timer of a gauge runs, its level
 *   moves up or down by an amount proportional to a global time value divided
 *   by the period of the gauge, turns around at 0xCC and 0x22, and is copied
 *   to the shown value. When the timer is zero the shown value drops by 8 per
 *   call down to 0.
 * Evidence: The arrays are D_001B9708 (timers), D_001B96E0 (levels),
 *   D_001B96E8 (direction flags), D_001B96F0 (periods) and D_001B96D8 (shown
 *   values), with D_001B96F8 as the time value. The two limits look like
 *   opacity values; what the gauges display is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x11D7D0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x11D7D0 */
extern int D_001B96D8[2];
extern int D_001B96E0[2];
extern unsigned char D_001B96E8[2];
extern float D_001B96F0[2];
extern float D_001B96F8;
extern int D_001B9708[2];

static __inline__ int isLess(const int *a, const int *b)
{
    return *a < *b;
}

void func_11D7D0(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001B9708[i] != 0) {
            D_001B9708[i]--;
            if (D_001B96E8[i] != 0) {
                D_001B96E0[i] += (int)(D_001B96F8 / D_001B96F0[i] * 8.0f);
                if (D_001B96E0[i] > 0xCC) {
                    D_001B96E8[i] = 0;
                    D_001B96E0[i] = 0xCC;
                }
            } else {
                D_001B96E0[i] -= (int)(D_001B96F8 / D_001B96F0[i] * 8.0f);
                if (D_001B96E0[i] < 0x22) {
                    D_001B96E8[i] = 1;
                    D_001B96E0[i] = 0x22;
                }
            }
            D_001B96D8[i] = D_001B96E0[i];
        } else {
            int lo = 0;

            D_001B96D8[i] -= 8;
            if (isLess(&D_001B96D8[i], &lo)) {
                D_001B96D8[i] = 0;
            }
        }
    }
}
