/* LEVEL_15.REL USA 0x1368F8.
 * Isolated pinned route, GNU EE assembler. 228/228 linked bytes, 47 unequal words, first +0x0.
 * Reopen on a qualified level profile that reproduces the mixed save widths and slot order while preserving control bodies.
 */
extern void func_1366D8(float *value, float *change, float base, float delta,
                       float threshold, float width, float limit, float low, float high);

void func_1368F8(float *value, float *change, const float *base, const float *delta,
                 const float *threshold, const float *width, const float *limit,
                 const float *low, const float *high)
{
    int remaining = 2;

    do {
        func_1366D8(value, change, *base, *delta, *threshold, *width, *limit, *low, *high);
        value++;
        change++;
        base++;
        delta++;
        threshold++;
        width++;
        limit++;
        low++;
        high++;
    } while (--remaining >= 0);
}
