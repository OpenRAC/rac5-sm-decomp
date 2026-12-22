/* RAC5 role
 * Symbol: func_023278
 * Name: IsMovieOpen
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Returns 1 when a movie is open in the player or a second
 *   completion callback is set, otherwise 0. The argument, the address of the
 *   player record in every known call, is not read.
 * Evidence: LEVEL_01:0x026258 sets D_001C4C0C when it opens a movie and
 *   LEVEL_01:0x026540 clears it after the playback. LEVEL_01:0x026660 stores
 *   the callback D_001C4BEC with a new request. The loops at LEVEL_01:0x0262F0
 *   and LEVEL_01:0x026938 wait until the result is 1.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x023278; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x023278 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_24:0x023278 -- placement copy of FRONTEND_0004D8.c: returns 1 if either of two global flags is set, else 0. */
extern int D_001C4C0C;
extern MovieCompletion D_001C4BEC;

int func_023278(void *unused)
{
    if (D_001C4C0C || D_001C4BEC)
        return 1;
    return 0;
}
