/* RAC5 role
 * Symbol: func_11CE60
 * Name: UpdateFadingGauges
 * Kind: descriptive
 * Subsystem: HUD / Gauges
 * Confidence: medium
 * Behavior: Advances two gauges. While the timer of a gauge runs, its level
 *   moves up or down by an amount proportional to a global time value divided
 *   by the period of the gauge, turns around at 0xCC and 0x22, and is copied
 *   to the shown value. When the timer is zero the shown value drops by 8 per
 *   call down to 0.
 * Evidence: The arrays are D_001B8590 (timers), D_001B8568 (levels),
 *   D_001B8570 (direction flags), D_001B8578 (periods) and D_001B8560 (shown
 *   values), with D_001B8580 as the time value. The two limits look like
 *   opacity values; what the gauges display is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x11CE60; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x11CE60 */
extern int D_001B8560[2];
extern int D_001B8568[2];
extern unsigned char D_001B8570[2];
extern float D_001B8578[2];
extern float D_001B8580;
extern int D_001B8590[2];

static __inline__ int isLess(const int *a, const int *b)
{
    return *a < *b;
}

void func_11CE60(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001B8590[i] != 0) {
            D_001B8590[i]--;
            if (D_001B8570[i] != 0) {
                D_001B8568[i] += (int)(D_001B8580 / D_001B8578[i] * 8.0f);
                if (D_001B8568[i] > 0xCC) {
                    D_001B8570[i] = 0;
                    D_001B8568[i] = 0xCC;
                }
            } else {
                D_001B8568[i] -= (int)(D_001B8580 / D_001B8578[i] * 8.0f);
                if (D_001B8568[i] < 0x22) {
                    D_001B8570[i] = 1;
                    D_001B8568[i] = 0x22;
                }
            }
            D_001B8560[i] = D_001B8568[i];
        } else {
            int lo = 0;

            D_001B8560[i] -= 8;
            if (isLess(&D_001B8560[i], &lo)) {
                D_001B8560[i] = 0;
            }
        }
    }
}
