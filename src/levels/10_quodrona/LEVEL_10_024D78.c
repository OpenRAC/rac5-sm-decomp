/* RAC5 role
 * Symbol: func_024D78
 * Name: FreeMovieMemory
 * Kind: descriptive
 * Subsystem: Movies / Memory
 * Confidence: high
 * Behavior: Counts one memory block of the movie player as released. Lowers
 *   the block count at D_001FCF7C and resets the allocation offset at
 *   D_001FCF80 when the count reaches zero. The block address in the argument
 *   is not read.
 * Evidence: The movie player passes this function and the matching
 *   allocation function to BinkSetMemory, and also calls it with the pixel
 *   buffer that it allocated. All blocks come from one area, so nothing is
 *   freed until the last block is released.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x024D78; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x024D78 */
extern int D_001FCF7C;
extern int D_001FCF80;

void func_024D78(void *unused)
{
    int count = D_001FCF7C - 1;

    D_001FCF7C = count;
    if (count == 0)
        D_001FCF80 = 0;
}
