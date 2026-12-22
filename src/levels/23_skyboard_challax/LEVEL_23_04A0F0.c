/* RAC5 role
 * Symbol: func_04A0F0
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_0020616C. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x04A0F0; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x04A0F0 */
extern unsigned int D_0020616C;

void func_04A0F0(void *unused) {
    D_0020616C = 0;
}
