/* RAC5 role
 * Symbol: func_088DC8
 * Name: AllocateLargeParticlePage
 * Kind: descriptive
 * Subsystem: Particles / Page pool
 * Confidence: high
 * Behavior: Takes a page from the pool's free list and raises the use count
 *   of its block. When the list is empty, takes a new block and a backing
 *   buffer from the global pool, links the other seven pages into the list and
 *   returns the first.
 * Evidence: The retained boot copy func_01E7B8A8 takes its backing pages
 *   from the particle system's global pool. Blocks are 0x8C bytes with eight
 *   16-byte pages, each with its own 0x200-byte part of the buffer. The block
 *   address is recovered by dividing the page offset by the block size. An
 *   empty global pool is not checked.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x088DC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x088DC8 */
/* LEVEL_01.REL:0x098108 -- takes a node from a block-backed free list. */
typedef unsigned int u32;

extern int *D_001EDE50;

int *func_088DC8(int *owner)
{
    int *node = (int *)owner[2];
    int *result;
    int *block;

    if (node == owner + 1) {
        int *last;
        int *current;
        int *previous = node;
        int *pool;
        int address;

        block = (int *)owner[0];
        last = block + 0x1D;
        current = block + 5;
        result = block + 1;
        owner[0] = block[0x21];
        pool = D_001EDE50;
        D_001EDE50 = (int *)pool[1];
        block[0] = (int)pool;
        address = pool[2];
        result[2] = address;
        address += 0x200;

        while (current != last) {
            current[0] = (int)previous;
            current[2] = address;
            current[1] = (int)(current + 4);
            previous = current;
            current += 4;
            address += 0x200;
        }
        current[0] = (int)previous;
        current[1] = owner[2];
        current[2] = address;
        *(int *)owner[2] = (int)current;
        owner[2] = (int)(result + 4);
        block[0x22] = 1;
    } else {
        u32 base;

        result = node;
        *(int *)(result[0] + 4) = result[1];
        *(int *)result[1] = result[0];
        base = (u32)owner[3];
        block = (int *)((((u32)result - base) / 0x8Cu) * 0x8Cu + base);
        block[0x22]++;
    }
    return result;
}
