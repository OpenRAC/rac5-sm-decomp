/* RAC5 role
 * Symbol: func_0515A8
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_0024E5EC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0515A8; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0515A8 */
extern unsigned int D_0024E5EC;

void func_0515A8(void *unused) {
    D_0024E5EC = 0;
}
