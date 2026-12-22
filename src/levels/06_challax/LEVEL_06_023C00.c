/* RAC5 role
 * Symbol: func_023C00
 * Name: IsMovieOpen
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Returns 1 when a movie is open in the player or a second
 *   completion callback is set, otherwise 0. The argument, the address of the
 *   player record in every known call, is not read.
 * Evidence: LEVEL_01:0x026258 sets D_001E2E8C when it opens a movie and
 *   LEVEL_01:0x026540 clears it after the playback. LEVEL_01:0x026660 stores
 *   the callback D_001E2E6C with a new request. The loops at LEVEL_01:0x0262F0
 *   and LEVEL_01:0x026938 wait until the result is 1.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x023C00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x023C00 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_06:0x023C00 -- placement copy of FRONTEND_0004D8.c: returns 1 if either of two global flags is set, else 0. */
extern int D_001E2E8C;
extern MovieCompletion D_001E2E6C;

int func_023C00(void *unused)
{
    if (D_001E2E8C || D_001E2E6C)
        return 1;
    return 0;
}
