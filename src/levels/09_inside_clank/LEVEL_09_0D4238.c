/* RAC5 role
 * Symbol: func_0D4238
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001F0454, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01AB60.
 * Evidence: func_01AB60 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D4238; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D4238 */
extern unsigned int D_001F0454;
extern void func_01AB60(void);
void func_0D4238(unsigned int level) { if (D_001F0454 == 0 && level != 0) func_01AB60(); D_001F0454 = level < 2 ? 2 : level; }
