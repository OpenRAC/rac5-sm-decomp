/* RAC5 role
 * Symbol: func_0D08E0
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001D72D4, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019D60.
 * Evidence: func_019D60 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D08E0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D08E0 */
extern unsigned int D_001D72D4;
extern void func_019D60(void);
void func_0D08E0(unsigned int level) { if (D_001D72D4 == 0 && level != 0) func_019D60(); D_001D72D4 = level < 2 ? 2 : level; }
