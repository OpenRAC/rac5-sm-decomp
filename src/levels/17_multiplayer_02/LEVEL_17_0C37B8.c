/* RAC5 role
 * Symbol: func_0C37B8
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_0026C158 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_001C3920 is 24.
 * Evidence: func_125250, func_125260 and func_125248 read one item (level
 *   count, first index and a value for one row) and func_0A87D0 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_0026C130
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0C37B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0C37B8 */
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

extern Host *D_001A5F24;
extern int D_001A5F28;
extern Grid D_0026C158;
extern const unsigned int D_0026C130;
extern const int D_001C3920;

extern int func_09C2F0(int id, Rect *rect, float f);
extern int func_0A7D90(Grid *grid, unsigned int index, int slot, int value);
extern int func_0A7E30(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0A7F28(Grid *grid, unsigned int a, unsigned int b);
extern int func_0A7F38(Grid *grid, unsigned int index);
extern int func_0A8008(Grid *grid, int a, int b);
extern int func_0A80A8(Grid *grid, int a, int b, int c);
extern int func_0A81A0(Grid *grid);
extern int func_0A8408(Grid *grid, int a, int b);
extern int func_0A8420(Grid *grid, short x, short y, short width, short height);
extern int func_0A87D0(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_125248(void);
extern unsigned int func_125250(Item *item);
extern unsigned int func_125260(void);
extern int func_125278(Item *item);
extern int func_1252E8(void);
extern int func_1252F0(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001A5F24, column);
}

void func_0C37B8(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001A5F24->column_count;
    Rect rect;

    func_0A80A8(&D_0026C158, D_001A5F28, 0x20800, 0);
    selected = 0;
    func_09C2F0(0x1CD, &rect, 0.0f);
    func_0A8420(&D_0026C158, rect.x, rect.y, rect.width, rect.height);
    func_0A8408(&D_0026C158, 0x1D4, 0x1D3);
    func_0A7F28(&D_0026C158, 0x40602020, 0xFFB07050);
    func_0A8008(&D_0026C158, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_0026C130; row++) {
            unsigned int column;

            for (column = D_001C3920 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_125250(item)) {
                    int id = ((unsigned int (*)(Item *item))func_125260)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_125248)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1252E8)(D_001A5F24, func_125278(item), row))
                            selected = count;
                        func_0A87D0(&D_0026C158, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_0026C130; row++) {
            unsigned int column;

            for (column = D_001C3920 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_125250(item)) {
                    int id = ((unsigned int (*)(Item *item))func_125260)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_125248)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_1252F0)(D_001A5F24)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_1252E8)(D_001A5F24, func_125278(item), row))
                                selected = count;
                        }
                        func_0A87D0(&D_0026C158, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_001C3920 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_125260)(item);
            unsigned int levels = func_125250(item);
            unsigned int row;

            for (row = 0; row < D_0026C130; row++) {
                if (row >= levels)
                    func_0A87D0(&D_0026C158, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_125248)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_0026C158.flags |= 0x10;
    func_0A81A0(&D_0026C158);
    {
        unsigned int column;

        for (column = D_001C3920 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_125250(item);
            unsigned int row;

            for (row = 0; row < D_0026C130; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_125248)(item, row)) {
                        func_0A7E30(&D_0026C158, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0A7D90(&D_0026C158, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0A7F38(&D_0026C158, selected);
}
