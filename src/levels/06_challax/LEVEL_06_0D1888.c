/* RAC5 role
 * Symbol: func_0D1888
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001F5554, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019F70.
 * Evidence: func_019F70 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0D1888; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0D1888 */
extern unsigned int D_001F5554;
extern void func_019F70(void);
void func_0D1888(unsigned int level) { if (D_001F5554 == 0 && level != 0) func_019F70(); D_001F5554 = level < 2 ? 2 : level; }
