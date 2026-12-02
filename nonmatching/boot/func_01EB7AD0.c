/* USA boot at 0x01EB7AD0. Isolated pinned/pinned link emitted 796 bytes for a 820-byte
 * retail body. 196 word positions differ, starting at +0x0.
 * Recover the distinct group-loop bounds and pointer lifetimes across both helper pairs to
 * bring the save set and local jumps into agreement.
 */

/* Apply radix-4 stages to two adjacent halves of the transform buffer. */

extern void func_01EB7E08(int, float *, const float *);
extern void func_01EB8188(int, float *, const float *);
extern void func_01EB9F58(int, float *, int, const float *);
extern void func_01EBA318(int, float *, int, const float *);

void func_01EB7AD0(int length, float *samples, int table_length, const float *table)
{
    int half = length >> 1;
    float *upper = samples + half;
    int quarter, step, i;
    const float *first, *second;

    for (;;) {
        quarter = length >> 2;
        first = table + table_length - (length >> 3);
        second = table + table_length - quarter;
        if (quarter <= 128)
            break;
        for (step = quarter; step < half; step *= 4) {
            int start = step == quarter ? 0 : step - quarter;
            for (i = start; i < half; i += 2 * step) {
                func_01EB7E08(quarter, samples + i, first);
                func_01EB7E08(quarter, upper + i, first);
            }
            for (i = 2 * step - quarter; i < half; i += 4 * step) {
                func_01EB8188(quarter, samples + i, second);
                func_01EB8188(quarter, upper + i, second);
            }
        }
        length = quarter;
    }

    for (step = quarter; step < half; step *= 4) {
        int start = step == quarter ? 0 : step - quarter;
        for (i = start; i < half; i += 2 * step) {
            func_01EB7E08(quarter, samples + i, first);
            func_01EB9F58(quarter, samples + i, table_length, table);
            func_01EB7E08(quarter, upper + i, first);
            func_01EB9F58(quarter, upper + i, table_length, table);
        }
        for (i = 2 * step - quarter; i < half; i += 4 * step) {
            func_01EB8188(quarter, samples + i, second);
            func_01EBA318(quarter, samples + i, table_length, table);
            func_01EB8188(quarter, upper + i, second);
            func_01EBA318(quarter, upper + i, table_length, table);
        }
    }
}
