/* RAC5 role
 * Symbol: func_0DA428
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_003475D8 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00234170 is 24.
 * Evidence: func_14F6F8, func_14F758 and func_14EF60 read one item (level
 *   count, first index and a value for one row) and func_0BFA20 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_003475B0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0DA428; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0DA428 */
typedef struct Item Item;

typedef struct {
    char pad00[0x45];
    unsigned char column_count;
    char pad46[0xE];
    Item **items;
} Host;

typedef struct {
    char pad00[0x14];
    unsigned int flags;
} Grid;

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Rect;

extern Host *D_0021DF34;
extern int D_0021DF38;
extern Grid D_003475D8;
extern const unsigned int D_003475B0;
extern const int D_00234170;

extern int func_0B3958(int id, Rect *rect, float f);
extern int func_0BEFE0(Grid *grid, unsigned int index, int slot, int value);
extern int func_0BF080(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0BF178(Grid *grid, unsigned int a, unsigned int b);
extern int func_0BF188(Grid *grid, unsigned int index);
extern int func_0BF258(Grid *grid, int a, int b);
extern int func_0BF2F8(Grid *grid, int a, int b, int c);
extern int func_0BF3F0(Grid *grid);
extern int func_0BF658(Grid *grid, int a, int b);
extern int func_0BF670(Grid *grid, short x, short y, short width, short height);
extern int func_0BFA20(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_14EF60(Item *item, unsigned int row);
extern unsigned int func_14F6F8(Item *item);
extern unsigned int func_14F758(Item *item);
extern int func_14F8D8(Item *item);
extern long long func_165538(Host *host, unsigned char column, unsigned char row);
extern int func_165528(Host *host);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_0021DF34, column);
}

void func_0DA428(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_0021DF34->column_count;
    Rect rect;

    func_0BF2F8(&D_003475D8, D_0021DF38, 0x20800, 0);
    selected = 0;
    func_0B3958(0x1CD, &rect, 0.0f);
    func_0BF670(&D_003475D8, rect.x, rect.y, rect.width, rect.height);
    func_0BF658(&D_003475D8, 0x1D4, 0x1D3);
    func_0BF178(&D_003475D8, 0x40602020, 0xFFB07050);
    func_0BF258(&D_003475D8, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_003475B0; row++) {
            unsigned int column;

            for (column = D_00234170 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_14F6F8(item)) {
                    int id = func_14F758(item) + row;

                    if (!func_14EF60(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_165538)(D_0021DF34, func_14F8D8(item), row))
                            selected = count;
                        func_0BFA20(&D_003475D8, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_003475B0; row++) {
            unsigned int column;

            for (column = D_00234170 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_14F6F8(item)) {
                    int id = func_14F758(item) + row;
                    int locked = func_14EF60(item, row);

                    if (locked) {
                        if (func_165528(D_0021DF34)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_165538)(D_0021DF34, func_14F8D8(item), row))
                                selected = count;
                        }
                        func_0BFA20(&D_003475D8, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00234170 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = func_14F758(item);
            unsigned int levels = func_14F6F8(item);
            unsigned int row;

            for (row = 0; row < D_003475B0; row++) {
                if (row >= levels)
                    func_0BFA20(&D_003475D8, id + row, row, item, 0, func_14EF60(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_003475D8.flags |= 0x10;
    func_0BF3F0(&D_003475D8);
    {
        unsigned int column;

        for (column = D_00234170 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_14F6F8(item);
            unsigned int row;

            for (row = 0; row < D_003475B0; row++) {
                if (row >= levels) {
                    if (!func_14EF60(item, row)) {
                        func_0BF080(&D_003475D8, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0BEFE0(&D_003475D8, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0BF188(&D_003475D8, selected);
}
