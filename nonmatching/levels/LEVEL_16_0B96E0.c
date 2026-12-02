/* USA LEVEL_16:0x0B96E0. Updates the slot highlight and multiplayer entry eligibility in state 2.
   Pinned build: 308/328 code bytes, 49 different words from +0x14, and 10 table differences.
   Revisit the selector's mode and cell lifetimes across the two local helpers. */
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

typedef struct {
    unsigned char unknown_00[0xf8];
    int column;
} Mode;

typedef struct {
    unsigned char unknown_00[0x40];
    int enabled;
    unsigned char unknown_44[0x10];
} Cell;

extern int D_1AF10C;
extern SlotRecord D_1AF3C0[];
extern Mode D_1E4090;
extern Mode D_1E7A80;
extern Cell *func_0220C8(unsigned int row, int column);
extern int func_022A90(int value, int sub);
extern void func_0AA4D8(void);

void func_0B96E0(void)
{
    SlotRecord *slot = &D_1AF3C0[D_1AF10C];
    unsigned int color;
    int index;
    int entry;
    const Mode *mode;
    Cell *cell;
    unsigned char entry_active;

    if (slot->table == 0)
        return;

    switch (slot->state) {
    case 2:
        color = slot->color + 0x00070707u;
        slot->color = (color & 0xf0u) == 0xf0u ? 0xff606060u : color;
        index = D_1AF10C;
        entry = D_1AF3C0[index].table->entries[slot->entry_index];
        mode = index == 1 ? &D_1E7A80 : &D_1E4090;
        cell = func_0220C8(entry, mode->column);
        if (func_022A90(entry, -1) && cell->enabled == 0)
            entry_active = 0;
        else
            entry_active = entry != 0;
        if (entry_active)
            slot->entry_active = 1;
        func_0AA4D8();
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
