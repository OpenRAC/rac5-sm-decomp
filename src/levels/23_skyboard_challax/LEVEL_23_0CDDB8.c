/* RAC5 role
 * Symbol: func_0CDDB8
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001D9A54, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01A280.
 * Evidence: func_01A280 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CDDB8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CDDB8 */
extern unsigned int D_001D9A54;
extern void func_01A280(void);
void func_0CDDB8(unsigned int level) { if (D_001D9A54 == 0 && level != 0) func_01A280(); D_001D9A54 = level < 2 ? 2 : level; }
