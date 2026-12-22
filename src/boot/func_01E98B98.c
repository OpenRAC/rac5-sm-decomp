/* RAC5 role
 * Symbol: func_01E98B98
 * Name: CollectFrameEntries
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Appends every live frame record of a stream to a vector and widens
 *   the covered code range. Skips common information records and discarded
 *   entries, and stops at the zero-length terminator.
 * Evidence: func_01E98C20 calls this body for each stream with its two range
 *   limits. The scan advances by the record length plus four.
 * Scope: SCUS_976.15, BOOT 0x01E98B98, one placement
 */

/* USA boot 0x01E98B98, 136 bytes. Written from the retail code. It does the
 * work of add_fdes in the public GCC frame.c.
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
