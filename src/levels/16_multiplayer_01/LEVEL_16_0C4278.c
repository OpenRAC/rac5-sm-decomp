/* RAC5 role
 * Symbol: func_0C4278
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_0027AE58 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_001D04A0 is 24.
 * Evidence: func_125828, func_125838 and func_125820 read one item (level
 *   count, first index and a value for one row) and func_0A9290 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_0027AE30
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0C4278; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0C4278 */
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

extern Host *D_001B2924;
extern int D_001B2928;
extern Grid D_0027AE58;
extern const unsigned int D_0027AE30;
extern const int D_001D04A0;

extern int func_09CDF8(int id, Rect *rect, float f);
extern int func_0A8850(Grid *grid, unsigned int index, int slot, int value);
extern int func_0A88F0(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0A89E8(Grid *grid, unsigned int a, unsigned int b);
extern int func_0A89F8(Grid *grid, unsigned int index);
extern int func_0A8AC8(Grid *grid, int a, int b);
extern int func_0A8B68(Grid *grid, int a, int b, int c);
extern int func_0A8C60(Grid *grid);
extern int func_0A8EC8(Grid *grid, int a, int b);
extern int func_0A8EE0(Grid *grid, short x, short y, short width, short height);
extern int func_0A9290(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_125820(void);
extern unsigned int func_125828(Item *item);
extern unsigned int func_125838(void);
extern int func_125850(Item *item);
extern int func_1258B0(void);
extern int func_1258B8(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001B2924, column);
}

void func_0C4278(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001B2924->column_count;
    Rect rect;

    func_0A8B68(&D_0027AE58, D_001B2928, 0x20800, 0);
    selected = 0;
    func_09CDF8(0x1CD, &rect, 0.0f);
    func_0A8EE0(&D_0027AE58, rect.x, rect.y, rect.width, rect.height);
    func_0A8EC8(&D_0027AE58, 0x1D4, 0x1D3);
    func_0A89E8(&D_0027AE58, 0x40602020, 0xFFB07050);
    func_0A8AC8(&D_0027AE58, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_0027AE30; row++) {
            unsigned int column;

            for (column = D_001D04A0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_125828(item)) {
                    int id = ((unsigned int (*)(Item *item))func_125838)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_125820)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1258B0)(D_001B2924, func_125850(item), row))
                            selected = count;
                        func_0A9290(&D_0027AE58, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_0027AE30; row++) {
            unsigned int column;

            for (column = D_001D04A0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_125828(item)) {
                    int id = ((unsigned int (*)(Item *item))func_125838)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_125820)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_1258B8)(D_001B2924)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1258B0)(D_001B2924, func_125850(item), row))
                                selected = count;
                        }
                        func_0A9290(&D_0027AE58, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_001D04A0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_125838)(item);
            unsigned int levels = func_125828(item);
            unsigned int row;

            for (row = 0; row < D_0027AE30; row++) {
                if (row >= levels)
                    func_0A9290(&D_0027AE58, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_125820)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_0027AE58.flags |= 0x10;
    func_0A8C60(&D_0027AE58);
    {
        unsigned int column;

        for (column = D_001D04A0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_125828(item);
            unsigned int row;

            for (row = 0; row < D_0027AE30; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_125820)(item, row)) {
                        func_0A88F0(&D_0027AE58, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0A8850(&D_0027AE58, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0A89F8(&D_0027AE58, selected);
}
