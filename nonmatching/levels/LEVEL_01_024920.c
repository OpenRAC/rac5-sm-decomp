/* USA LEVEL_01.REL:0x024920, 276-byte body.
 * pinned / gnu-ee-trial links 272 bytes.
 * 13 differing words, first at +0x2C.
 * The unsigned conversions and all four call sites agree. Reopen when the
 * single FP division gap and the local getter roles can be represented.
 */
typedef struct {
    char pad00[0x44];
    unsigned int count;
} CurrentEntry;

typedef struct {
    char pad00[0x20];
    unsigned int capacity;
} EntryStats;

extern long long func_024728(int key, int mode);
extern int func_024628(int key, int mode);
extern int func_0252D8(int key, int mode);
extern EntryStats *func_0246D0(int key, int slot, int mode);

float func_024920(int key, int mode)
{
    CurrentEntry *current;
    EntryStats *stats;
    unsigned int capacity;
    unsigned int count;
    float ratio;

    if (func_024728(key, mode) == 0)
        return 0.0f;

    current = (CurrentEntry *)func_024628(key, mode);
    stats = func_0246D0(key, func_0252D8(key, mode), mode);
    capacity = stats->capacity;
    count = current->count;
    ratio = (float)count / ((float)capacity + 1.0e-6f);
    if (ratio > 1.0f)
        ratio = 1.0f;
    return ratio;
}
