/* RAC5 role
 * Symbol: func_139108
 * Name: AreArenaRoundsWon
 * Kind: descriptive
 * Subsystem: Metalis / Arena
 * Confidence: medium
 * Behavior: Tells whether all three rounds of an arena are won. It looks up
 *   the three save words of the arena and returns 1 when each of them has the
 *   value 5, otherwise 0. The arena is read from D_001EB570; the argument is
 *   not read.
 * Evidence: func_139058 turns the arena number into the row of the table
 *   D_001D8130, and func_024D38 reads a byte of the save flags.
 *   LEVEL_04:0x14EFA0, the arena controller, calls it with the arena number
 *   before it hands out the prize. The meaning of the value 5 is taken from
 *   that use.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x139108; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x139108 */
extern int func_139058(int a0);
extern int func_024D38(int offset, unsigned char mask);
extern char D_001EB570[];
extern int D_001D8130[];

int func_139108(int arena)
{
    unsigned int i;
    int r;
    char *q;
    int ret;

    i = 0;
    do {
        r = func_139058(*(int *)D_001EB570);
        q = (char *)D_001D8130[r] + (i << 2);
        ret = func_024D38(*(int *)(q + 0x18), 0xFF);
        if (ret != 5) {
            return 0;
        }
        i++;
    } while (i < 3);
    return 1;
}
