/* RAC5 role
 * Symbol: func_055CF0
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_002501FC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x055CF0; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x055CF0 */
extern unsigned int D_002501FC;

void func_055CF0(void *unused) {
    D_002501FC = 0;
}
