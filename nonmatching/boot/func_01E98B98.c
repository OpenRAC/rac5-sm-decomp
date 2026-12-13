/* USA SCUS_976.15, 0x01E98B98, 136-byte body (exception-frame vector walk).
 * Measured 13 December 2026: linked_exact (0 different words) at body level.
 * The span is interior to __tf9exception [0x01E98710,0x01E992E8): no
 * global-function extent, so it is not an independent placement candidate.
 */
struct FrameEntry {
    unsigned int length;
    unsigned int cie_offset;
    unsigned int start;
    unsigned int size;
};

struct FrameVector {
    const struct FrameEntry **entries;
    unsigned int count;
};

void func_01E98B98(const struct FrameEntry *entry, struct FrameVector *vector,
                   unsigned int *first, unsigned int *last)
{
    unsigned int low = *first;
    unsigned int high = *last;

    while (entry->length) {
        if (entry->cie_offset && entry->start) {
            unsigned int end;

            vector->entries[vector->count++] = entry;
            end = entry->start + entry->size;
            if (entry->start < low)
                low = entry->start;
            if (end > high)
                high = end;
        }
        entry = (const struct FrameEntry *)((const char *)entry + entry->length + 4);
    }
    *first = low;
    *last = high;
}
