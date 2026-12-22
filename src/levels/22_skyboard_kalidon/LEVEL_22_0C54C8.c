/* RAC5 role
 * Symbol: func_0C54C8
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001659D4, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_017D88.
 * Evidence: func_017D88 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C54C8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C54C8 */
extern unsigned int D_001659D4;
extern void func_017D88(void);
void func_0C54C8(unsigned int level) { if (D_001659D4 == 0 && level != 0) func_017D88(); D_001659D4 = level < 2 ? 2 : level; }
