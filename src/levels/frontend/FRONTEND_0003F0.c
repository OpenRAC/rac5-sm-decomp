/* RAC5 role
 * Symbol: func_0003F0
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_00027E0C and resets the allocation offset at
 *   D_00027E10 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x0003F0; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x0003F0 */
extern int D_00027E0C;
extern int D_00027E10;

void func_0003F0(void *unused)
{
    int count = D_00027E0C - 1;

    D_00027E0C = count;
    if (count == 0)
        D_00027E10 = 0;
}
