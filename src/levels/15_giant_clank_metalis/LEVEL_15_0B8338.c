/* RAC5 role
 * Symbol: func_0B8338
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_0015B39C is 0. Otherwise stores a
 *   requested level in the global D_0015B3AC, at least 2, and first restarts
 *   the idle timer with func_017958 when the global was 0 and the level is not
 *   0.
 * Evidence: func_017958 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B8338; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B8338 */
extern int D_0015B39C;
extern unsigned int D_0015B3AC;

void func_017958(void);

void func_0B8338(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_0015B39C == 0) {
        return;
    }
    if (D_0015B3AC == 0) {
        if (a0 != 0) {
            func_017958();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_0015B3AC = v;
}
