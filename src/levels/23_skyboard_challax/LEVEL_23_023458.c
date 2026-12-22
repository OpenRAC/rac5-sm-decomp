/* RAC5 role
 * Symbol: func_023458
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_001C737C and resets the allocation offset at
 *   D_001C7380 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x023458; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x023458 */
extern int D_001C737C;
extern int D_001C7380;

void func_023458(void *unused)
{
    int count = D_001C737C - 1;

    D_001C737C = count;
    if (count == 0)
        D_001C7380 = 0;
}
