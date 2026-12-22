/* RAC5 role
 * Symbol: func_025E58
 * Name: IsMovieOpen
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Returns 1 when a movie is open in the player or a second
 *   completion callback is set, otherwise 0. The argument, the address of the
 *   player record in every known call, is not read.
 * Evidence: LEVEL_01:0x026258 sets D_00208C0C when it opens a movie and
 *   LEVEL_01:0x026540 clears it after the playback. LEVEL_01:0x026660 stores
 *   the callback D_00208BEC with a new request. The loops at LEVEL_01:0x0262F0
 *   and LEVEL_01:0x026938 wait until the result is 1.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x025E58; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x025E58 */
extern int D_00208C0C;
typedef void (*MovieCompletion)(void *context);
extern MovieCompletion D_00208BEC;

int func_025E58(void *unused)
{
    if (D_00208C0C || D_00208BEC)
        return 1;
    return 0;
}
