/* RAC5 role
 * Symbol: func_044B58
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_00142F4C. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x044B58; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x044B58 */
extern unsigned int D_00142F4C;

void func_044B58(void *unused) {
    D_00142F4C = 0;
}
