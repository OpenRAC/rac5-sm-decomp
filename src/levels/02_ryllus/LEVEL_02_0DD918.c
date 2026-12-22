/* RAC5 role
 * Symbol: func_0DD918
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0021B614, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01C0D0.
 * Evidence: func_01C0D0 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DD918; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DD918 */
extern unsigned int D_0021B614;
extern void func_01C0D0(void);
void func_0DD918(unsigned int level) { if (D_0021B614 == 0 && level != 0) func_01C0D0(); D_0021B614 = level < 2 ? 2 : level; }
