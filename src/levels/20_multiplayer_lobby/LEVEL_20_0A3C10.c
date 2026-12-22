/* RAC5 role
 * Symbol: func_0A3C10
 * Name: UpdateCurrentMenuSlot
 * Kind: descriptive
 * Subsystem: Multiplayer / Menu slots
 * Confidence: medium
 * Behavior: Works on the slot of the current player and returns when the
 *   slot has no table. In state 2 it raises each color channel by 7 and starts
 *   again at 0xFF606060 once the low channel is at its top, then looks up the
 *   selected entry. The slot is marked active when the entry is not 0 and is
 *   not blocked by the current player's inventory cell. States 0 to 10 other
 *   than 2 do nothing.
 * Evidence: D_001117EC is the current slot number, D_00111AA0 the table of
 *   108-byte slots. func_01EDC8 returns one cell of a table by entry and
 *   player column, and func_01F738 tests a property of the entry; an entry
 *   that has the property needs a cell whose word at 0x40 is not 0.
 *   func_094A08 runs a blink counter. The caller at 0x0B9D20 runs it once per
 *   update. The names of the states are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0A3C10; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0A3C10 */
typedef struct {
    char pad00[0x10];
    int *entries;
} Table;

typedef struct {
    unsigned int state;
    char pad04[0x10];
    int entry_index;
    char pad18[8];
    unsigned int color;
    char pad24[0x38];
    unsigned char active;
    char pad5D[0xB];
    Table *table;
} Slot;

typedef struct {
    char pad00[0xF8];
    int column;
} Player;

typedef struct {
    char pad00[0x40];
    int enabled;
    char pad44[0x10];
} Cell;

extern int D_001117EC;
extern Slot D_00111AA0[];
extern Player D_0013BA10;
extern Player D_0013F400;

extern Cell *func_01EDC8(unsigned int row, int column);
extern int func_01F738(int value, int sub);
extern void func_094A08(void);

static __inline__ Slot *GetCurrentSlot(void)
{
    return &D_00111AA0[D_001117EC];
}

static __inline__ Player *GetPlayer(int index)
{
    switch (index) {
    case 0:
        return &D_0013BA10;
    case 1:
        return &D_0013F400;
    default:
        return &D_0013BA10;
    }
}

static __inline__ unsigned char IsAvailable(int entry)
{
    Cell *cell = func_01EDC8(entry, GetPlayer(D_001117EC)->column);

    if (func_01F738(entry, -1) && cell->enabled == 0)
        return 0;
    return entry != 0;
}

void func_0A3C10(void)
{
    Slot *slot = GetCurrentSlot();
    int entry;

    if (slot->table == 0)
        return;
    switch (slot->state) {
    case 0:
    case 1:
        break;
    case 2:
        slot->color = ((slot->color + 0x070707) & 0xF0) == 0xF0 ? 0xFF606060 : slot->color + 0x070707;
        entry = GetCurrentSlot()->table->entries[slot->entry_index];
        if (IsAvailable(entry))
            slot->active = 1;
        func_094A08();
        break;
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
