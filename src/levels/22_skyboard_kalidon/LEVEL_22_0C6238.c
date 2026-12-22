/* RAC5 role
 * Symbol: func_0C6238
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_00165A9C is 0. Otherwise stores a
 *   requested level in the global D_00165AAC, at least 2, and first restarts
 *   the idle timer with func_017D88 when the global was 0 and the level is not
 *   0.
 * Evidence: func_017D88 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C6238; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C6238 */
extern int D_00165A9C;
extern unsigned int D_00165AAC;

void func_017D88(void);

void func_0C6238(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_00165A9C == 0) {
        return;
    }
    if (D_00165AAC == 0) {
        if (a0 != 0) {
            func_017D88();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_00165AAC = v;
}
