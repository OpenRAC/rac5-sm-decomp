/* RAC5 role
 * Symbol: func_0DB510
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_003442D8 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_0022F770 is 24.
 * Evidence: func_13C168, func_13C178 and func_13C160 read one item (level
 *   count, first index and a value for one row) and func_0C0B50 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_003442B0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0DB510; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0DB510 */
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

extern Host *D_00219A34;
extern int D_00219A38;
extern Grid D_003442D8;
extern const unsigned int D_003442B0;
extern const int D_0022F770;

extern int func_0B5018(int id, Rect *rect, float f);
extern int func_0C0110(Grid *grid, unsigned int index, int slot, int value);
extern int func_0C01B0(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0C02A8(Grid *grid, unsigned int a, unsigned int b);
extern int func_0C02B8(Grid *grid, unsigned int index);
extern int func_0C0388(Grid *grid, int a, int b);
extern int func_0C0428(Grid *grid, int a, int b, int c);
extern int func_0C0520(Grid *grid);
extern int func_0C0788(Grid *grid, int a, int b);
extern int func_0C07A0(Grid *grid, short x, short y, short width, short height);
extern int func_0C0B50(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_13C160(void);
extern unsigned int func_13C168(Item *item);
extern unsigned int func_13C178(void);
extern int func_13C190(Item *item);
extern int func_13C1E8(void);
extern int func_13C1F0(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_00219A34, column);
}

void func_0DB510(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_00219A34->column_count;
    Rect rect;

    func_0C0428(&D_003442D8, D_00219A38, 0x20800, 0);
    selected = 0;
    func_0B5018(0x1CD, &rect, 0.0f);
    func_0C07A0(&D_003442D8, rect.x, rect.y, rect.width, rect.height);
    func_0C0788(&D_003442D8, 0x1D4, 0x1D3);
    func_0C02A8(&D_003442D8, 0x40602020, 0xFFB07050);
    func_0C0388(&D_003442D8, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_003442B0; row++) {
            unsigned int column;

            for (column = D_0022F770 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_13C168(item)) {
                    int id = ((unsigned int (*)(Item *item))func_13C178)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_13C160)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_13C1E8)(D_00219A34, func_13C190(item), row))
                            selected = count;
                        func_0C0B50(&D_003442D8, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_003442B0; row++) {
            unsigned int column;

            for (column = D_0022F770 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_13C168(item)) {
                    int id = ((unsigned int (*)(Item *item))func_13C178)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_13C160)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_13C1F0)(D_00219A34)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_13C1E8)(D_00219A34, func_13C190(item), row))
                                selected = count;
                        }
                        func_0C0B50(&D_003442D8, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_0022F770 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_13C178)(item);
            unsigned int levels = func_13C168(item);
            unsigned int row;

            for (row = 0; row < D_003442B0; row++) {
                if (row >= levels)
                    func_0C0B50(&D_003442D8, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_13C160)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_003442D8.flags |= 0x10;
    func_0C0520(&D_003442D8);
    {
        unsigned int column;

        for (column = D_0022F770 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_13C168(item);
            unsigned int row;

            for (row = 0; row < D_003442B0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_13C160)(item, row)) {
                        func_0C01B0(&D_003442D8, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0C0110(&D_003442D8, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0C02B8(&D_003442D8, selected);
}
