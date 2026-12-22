/* RAC5 role
 * Symbol: func_0D6D70
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0021ECD4, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01B4D8.
 * Evidence: func_01B4D8 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D6D70; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D6D70 */
extern unsigned int D_0021ECD4;
extern void func_01B4D8(void);
void func_0D6D70(unsigned int level) { if (D_0021ECD4 == 0 && level != 0) func_01B4D8(); D_0021ECD4 = level < 2 ? 2 : level; }
