/* RAC5 role
 * Symbol: func_154AD0
 * Name: AreArenaRoundsWon
 * Kind: descriptive
 * Subsystem: Metalis / Arena
 * Confidence: medium
 * Behavior: Tells whether all three rounds of an arena are won. It looks up
 *   the three save words of the arena and returns 1 when each of them has the
 *   value 5, otherwise 0. The arena is read from D_00264470; the argument is
 *   not read.
 * Evidence: func_154A20 turns the arena number into the row of the table
 *   D_00250370, and func_027A30 reads a byte of the save flags.
 *   LEVEL_04:0x14EFA0, the arena controller, calls it with the arena number
 *   before it hands out the prize. The meaning of the value 5 is taken from
 *   that use.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x154AD0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x154AD0 */
extern int func_154A20(int a0);
extern int func_027A30(int offset, unsigned char mask);
extern char D_00264470[];
extern int D_00250370[];

int func_154AD0(int arena)
{
    unsigned int i;
    int r;
    char *q;
    int ret;

    i = 0;
    do {
        r = func_154A20(*(int *)D_00264470);
        q = (char *)D_00250370[r] + (i << 2);
        ret = func_027A30(*(int *)(q + 0x18), 0xFF);
        if (ret != 5) {
            return 0;
        }
        i++;
    } while (i < 3);
    return 1;
}
