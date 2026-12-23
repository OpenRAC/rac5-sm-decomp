/* RAC5 role
 * Symbol: func_1B4208
 * Name: MarkMovieRequest
 * Kind: descriptive
 * Subsystem: Movies / Callbacks
 * Confidence: medium
 * Behavior: Completion callback of a movie: sets one flag byte of the movie
 *   player. The context is not read.
 * Evidence: func_026EE0 stores 1 in the byte. The state change of the boss,
 *   LEVEL_08:0x1B22A0, uses the address of this function next to two other
 *   movie callbacks. LEVEL_08:0x026EF0 clears the byte again; its meaning is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B4208; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1B4208 */
extern void func_026EE0(void);

void func_1B4208(void *context)
{
    func_026EE0();
}
