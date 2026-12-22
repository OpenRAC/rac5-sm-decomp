/* RAC5 role
 * Symbol: func_0EF208
 * Name: UpdateFadingGauges
 * Kind: descriptive
 * Subsystem: HUD / Gauges
 * Confidence: medium
 * Behavior: Advances two gauges. While the timer of a gauge runs, its level
 *   moves up or down by an amount proportional to a global time value divided
 *   by the period of the gauge, turns around at 0xCC and 0x22, and is copied
 *   to the shown value. When the timer is zero the shown value drops by 8 per
 *   call down to 0.
 * Evidence: The arrays are D_0011AC30 (timers), D_0011AC08 (levels),
 *   D_0011AC10 (direction flags), D_0011AC18 (periods) and D_0011AC00 (shown
 *   values), with D_0011AC20 as the time value. The two limits look like
 *   opacity values; what the gauges display is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0EF208; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0EF208 */
extern int D_0011AC00[2];
extern int D_0011AC08[2];
extern unsigned char D_0011AC10[2];
extern float D_0011AC18[2];
extern float D_0011AC20;
extern int D_0011AC30[2];

static __inline__ int isLess(const int *a, const int *b)
{
    return *a < *b;
}

void func_0EF208(void)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_0011AC30[i] != 0) {
            D_0011AC30[i]--;
            if (D_0011AC10[i] != 0) {
                D_0011AC08[i] += (int)(D_0011AC20 / D_0011AC18[i] * 8.0f);
                if (D_0011AC08[i] > 0xCC) {
                    D_0011AC10[i] = 0;
                    D_0011AC08[i] = 0xCC;
                }
            } else {
                D_0011AC08[i] -= (int)(D_0011AC20 / D_0011AC18[i] * 8.0f);
                if (D_0011AC08[i] < 0x22) {
                    D_0011AC10[i] = 1;
                    D_0011AC08[i] = 0x22;
                }
            }
            D_0011AC00[i] = D_0011AC08[i];
        } else {
            int lo = 0;

            D_0011AC00[i] -= 8;
            if (isLess(&D_0011AC00[i], &lo)) {
                D_0011AC00[i] = 0;
            }
        }
    }
}
