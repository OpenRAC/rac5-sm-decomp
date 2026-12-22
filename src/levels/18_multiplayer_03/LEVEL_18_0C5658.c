/* RAC5 role
 * Symbol: func_0C5658
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_001B5984, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_019428.
 * Evidence: func_019428 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0C5658; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0C5658 */
extern unsigned int D_001B5984;
extern void func_019428(void);
void func_0C5658(unsigned int level) { if (D_001B5984 == 0 && level != 0) func_019428(); D_001B5984 = level < 2 ? 2 : level; }
