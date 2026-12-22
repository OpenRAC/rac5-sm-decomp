/* RAC5 role
 * Symbol: func_052788
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_002534FC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x052788; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x052788 */
extern unsigned int D_002534FC;

void func_052788(void *unused) {
    D_002534FC = 0;
}
