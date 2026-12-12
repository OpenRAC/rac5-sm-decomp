/* USA LEVEL_17:153070, 400-byte candidate; measured 11 December 2026.
 * Profile pinned, assembler gnu-ee-trial; options: default. Compiled 408 bytes;
 * first difference +0x18. No matching credit.
 * Remaining issue: the shape of the four inlined key searches. Retail walks a record
 * pointer with the count copied to a register, leaves the first three loops straight
 * into the publishing code with the found record (a miss sets it to null and falls into
 * the same code), and only the fourth search copies the record through a separate
 * return register. The helper of the accepted LEVEL_17_150C60 gives the copying form
 * for all four; break, goto, pointer-walk and per-search variable forms and the other
 * profiles were further away.
 * Reopen with a lookup form that yields the record without the copy in the first three
 * searches while keeping it in the last.
 */

/* LEVEL_17:0x153070 -- finds four records by key word (+0x24) in the global table (0x44-byte records, count at +0x38) and publishes the base value of each and its base plus index scaled by 0x80. */
typedef struct {
    char pad_00[0x0C];
    int base_0C;
    char pad_10[0x14];
    unsigned int key_24;
    char pad_28[0x08];
    int index_30;
    char pad_34[0x10];
} Record;

typedef struct {
    char pad_00[0x34];
    Record *records_34;
    unsigned int count_38;
} Table;

extern Table *D_001A7EA0;
extern int D_001B11F4;
extern int D_001B11F8;
extern int D_001B11FC;
extern int D_001B1200;
extern int D_001B1204;
extern int D_001B1208;
extern int D_001B120C;
extern int D_001B1210;

static __inline__ Record *Find(Table *t, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < t->count_38; i++) {
        if (t->records_34[i].key_24 == key) {
            return &t->records_34[i];
        }
    }
    return 0;
}

void func_153070(void)
{
    Record *rec;

    rec = Find(D_001A7EA0, 0x0EC2F48FU);
    D_001B11F4 = rec->base_0C;
    D_001B11F8 = D_001B11F4 + rec->index_30 * 0x80;
    rec = Find(D_001A7EA0, 0xC9B607EEU);
    D_001B11FC = rec->base_0C;
    D_001B1200 = D_001B11FC + rec->index_30 * 0x80;
    rec = Find(D_001A7EA0, 0x9F6FE64BU);
    D_001B1204 = rec->base_0C;
    D_001B1208 = D_001B1204 + rec->index_30 * 0x80;
    rec = Find(D_001A7EA0, 0x50C45F32U);
    D_001B120C = rec->base_0C;
    D_001B1210 = D_001B120C + rec->index_30 * 0x80;
}
