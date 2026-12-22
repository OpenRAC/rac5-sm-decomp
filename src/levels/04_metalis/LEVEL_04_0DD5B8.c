/* RAC5 role
 * Symbol: func_0DD5B8
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_0021FBDC is 0. Otherwise stores a
 *   requested level in the global D_0021FBEC, at least 2, and first restarts
 *   the idle timer with func_01B3F0 when the global was 0 and the level is not
 *   0.
 * Evidence: func_01B3F0 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DD5B8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DD5B8 */
extern int D_0021FBDC;
extern unsigned int D_0021FBEC;

void func_01B3F0(void);

void func_0DD5B8(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_0021FBDC == 0) {
        return;
    }
    if (D_0021FBEC == 0) {
        if (a0 != 0) {
            func_01B3F0();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_0021FBEC = v;
}
