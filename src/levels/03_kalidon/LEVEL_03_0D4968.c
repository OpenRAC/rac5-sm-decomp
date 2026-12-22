/* RAC5 role
 * Symbol: func_0D4968
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_00347C58 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_002336F0 is 24.
 * Evidence: func_134188, func_134198 and func_134180 read one item (level
 *   count, first index and a value for one row) and func_0BA028 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_00347C30
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0D4968; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0D4968 */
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

extern Host *D_0021D0F4;
extern int D_0021D0F8;
extern Grid D_00347C58;
extern const unsigned int D_00347C30;
extern const int D_002336F0;

extern int func_0AE488(int id, Rect *rect, float f);
extern int func_0B95E8(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B9688(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B9780(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B9790(Grid *grid, unsigned int index);
extern int func_0B9860(Grid *grid, int a, int b);
extern int func_0B9900(Grid *grid, int a, int b, int c);
extern int func_0B99F8(Grid *grid);
extern int func_0B9C60(Grid *grid, int a, int b);
extern int func_0B9C78(Grid *grid, short x, short y, short width, short height);
extern int func_0BA028(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_134180(void);
extern unsigned int func_134188(Item *item);
extern unsigned int func_134198(void);
extern int func_1341B0(Item *item);
extern int func_134210(void);
extern int func_134218(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_0021D0F4, column);
}

void func_0D4968(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_0021D0F4->column_count;
    Rect rect;

    func_0B9900(&D_00347C58, D_0021D0F8, 0x20800, 0);
    selected = 0;
    func_0AE488(0x1CD, &rect, 0.0f);
    func_0B9C78(&D_00347C58, rect.x, rect.y, rect.width, rect.height);
    func_0B9C60(&D_00347C58, 0x1D4, 0x1D3);
    func_0B9780(&D_00347C58, 0x40602020, 0xFFB07050);
    func_0B9860(&D_00347C58, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_00347C30; row++) {
            unsigned int column;

            for (column = D_002336F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_134188(item)) {
                    int id = ((unsigned int (*)(Item *item))func_134198)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_134180)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_134210)(D_0021D0F4, func_1341B0(item), row))
                            selected = count;
                        func_0BA028(&D_00347C58, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_00347C30; row++) {
            unsigned int column;

            for (column = D_002336F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_134188(item)) {
                    int id = ((unsigned int (*)(Item *item))func_134198)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_134180)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_134218)(D_0021D0F4)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_134210)(D_0021D0F4, func_1341B0(item), row))
                                selected = count;
                        }
                        func_0BA028(&D_00347C58, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_002336F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_134198)(item);
            unsigned int levels = func_134188(item);
            unsigned int row;

            for (row = 0; row < D_00347C30; row++) {
                if (row >= levels)
                    func_0BA028(&D_00347C58, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_134180)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_00347C58.flags |= 0x10;
    func_0B99F8(&D_00347C58);
    {
        unsigned int column;

        for (column = D_002336F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_134188(item);
            unsigned int row;

            for (row = 0; row < D_00347C30; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_134180)(item, row)) {
                        func_0B9688(&D_00347C58, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B95E8(&D_00347C58, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B9790(&D_00347C58, selected);
}
