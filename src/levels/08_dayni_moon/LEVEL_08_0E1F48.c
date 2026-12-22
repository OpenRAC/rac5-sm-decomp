/* RAC5 role
 * Symbol: func_0E1F48
 * Name: RequestPageLevel
 * Kind: inferred
 * Subsystem: HUD and menus / Page state
 * Confidence: medium
 * Behavior: Stores a requested level in the global D_0024F514, at least 2.
 *   When the global was 0 and the level is not 0 it first restarts the idle
 *   timer with func_01C0E8.
 * Evidence: func_01C0E8 sets the counter of idle frames. A neighbour
 *   function treats another global in the same way behind an enable flag. What
 *   the levels stand for is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0E1F48; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0E1F48 */
extern unsigned int D_0024F514;
extern void func_01C0E8(void);
void func_0E1F48(unsigned int level) { if (D_0024F514 == 0 && level != 0) func_01C0E8(); D_0024F514 = level < 2 ? 2 : level; }
