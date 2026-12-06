/* USA Dayni Moon lookup and notification callback. The sdk991111 profile
 * with -fno-gcse links 148 of 152 bytes, with 15 differing words from
 * +0x3C. This body ends before the separately registered update relay.
 * Reopen when both paths can reach the shared final call with the retail
 * return sequence. No matching credit.
 */
typedef struct Entry { unsigned char pad[0x24]; unsigned int id; unsigned char pad2[0x1c]; } Entry;
typedef struct Table { unsigned char pad[0x34]; Entry *entries; unsigned int count; } Table;
extern Table *D_0024FC50;
extern void func_0844E0(Entry *, int, int, int);
extern void func_20F610(void);
static __inline__ Entry *find_entry(Table *table, unsigned int key)
{
    unsigned int i;
    for (i = 0; i < table->count; ++i) {
        Entry *entry = &table->entries[i];
        if (entry->id == key)
            return entry;
    }
    return 0;
}
void func_1AE3A8(void)
{
    Entry *entry = find_entry(D_0024FC50, 0x8AA8E3A3u);
    if (!entry) {
        func_20F610();
        return;
    }
    func_0844E0(entry, 0, 0, 255);
    func_20F610();
}
