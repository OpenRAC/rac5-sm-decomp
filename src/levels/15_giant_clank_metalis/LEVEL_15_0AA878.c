/* RAC5 role
 * Symbol: func_0AA878
 * Name: UpdateSelectedMenuSlot
 * Kind: inferred
 * Subsystem: Menu / Slots
 * Confidence: medium
 * Behavior: While the current menu slot is selected, cycles its color and
 *   marks it when its entry is not empty.
 * Evidence: Its case table has 11 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0AA878, LEVEL_21.REL + 0x0AA878; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0AA878 */
typedef struct {
    unsigned char unknown_00[0x10];
    int *entries;
} SlotEntryTable;

typedef struct {
    unsigned int state;
    unsigned char unknown_04[0x10];
    int entry_index;
    unsigned char unknown_18[8];
    unsigned int color;
    unsigned char unknown_24[0x38];
    unsigned char entry_active;
    unsigned char unknown_5d[0x0b];
    SlotEntryTable *table;
} SlotRecord;

extern int D_155EE4;
extern SlotRecord D_156198[];
extern void func_09BAD0(void);

static inline int GetItem(SlotRecord *slot, int index)
{
    return slot->table->entries[index];
}

void func_0AA878(void)
{
    SlotRecord *slot = &D_156198[D_155EE4];
    unsigned int color;

    if (slot->table == 0)
        return;

    switch (slot->state) {
    case 2:
        color = slot->color + 0x00070707u;
        slot->color = (color & 0xf0u) == 0xf0u ? 0xff606060u : color;
        if (GetItem(&D_156198[D_155EE4], slot->entry_index) != 0)
            slot->entry_active = 1;
        func_09BAD0();
        break;
    case 0:
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
}
