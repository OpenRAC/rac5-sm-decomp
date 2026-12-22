/* RAC5 role
 * Symbol: func_0CEB28
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_001D9B1C is 0. Otherwise stores a
 *   requested level in the global D_001D9B2C, at least 2, and first restarts
 *   the idle timer with func_01A280 when the global was 0 and the level is not
 *   0.
 * Evidence: func_01A280 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CEB28; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CEB28 */
extern int D_001D9B1C;
extern unsigned int D_001D9B2C;

void func_01A280(void);

void func_0CEB28(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_001D9B1C == 0) {
        return;
    }
    if (D_001D9B2C == 0) {
        if (a0 != 0) {
            func_01A280();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_001D9B2C = v;
}
