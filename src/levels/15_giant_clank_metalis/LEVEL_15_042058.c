/* RAC5 role
 * Symbol: func_042058
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_00180E1C. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x042058, LEVEL_21.REL + 0x042058; 81
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x042058 */
extern unsigned int D_00180E1C;

void func_042058(void *unused) {
    D_00180E1C = 0;
}
