/* USA boot pushmalloc (336 body bytes).
 * Isolated gnu-ee-trial link gives 328 bytes and 34 differing words.
 * The first differing word starts at byte 48.
 * Recover the independent count and table-pointer reloads at the two queue stores.
 */
extern unsigned int popmalloc_grand_total;
extern unsigned int D_01EFB024;
extern unsigned int **D_01EFB028;
extern unsigned int *D_01EFB02C;
extern unsigned int D_01EFB030;
extern void *radmalloc(unsigned int);
extern void radfree(void *);
extern void radmemcpy(void *, const void *, unsigned int);

void pushmalloc(unsigned int *result, unsigned int bytes)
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
