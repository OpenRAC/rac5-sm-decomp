/* RAC5 role
 * Symbol: func_022640
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_001A2F04 and resets the allocation offset at
 *   D_001A2F08 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x022640; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x022640 */
extern int D_001A2F04;
extern int D_001A2F08;

void func_022640(void *unused)
{
    int count = D_001A2F04 - 1;

    D_001A2F04 = count;
    if (count == 0)
        D_001A2F08 = 0;
}
