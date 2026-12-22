/* RAC5 role
 * Symbol: func_0D62A0
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_001F5A9C is 0. Otherwise stores a
 *   requested level in the global D_001F5AAC, at least 2, and first restarts
 *   the idle timer with func_01AD08 when the global was 0 and the level is not
 *   0.
 * Evidence: func_01AD08 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D62A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D62A0 */
extern int D_001F5A9C;
extern unsigned int D_001F5AAC;

void func_01AD08(void);

void func_0D62A0(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_001F5A9C == 0) {
        return;
    }
    if (D_001F5AAC == 0) {
        if (a0 != 0) {
            func_01AD08();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_001F5AAC = v;
}
