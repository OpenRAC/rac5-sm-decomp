/* RAC5 role
 * Symbol: func_0252E0
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_0020C5FC and resets the allocation offset at
 *   D_0020C600 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0252E0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0252E0 */
extern int D_0020C5FC;
extern int D_0020C600;

void func_0252E0(void *unused)
{
    int count = D_0020C5FC - 1;

    D_0020C5FC = count;
    if (count == 0)
        D_0020C600 = 0;
}
