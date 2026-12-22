/* RAC5 role
 * Symbol: func_050DC8
 * Name: ClearPlayerPartCounter
 * Kind: inferred
 * Subsystem: Hero / Reset
 * Confidence: low
 * Behavior: Clears the global word D_00238CEC. The argument, the player
 *   record in the known callers, is not read.
 * Evidence: The start-up and reset functions of the player call this
 *   function with the player between the reset functions of other player
 *   parts, so the word is taken to belong to one of them. What it counts is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x050DC8; 81 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x050DC8 */
extern unsigned int D_00238CEC;

void func_050DC8(void *unused) {
    D_00238CEC = 0;
}
