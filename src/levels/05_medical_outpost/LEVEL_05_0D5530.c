/* RAC5 role
 * Symbol: func_0D5530
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001F59D4, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01AD08.
 * Evidence: func_01AD08 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0D5530; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0D5530 */
extern unsigned int D_001F59D4;
extern void func_01AD08(void);
void func_0D5530(unsigned int level) { if (D_001F59D4 == 0 && level != 0) func_01AD08(); D_001F59D4 = level < 2 ? 2 : level; }
