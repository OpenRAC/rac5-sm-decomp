/*
 * USA LEVEL_01.REL candidate [0x099540, 0x099624).
 * pinned / gnu-ee-trial, -quiet -O2 -G0.
 * Linked 220 / 228 bytes.
 * First differing word at +0x4.
 * Recover the bank prefix and the context fields accessed by the comparator,
 * then measure the call site with a concrete layout.
 */
struct Entry {
    unsigned int key;
    unsigned short secondary;
    unsigned char group;
    unsigned char pad;
    unsigned short order;
    unsigned short pad2;
    void (*apply)(void *, void *);
    void *user;
};

struct Bank {
    unsigned char before_slots[0x78];
    unsigned char slots[0x1C8];
    struct Entry entries[128];
    unsigned int count;
    unsigned char rest[0xAC8];
};

extern struct Bank D_0029AEF8[];
extern unsigned int D_001F6474;
extern int func_099470(const void *, const void *);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));

void func_099540(int index)
{
    struct Bank *bank = &D_0029AEF8[index];
    struct Entry *entry = bank->entries;
    struct Entry *end;

    qsort(entry, bank->count, sizeof(*entry), func_099470);
    end = entry + bank->count;
    D_001F6474 = 1U << (index & 31);
    while (entry != end) {
        unsigned int slot = entry->key >> 27;
        if (slot - 20 < 4)
            slot = 0;
        entry->apply(bank->slots + slot * 0xE4, entry->user);
        ++entry;
    }
}
