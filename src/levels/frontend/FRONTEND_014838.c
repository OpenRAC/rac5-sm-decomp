/* FRONTEND:0x014838, 168 bytes. Looks up a packed range entry for an index pair and returns the last item at or below the threshold, or 0. */
struct Table { int count; int pad1; int pad2; int entries; int ranges; int items; };
struct Pair { int lo; int hi; };
extern struct Table D_0012D718;
int func_014838(int first, int second, unsigned int threshold)
{
    struct Pair *pair;
    struct Pair *range;
    int found;
    int low;
    int high;
    int base;
    if (first >= D_0012D718.count - 1) return 0;
    pair = (struct Pair *)(first * 4 + D_0012D718.entries);
    second += pair->lo;
    if (second >= pair->hi) return 0;
    range = (struct Pair *)(second * 4 + D_0012D718.ranges);
    low = range->lo;
    high = range->hi;
    found = 0;
    if (low < high) {
        base = low * 8 + D_0012D718.items;
        if (*(unsigned int *)(base + 4) <= threshold) {
            do {
                found = base;
                base = found + 8;
                low++;
                if (low >= range->hi) break;
            } while (*(unsigned int *)(base + 4) <= threshold);
        }
    }
    return found;
}
