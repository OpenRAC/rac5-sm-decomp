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
