/* RAC5 role
 * Symbol: func_11C7D8
 * Name: UpdateFadingGauges
 * Kind: descriptive
 * Subsystem: HUD / Gauges
 * Confidence: medium
 * Behavior: Advances two gauges. While the timer of a gauge runs, its level
 *   moves up or down by an amount proportional to a global time value divided
 *   by the period of the gauge, turns around at 0xCC and 0x22, and is copied
 *   to the shown value. When the timer is zero the shown value drops by 8 per
 *   call down to 0.
 * Evidence: The arrays are D_001ABB88 (timers), D_001ABB60 (levels),
 *   D_001ABB68 (direction flags), D_001ABB70 (periods) and D_001ABB58 (shown
 *   values), with D_001ABB78 as the time value. The two limits look like
 *   opacity values; what the gauges display is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x11C7D8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x11C7D8 */
extern int D_001ABB58[2];
extern int D_001ABB60[2];
extern unsigned char D_001ABB68[2];
extern float D_001ABB70[2];
extern float D_001ABB78;
extern int D_001ABB88[2];

static __inline__ int isLess(const int *a, const int *b)
{
    return *a < *b;
}

void func_11C7D8(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001ABB88[i] != 0) {
            D_001ABB88[i]--;
            if (D_001ABB68[i] != 0) {
                D_001ABB60[i] += (int)(D_001ABB78 / D_001ABB70[i] * 8.0f);
                if (D_001ABB60[i] > 0xCC) {
                    D_001ABB68[i] = 0;
                    D_001ABB60[i] = 0xCC;
                }
            } else {
                D_001ABB60[i] -= (int)(D_001ABB78 / D_001ABB70[i] * 8.0f);
                if (D_001ABB60[i] < 0x22) {
                    D_001ABB68[i] = 1;
                    D_001ABB60[i] = 0x22;
                }
            }
            D_001ABB58[i] = D_001ABB60[i];
        } else {
            int lo = 0;

            D_001ABB58[i] -= 8;
            if (isLess(&D_001ABB58[i], &lo)) {
                D_001ABB58[i] = 0;
            }
        }
    }
}
