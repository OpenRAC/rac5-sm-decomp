/* RAC5 role
 * Symbol: func_0E2CC8
 * Name: RequestEnabledPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Does nothing while the flag D_0024F5DC is 0. Otherwise stores a
 *   requested level in the global D_0024F5EC, at least 2, and first restarts
 *   the idle timer with func_01C0E8 when the global was 0 and the level is not
 *   0.
 * Evidence: func_01C0E8 sets the counter of idle frames. A neighbour
 *   function does the same for another global without a flag. What the levels
 *   stand for is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E2CC8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E2CC8 */
extern int D_0024F5DC;
extern unsigned int D_0024F5EC;

void func_01C0E8(void);

void func_0E2CC8(unsigned int a0)
{
    unsigned int one;
    unsigned int v;

    if (D_0024F5DC == 0) {
        return;
    }
    if (D_0024F5EC == 0) {
        if (a0 != 0) {
            func_01C0E8();
        }
    }
    one = 1;
    v = 2;
    if (one < a0) {
        v = a0;
    }
    D_0024F5EC = v;
}
