/* RAC5 role
 * Symbol: func_03B160
 * Name: GetPlayerActionNumber
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: low
 * Behavior: Returns the 16-bit value at 0x100 of the player record
 *   D_00235140, read with func_03B158.
 * Evidence: func_03B158 returns this value for any actor. The update
 *   function of a gadget compares the result with an action number before it
 *   starts a throw; the exact meaning of the numbers is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x03B160; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x03B160 */
extern char D_00235140[];
extern int func_03B158(void *value);

int func_03B160(void) {
    return func_03B158(D_00235140);
}
