/* RAC5 role
 * Symbol: func_04F680
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_002420EC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x04F680; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x04F680 */
extern unsigned int D_002420EC;

void func_04F680(void *unused) {
    D_002420EC = 0;
}
