/* RAC5 role
 * Symbol: func_0CB9B0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_002FE218 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_001ED970 is 24.
 * Evidence: func_127530, func_127540 and func_127528 read one item (level
 *   count, first index and a value for one row) and func_0B0FD8 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_002FE1F0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0CB9B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0CB9B0 */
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

extern Host *D_001D7E74;
extern int D_001D7E78;
extern Grid D_002FE218;
extern const unsigned int D_002FE1F0;
extern const int D_001ED970;

extern int func_0A5478(int id, Rect *rect, float f);
extern int func_0B0598(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B0638(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B0730(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B0740(Grid *grid, unsigned int index);
extern int func_0B0810(Grid *grid, int a, int b);
extern int func_0B08B0(Grid *grid, int a, int b, int c);
extern int func_0B09A8(Grid *grid);
extern int func_0B0C10(Grid *grid, int a, int b);
extern int func_0B0C28(Grid *grid, short x, short y, short width, short height);
extern int func_0B0FD8(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_127528(void);
extern unsigned int func_127530(Item *item);
extern unsigned int func_127540(void);
extern int func_127558(Item *item);
extern int func_1275D0(void);
extern int func_1275D8(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001D7E74, column);
}

void func_0CB9B0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001D7E74->column_count;
    Rect rect;

    func_0B08B0(&D_002FE218, D_001D7E78, 0x20800, 0);
    selected = 0;
    func_0A5478(0x1CD, &rect, 0.0f);
    func_0B0C28(&D_002FE218, rect.x, rect.y, rect.width, rect.height);
    func_0B0C10(&D_002FE218, 0x1D4, 0x1D3);
    func_0B0730(&D_002FE218, 0x40602020, 0xFFB07050);
    func_0B0810(&D_002FE218, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_002FE1F0; row++) {
            unsigned int column;

            for (column = D_001ED970 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_127530(item)) {
                    int id = ((unsigned int (*)(Item *item))func_127540)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_127528)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1275D0)(D_001D7E74, func_127558(item), row))
                            selected = count;
                        func_0B0FD8(&D_002FE218, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_002FE1F0; row++) {
            unsigned int column;

            for (column = D_001ED970 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_127530(item)) {
                    int id = ((unsigned int (*)(Item *item))func_127540)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_127528)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_1275D8)(D_001D7E74)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1275D0)(D_001D7E74, func_127558(item), row))
                                selected = count;
                        }
                        func_0B0FD8(&D_002FE218, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_001ED970 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_127540)(item);
            unsigned int levels = func_127530(item);
            unsigned int row;

            for (row = 0; row < D_002FE1F0; row++) {
                if (row >= levels)
                    func_0B0FD8(&D_002FE218, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_127528)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_002FE218.flags |= 0x10;
    func_0B09A8(&D_002FE218);
    {
        unsigned int column;

        for (column = D_001ED970 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_127530(item);
            unsigned int row;

            for (row = 0; row < D_002FE1F0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_127528)(item, row)) {
                        func_0B0638(&D_002FE218, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B0598(&D_002FE218, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B0740(&D_002FE218, selected);
}
