/*
 * USA LEVEL_01.REL candidate [0x096C60, 0x096DC0).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 340 / 352 bytes.
 * First differing word at +0x4.
 * Recover the range and sentinel contracts from callers, including the
 * existing differing signed and wide declarations of the result.
 */
typedef struct {
    int w[10];
} Entry;

typedef struct {
    Entry ents[256];
    int count;
} Table;

extern Table D_002982CC;
extern int D_001F6468;
extern int func_096988(int *key, int allow_reuse);

int func_096C60(int *key)
{
    int start = D_001F6468;
    Entry *begin = D_002982CC.ents;
    Entry *entry = begin + start;
    Entry *end = entry + D_002982CC.count;
    int index;

    while (entry != end) {
        if (key[0] == entry->w[0] && key[1] == entry->w[1] &&
            key[2] == entry->w[2] && key[3] == entry->w[3])
            goto found;
        ++entry;
    }
    entry = begin + start;
    while (entry != begin) {
        --entry;
        if (key[0] == entry->w[0] && key[1] == entry->w[1] &&
            key[2] == entry->w[2] && key[3] == entry->w[3])
            goto found;
    }
    index = D_002982CC.count;
    goto checked;

found:
    index = entry - begin;
checked:
    if (index != D_002982CC.count) {
        D_001F6468 = index;
        return index;
    }
    index = func_096988(key, 1);
    if (index != -1)
        D_001F6468 = index;
    return index;
}
