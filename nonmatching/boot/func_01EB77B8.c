/* USA boot at 0x01EB77B8. Isolated pinned/pinned link emitted 752 bytes for a 788-byte
 * retail body. 192 word positions differ, starting at +0x4.
 * Recover the native update loop for the stage and group offsets, and identify the possible
 * address-taken interior reference.
 */

/* Apply radix-4 stages across the transform, including the final subtransforms. */

extern void func_01EB7E08(int, float *, const float *);
extern void func_01EB8188(int, float *, const float *);
extern void func_01EB9F58(int, float *, int, const float *);
extern void func_01EBA318(int, float *, int, const float *);

void func_01EB77B8(int length, float *samples, int table_length, const float *table)
{
    int span = length;
    int step, quarter, eighth;
    const float *first, *second;

    for (;;) {
        quarter = span >> 2;
        eighth = span >> 3;
        if (quarter <= 128)
            break;
        first = table + table_length - eighth;
        second = table + table_length - quarter;
        for (step = quarter; step < length; step *= 4) {
            int start = step == quarter ? 0 : step - quarter;
            int i;
            for (i = start; i < length; i += 4 * step) {
                func_01EB7E08(quarter, samples + i, first);
                func_01EB8188(quarter, samples + i + step, second);
                func_01EB7E08(quarter, samples + i + 2 * step, first);
            }
        }
        func_01EB7E08(quarter, samples + length - quarter, first);
        span = quarter;
    }

    first = table + table_length - eighth;
    second = table + table_length - quarter;
    for (step = quarter; step < length; step *= 4) {
        int start = step == quarter ? 0 : step - quarter;
        int i;
        for (i = start; i < length; i += 4 * step) {
            func_01EB7E08(quarter, samples + i, first);
            func_01EB9F58(quarter, samples + i, table_length, table);
            func_01EB8188(quarter, samples + i + step, second);
            func_01EBA318(quarter, samples + i + step, table_length, table);
            func_01EB7E08(quarter, samples + i + 2 * step, first);
            func_01EB9F58(quarter, samples + i + 2 * step, table_length, table);
        }
    }
    func_01EB7E08(quarter, samples + length - quarter, first);
    func_01EB9F58(quarter, samples + length - quarter, table_length, table);
}
