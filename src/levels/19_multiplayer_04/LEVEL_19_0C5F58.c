/* RAC5 role
 * Symbol: func_0C5F58
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001B5684, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019AE0.
 * Evidence: func_019AE0 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0C5F58; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0C5F58 */
extern unsigned int D_001B5684;
extern void func_019AE0(void);
void func_0C5F58(unsigned int level) { if (D_001B5684 == 0 && level != 0) func_019AE0(); D_001B5684 = level < 2 ? 2 : level; }
