/* RAC5 role
 * Symbol: func_01F720
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_00148BFC and resets the allocation offset at
 *   D_00148C00 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x01F720, LEVEL_21.REL + 0x01F720; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x01F720 */
extern int D_00148BFC;
extern int D_00148C00;

void func_01F720(void *unused)
{
    int count = D_00148BFC - 1;

    D_00148BFC = count;
    if (count == 0)
        D_00148C00 = 0;
}
