/* RAC5 role
 * Symbol: func_0DE688
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_0021B6DC is 0. Otherwise stores a
 *   requested level in the global D_0021B6EC, at least 2, and first restarts
 *   the idle timer with func_01C0D0 when the global was 0 and the level is not
 *   0.
 * Evidence: func_01C0D0 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DE688; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DE688 */
extern int D_0021B6DC;
extern unsigned int D_0021B6EC;

void func_01C0D0(void);

void func_0DE688(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_0021B6DC == 0) {
        return;
    }
    if (D_0021B6EC == 0) {
        if (a0 != 0) {
            func_01C0D0();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_0021B6EC = v;
}
