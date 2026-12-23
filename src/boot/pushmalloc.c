/* RAC5 role
 * Symbol: pushmalloc
 * Name: pushmalloc
 * Kind: recovered
 * Subsystem: RAD library / Memory
 * Confidence: high
 * Behavior: Queues one sub-allocation: rounds the size up to 32 bytes, adds
 *   padding that staggers the start of the next block by one cache line, adds
 *   the size to the running total and stores the result address and size in
 *   two parallel tables. When the tables are full it allocates tables twice as
 *   large, copies both and frees the old ones unless they are the initial
 *   static tables. Returns nothing.
 * Evidence: The boot symbol table names this address. popmalloc walks the
 *   same two tables, writes the addresses through D_01EFB028 and resets
 *   popmalloc_grand_total. YUV_init queues its work buffers with it.
 * Scope: SCUS_976.15, BOOT 0x01EAB298, one placement
 */

/* USA boot 0x01EAB298, 336 bytes. */
extern unsigned int popmalloc_grand_total;
extern unsigned int D_01EFB024;
extern unsigned int **D_01EFB028;
extern unsigned int *D_01EFB02C;
extern unsigned int D_01EFB030;
extern void *radmalloc(unsigned int);
extern void radfree(void *);
extern void radmemcpy(void *, const void *, unsigned int);

void pushmalloc(void *result, unsigned int bytes)
{
    if (D_01EFB030 == D_01EFB024) {
        unsigned int **results = radmalloc(D_01EFB030 * 16);
        unsigned int *sizes = (unsigned int *)(results + D_01EFB030 * 2);

        radmemcpy(results, D_01EFB028, D_01EFB030 * sizeof(*results));
        radmemcpy(sizes, D_01EFB02C, D_01EFB030 * sizeof(*sizes));
        D_01EFB030 *= 2;
        if (D_01EFB030 != 64)
            radfree(D_01EFB028);
        D_01EFB028 = results;
        D_01EFB02C = sizes;
    }

    bytes = (bytes + 31) & ~31u;
    bytes += ((((popmalloc_grand_total >> 5) & 31)
              - ((bytes >> 5) & 31) + 33) & 31) << 5;
    popmalloc_grand_total += bytes;
    D_01EFB02C[D_01EFB024] = bytes;
    D_01EFB028[D_01EFB024++] = result;
}
