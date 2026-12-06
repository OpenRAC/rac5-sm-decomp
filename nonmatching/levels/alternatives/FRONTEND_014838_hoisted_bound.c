/* USA FRONTEND.REL:0x014838, 168-byte C alternative (6 December 2026); no matching credit.
 * Looks up a packed range entry for an index pair and returns the last item at or below the threshold, or 0.
 * pinned profile, default assembler: 168/168 bytes, 6 differing words in the loop head.
 * The loop's bound test reads the range's upper field from memory instead of the cached local; the compiler hoists that load and keeps a copy of the bound in a register as retail does, which also restores the retail size (the retained form links 152 bytes, 19 differing words). Retail assigns the found item before incrementing the lower index and fills a branch-likely delay slot with it; this form assigns it after the compare.
 * Reopen with a loop form that schedules the found-item copy ahead of the index increment; swapped statements, a pre-increment, a for(;;) or do-while loop, a low+1<hi bound and a second bound copy were all further away.
 */
struct Table {
    int count;
    int pad1;
    int pad2;
    int entries;
    int ranges;
    int items;
};

struct Pair {
    int lo;
    int hi;
};

extern struct Table D_0012D718;

int func_014838(int first, int second, unsigned int threshold)
{
    struct Pair *pair;
    struct Pair *range;
    int found;
    int low;
    int high;
    int base;

    if (first >= D_0012D718.count - 1) {
        return 0;
    }
    pair = (struct Pair *)(first * 4 + D_0012D718.entries);
    second += pair->lo;
    if (second >= pair->hi) {
        return 0;
    }
    range = (struct Pair *)(second * 4 + D_0012D718.ranges);
    low = range->lo;
    high = range->hi;
    found = 0;
    if (low < high) {
        base = low * 8 + D_0012D718.items;
        if (*(unsigned int *)(base + 4) <= threshold) {
            do {
                found = base;
                low++;
                if (low >= range->hi) {
                    break;
                }
                base = found + 8;
            } while (*(unsigned int *)(base + 4) <= threshold);
        }
    }
    return found;
}
