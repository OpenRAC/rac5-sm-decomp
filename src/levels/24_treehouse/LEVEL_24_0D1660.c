/* RAC5 role
 * Symbol: func_0D1660
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_001D739C is 0. Otherwise stores a
 *   requested level in the global D_001D73AC, at least 2, and first restarts
 *   the idle timer with func_019D60 when the global was 0 and the level is not
 *   0.
 * Evidence: func_019D60 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D1660; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D1660 */
extern int D_001D739C;
extern unsigned int D_001D73AC;

void func_019D60(void);

void func_0D1660(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_001D739C == 0) {
        return;
    }
    if (D_001D73AC == 0) {
        if (a0 != 0) {
            func_019D60();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_001D73AC = v;
}
