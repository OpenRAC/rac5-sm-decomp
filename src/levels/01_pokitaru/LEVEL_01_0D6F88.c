/* RAC5 role
 * Symbol: func_0D6F88
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_00206654, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01B770.
 * Evidence: func_01B770 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D6F88; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D6F88 */
extern unsigned int D_00206654;
extern void func_01B770(void);
void func_0D6F88(unsigned int level) { if (D_00206654 == 0 && level != 0) func_01B770(); D_00206654 = level < 2 ? 2 : level; }
