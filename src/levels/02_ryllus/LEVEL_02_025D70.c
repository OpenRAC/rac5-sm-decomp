/* RAC5 role
 * Symbol: func_025D70
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_00208BFC and resets the allocation offset at
 *   D_00208C00 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x025D70; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x025D70 */
extern int D_00208BFC;
extern int D_00208C00;

void func_025D70(void *unused)
{
    int count = D_00208BFC - 1;

    D_00208BFC = count;
    if (count == 0)
        D_00208C00 = 0;
}
