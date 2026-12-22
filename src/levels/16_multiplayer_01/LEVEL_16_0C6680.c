/* RAC5 role
 * Symbol: func_0C6680
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001B4504, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019DE0.
 * Evidence: func_019DE0 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C6680; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C6680 */
extern unsigned int D_001B4504;
extern void func_019DE0(void);
void func_0C6680(unsigned int level) { if (D_001B4504 == 0 && level != 0) func_019DE0(); D_001B4504 = level < 2 ? 2 : level; }
