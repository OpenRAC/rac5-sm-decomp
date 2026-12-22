/* RAC5 role
 * Symbol: func_022728
 * Name: IsMovieOpen
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: medium
 * Behavior: Returns 1 when a movie is open in the player or a second
 *   completion callback is set, otherwise 0. The argument, the address of the
 *   player record in every known call, is not read.
 * Evidence: LEVEL_01:0x026258 sets D_001A2F14 when it opens a movie and
 *   LEVEL_01:0x026540 clears it after the playback. LEVEL_01:0x026660 stores
 *   the callback D_001A2EF4 with a new request. The loops at LEVEL_01:0x0262F0
 *   and LEVEL_01:0x026938 wait until the result is 1.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x022728; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x022728 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_18:0x022728 -- placement copy of FRONTEND_0004D8.c: returns 1 if either of two global flags is set, else 0. */
extern int D_001A2F14;
extern MovieCompletion D_001A2EF4;

int func_022728(void *unused)
{
    if (D_001A2F14 || D_001A2EF4)
        return 1;
    return 0;
}
