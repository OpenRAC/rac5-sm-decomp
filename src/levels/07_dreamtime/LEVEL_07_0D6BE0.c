/* RAC5 role
 * Symbol: func_0D6BE0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_003426D8 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_0022F4F0 is 24.
 * Evidence: func_138DB8, func_138DC8 and func_138DB0 read one item (level
 *   count, first index and a value for one row) and func_0BC2A0 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_003426B0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0D6BE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0D6BE0 */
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

extern Host *D_00218D74;
extern int D_00218D78;
extern Grid D_003426D8;
extern const unsigned int D_003426B0;
extern const int D_0022F4F0;

extern int func_0B0708(int id, Rect *rect, float f);
extern int func_0BB860(Grid *grid, unsigned int index, int slot, int value);
extern int func_0BB900(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0BB9F8(Grid *grid, unsigned int a, unsigned int b);
extern int func_0BBA08(Grid *grid, unsigned int index);
extern int func_0BBAD8(Grid *grid, int a, int b);
extern int func_0BBB78(Grid *grid, int a, int b, int c);
extern int func_0BBC70(Grid *grid);
extern int func_0BBED8(Grid *grid, int a, int b);
extern int func_0BBEF0(Grid *grid, short x, short y, short width, short height);
extern int func_0BC2A0(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_138DB0(void);
extern unsigned int func_138DB8(Item *item);
extern unsigned int func_138DC8(void);
extern int func_138DE0(Item *item);
extern int func_138E40(void);
extern int func_138E48(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_00218D74, column);
}

void func_0D6BE0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_00218D74->column_count;
    Rect rect;

    func_0BBB78(&D_003426D8, D_00218D78, 0x20800, 0);
    selected = 0;
    func_0B0708(0x1CD, &rect, 0.0f);
    func_0BBEF0(&D_003426D8, rect.x, rect.y, rect.width, rect.height);
    func_0BBED8(&D_003426D8, 0x1D4, 0x1D3);
    func_0BB9F8(&D_003426D8, 0x40602020, 0xFFB07050);
    func_0BBAD8(&D_003426D8, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_003426B0; row++) {
            unsigned int column;

            for (column = D_0022F4F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_138DB8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_138DC8)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_138DB0)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_138E40)(D_00218D74, func_138DE0(item), row))
                            selected = count;
                        func_0BC2A0(&D_003426D8, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_003426B0; row++) {
            unsigned int column;

            for (column = D_0022F4F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_138DB8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_138DC8)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_138DB0)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_138E48)(D_00218D74)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_138E40)(D_00218D74, func_138DE0(item), row))
                                selected = count;
                        }
                        func_0BC2A0(&D_003426D8, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_0022F4F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_138DC8)(item);
            unsigned int levels = func_138DB8(item);
            unsigned int row;

            for (row = 0; row < D_003426B0; row++) {
                if (row >= levels)
                    func_0BC2A0(&D_003426D8, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_138DB0)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_003426D8.flags |= 0x10;
    func_0BBC70(&D_003426D8);
    {
        unsigned int column;

        for (column = D_0022F4F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_138DB8(item);
            unsigned int row;

            for (row = 0; row < D_003426B0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_138DB0)(item, row)) {
                        func_0BB900(&D_003426D8, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0BB860(&D_003426D8, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0BBA08(&D_003426D8, selected);
}
