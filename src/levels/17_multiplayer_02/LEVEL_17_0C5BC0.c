/* RAC5 role
 * Symbol: func_0C5BC0
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001A7B04, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019760.
 * Evidence: func_019760 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C5BC0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C5BC0 */
extern unsigned int D_001A7B04;
extern void func_019760(void);
void func_0C5BC0(unsigned int level) { if (D_001A7B04 == 0 && level != 0) func_019760(); D_001A7B04 = level < 2 ? 2 : level; }
