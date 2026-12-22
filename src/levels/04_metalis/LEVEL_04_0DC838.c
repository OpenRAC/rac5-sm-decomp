/* RAC5 role
 * Symbol: func_0DC838
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0021FB14, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01B3F0.
 * Evidence: func_01B3F0 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DC838; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DC838 */
extern unsigned int D_0021FB14;
extern void func_01B3F0(void);
void func_0DC838(unsigned int level) { if (D_0021FB14 == 0 && level != 0) func_01B3F0(); D_0021FB14 = level < 2 ? 2 : level; }
