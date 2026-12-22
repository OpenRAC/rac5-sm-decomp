/* RAC5 role
 * Symbol: func_04E9A0
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_002249EC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x04E9A0; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x04E9A0 */
extern unsigned int D_002249EC;

void func_04E9A0(void *unused) {
    D_002249EC = 0;
}
