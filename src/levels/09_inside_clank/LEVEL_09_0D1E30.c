/* RAC5 role
 * Symbol: func_0D1E30
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_00314558 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_002043F0 is 24.
 * Evidence: func_12ED50, func_12ED60 and func_12ED48 read one item (level
 *   count, first index and a value for one row) and func_0B74F0 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_00314530
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0D1E30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0D1E30 */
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

extern Host *D_001EE874;
extern int D_001EE878;
extern Grid D_00314558;
extern const unsigned int D_00314530;
extern const int D_002043F0;

extern int func_0AB9B8(int id, Rect *rect, float f);
extern int func_0B6AB0(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B6B50(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B6C48(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B6C58(Grid *grid, unsigned int index);
extern int func_0B6D28(Grid *grid, int a, int b);
extern int func_0B6DC8(Grid *grid, int a, int b, int c);
extern int func_0B6EC0(Grid *grid);
extern int func_0B7128(Grid *grid, int a, int b);
extern int func_0B7140(Grid *grid, short x, short y, short width, short height);
extern int func_0B74F0(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_12ED48(void);
extern unsigned int func_12ED50(Item *item);
extern unsigned int func_12ED60(void);
extern int func_12ED78(Item *item);
extern int func_12EDD0(void);
extern int func_12EDD8(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001EE874, column);
}

void func_0D1E30(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001EE874->column_count;
    Rect rect;

    func_0B6DC8(&D_00314558, D_001EE878, 0x20800, 0);
    selected = 0;
    func_0AB9B8(0x1CD, &rect, 0.0f);
    func_0B7140(&D_00314558, rect.x, rect.y, rect.width, rect.height);
    func_0B7128(&D_00314558, 0x1D4, 0x1D3);
    func_0B6C48(&D_00314558, 0x40602020, 0xFFB07050);
    func_0B6D28(&D_00314558, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_00314530; row++) {
            unsigned int column;

            for (column = D_002043F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_12ED50(item)) {
                    int id = ((unsigned int (*)(Item *item))func_12ED60)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_12ED48)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_12EDD0)(D_001EE874, func_12ED78(item), row))
                            selected = count;
                        func_0B74F0(&D_00314558, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_00314530; row++) {
            unsigned int column;

            for (column = D_002043F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_12ED50(item)) {
                    int id = ((unsigned int (*)(Item *item))func_12ED60)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_12ED48)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_12EDD8)(D_001EE874)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_12EDD0)(D_001EE874, func_12ED78(item), row))
                                selected = count;
                        }
                        func_0B74F0(&D_00314558, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_002043F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_12ED60)(item);
            unsigned int levels = func_12ED50(item);
            unsigned int row;

            for (row = 0; row < D_00314530; row++) {
                if (row >= levels)
                    func_0B74F0(&D_00314558, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_12ED48)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_00314558.flags |= 0x10;
    func_0B6EC0(&D_00314558);
    {
        unsigned int column;

        for (column = D_002043F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_12ED50(item);
            unsigned int row;

            for (row = 0; row < D_00314530; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_12ED48)(item, row)) {
                        func_0B6B50(&D_00314558, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B6AB0(&D_00314558, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B6C58(&D_00314558, selected);
}
