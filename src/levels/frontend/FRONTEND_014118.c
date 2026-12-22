/* RAC5 role
 * Symbol: func_014118
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0003018C, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_002250.
 * Evidence: func_002250 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x014118; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x014118 */
extern unsigned int D_0003018C;
extern void func_002250(void);
void func_014118(unsigned int level) { if (D_0003018C == 0 && level != 0) func_002250(); D_0003018C = level < 2 ? 2 : level; }
