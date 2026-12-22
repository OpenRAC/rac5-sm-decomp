/* RAC5 role
 * Symbol: func_015B00
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_00030354 is 0. Otherwise stores a
 *   requested level in the global D_00030364, at least 2, and first restarts
 *   the idle timer with func_002250 when the global was 0 and the level is not
 *   0.
 * Evidence: func_002250 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x015B00; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x015B00 */
extern int D_00030354;
extern unsigned int D_00030364;

void func_002250(void);

void func_015B00(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_00030354 == 0) {
        return;
    }
    if (D_00030364 == 0) {
        if (a0 != 0) {
            func_002250();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_00030364 = v;
}
