/* RAC5 role
 * Symbol: func_0D8FE8
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0021A954, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01BE30.
 * Evidence: func_01BE30 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D8FE8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D8FE8 */
extern unsigned int D_0021A954;
extern void func_01BE30(void);
void func_0D8FE8(unsigned int level) { if (D_0021A954 == 0 && level != 0) func_01BE30(); D_0021A954 = level < 2 ? 2 : level; }
