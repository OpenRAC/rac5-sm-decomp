/* RAC5 role
 * Symbol: func_049F08
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_00204BEC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x049F08; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x049F08 */
extern unsigned int D_00204BEC;

void func_049F08(void *unused) {
    D_00204BEC = 0;
}
