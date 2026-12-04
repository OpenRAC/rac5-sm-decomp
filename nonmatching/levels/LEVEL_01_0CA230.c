/* USA LEVEL_01:0x0CA230. Updates the active slot's color and entry flag in state 2.
   Pinned build: 212/212 code bytes, 17 different words from +0x14, and the table matches.
   Revisit the independent lifetimes of the slot index, record pointer and color. */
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

extern int D_201264;
extern SlotRecord D_201518[];
extern void func_0BB488(void);

void func_0CA230(void)
{
    SlotRecord *slot = &D_201518[D_201264];
    unsigned int color;

    if (slot->table == 0)
        return;

    switch (slot->state) {
    case 2:
        color = slot->color + 0x00070707u;
        slot->color = (color & 0xf0u) == 0xf0u ? 0xff606060u : color;
        if (D_201518[D_201264].table->entries[slot->entry_index] != 0)
            slot->entry_active = 1;
        func_0BB488();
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
