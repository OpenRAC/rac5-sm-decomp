/* RAC5 role
 * Symbol: func_0B0BB0
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_00116BE4, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_017B98.
 * Evidence: func_017B98 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0B0BB0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0B0BB0 */
extern unsigned int D_00116BE4;
extern void func_017B98(void);
void func_0B0BB0(unsigned int level) { if (D_00116BE4 == 0 && level != 0) func_017B98(); D_00116BE4 = level < 2 ? 2 : level; }
