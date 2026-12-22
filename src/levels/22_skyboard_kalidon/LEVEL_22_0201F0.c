/* RAC5 role
 * Symbol: func_0201F0
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_001532FC and resets the allocation offset at
 *   D_00153300 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0201F0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0201F0 */
extern int D_001532FC;
extern int D_00153300;

void func_0201F0(void *unused)
{
    int count = D_001532FC - 1;

    D_001532FC = count;
    if (count == 0)
        D_00153300 = 0;
}
