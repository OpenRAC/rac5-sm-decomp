typedef struct {
    unsigned int key;
    unsigned char other[36];
} ParticleSortRecord;

typedef struct {
    unsigned int key;
    int index;
} ParticleSortEntry;

typedef struct {
    unsigned char prefix[60];
    ParticleSortRecord records[32];
    unsigned int count;
    unsigned short order[32];
    unsigned char unknown[73];
    unsigned char sorted_dirty;
} ParticleSortState;

extern ParticleSortState D_01F695A8;
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_01E7A3A0(const void *, const void *);

void func_01E7A3E0(void)
{
    ParticleSortEntry entries[32];
    unsigned int count = D_01F695A8.count;
    unsigned int index;

    for (index = 0; index != count; ++index) {
        entries[index].index = index;
        entries[index].key = D_01F695A8.records[index].key;
    }
    qsort(entries, D_01F695A8.count, sizeof(*entries), func_01E7A3A0);
    count = D_01F695A8.count;
    for (index = 0; index != count; ++index)
        D_01F695A8.order[index] = entries[index].index;
    D_01F695A8.sorted_dirty = 0;
}

/*
 * USA boot func_01E7A3E0, 0x01E7A3E0..0x01E7A494.
 * Sorts unsigned keys and original indices with the retail comparator, then
 * stores the sorted 16-bit indices and clears the dirty byte. The count is
 * read again for the post-sort loop.
 * Isolated SN link with pinned -quiet -O2 -G0, pinned assembler produces a
 * 180-byte body against 180 retail bytes. First differing word +0x1C, 14
 * differing words including excess or missing text.
 * The result has the retail extent. The first difference is the register
 * holding the first loop count, followed by related register choices and
 * qsort argument scheduling. Retry with evidence for the loop count, key
 * cursor and output cursor lifetimes.
 */
