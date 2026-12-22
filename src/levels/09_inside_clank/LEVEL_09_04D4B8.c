/* RAC5 role
 * Symbol: func_04D4B8
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_0022046C. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x04D4B8; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x04D4B8 */
extern unsigned int D_0022046C;

void func_04D4B8(void *unused) {
    D_0022046C = 0;
}
