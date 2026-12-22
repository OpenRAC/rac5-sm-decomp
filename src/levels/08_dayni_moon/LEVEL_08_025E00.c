/* RAC5 role
 * Symbol: func_025E00
 * Name: IsMovieOpen
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Returns 1 when a movie is open in the player or a second
 *   completion callback is set, otherwise 0. The argument, the address of the
 *   player record in every known call, is not read.
 * Evidence: LEVEL_01:0x026258 sets D_0023CB0C when it opens a movie and
 *   LEVEL_01:0x026540 clears it after the playback. LEVEL_01:0x026660 stores
 *   the callback D_0023CAEC with a new request. The loops at LEVEL_01:0x0262F0
 *   and LEVEL_01:0x026938 wait until the result is 1.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x025E00; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x025E00 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_08:0x025E00 -- placement copy of FRONTEND_0004D8.c: returns 1 if either of two global flags is set, else 0. */
extern int D_0023CB0C;
extern MovieCompletion D_0023CAEC;

int func_025E00(void *unused)
{
    if (D_0023CB0C || D_0023CAEC)
        return 1;
    return 0;
}
