/* RAC5 role
 * Symbol: func_04B530
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_001EB61C. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x04B530; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x04B530 */
extern unsigned int D_001EB61C;

void func_04B530(void *unused) {
    D_001EB61C = 0;
}
