/* RAC5 role
 * Symbol: func_022978
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_00195084 and resets the allocation offset at
 *   D_00195088 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x022978; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x022978 */
extern int D_00195084;
extern int D_00195088;

void func_022978(void *unused)
{
    int count = D_00195084 - 1;

    D_00195084 = count;
    if (count == 0)
        D_00195088 = 0;
}
