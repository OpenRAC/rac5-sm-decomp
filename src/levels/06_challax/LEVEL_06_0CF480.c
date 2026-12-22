/* RAC5 role
 * Symbol: func_0CF480
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_00319B58 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00209670 is 24.
 * Evidence: func_12C488, func_12C498 and func_12C480 read one item (level
 *   count, first index and a value for one row) and func_0B4B40 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_00319B30
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0CF480; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0CF480 */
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

extern Host *D_001F3974;
extern int D_001F3978;
extern Grid D_00319B58;
extern const unsigned int D_00319B30;
extern const int D_00209670;

extern int func_0A8ED8(int id, Rect *rect, float f);
extern int func_0B4100(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B41A0(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B4298(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B42A8(Grid *grid, unsigned int index);
extern int func_0B4378(Grid *grid, int a, int b);
extern int func_0B4418(Grid *grid, int a, int b, int c);
extern int func_0B4510(Grid *grid);
extern int func_0B4778(Grid *grid, int a, int b);
extern int func_0B4790(Grid *grid, short x, short y, short width, short height);
extern int func_0B4B40(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_12C480(void);
extern unsigned int func_12C488(Item *item);
extern unsigned int func_12C498(void);
extern int func_12C4B0(Item *item);
extern int func_12C508(void);
extern int func_12C510(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001F3974, column);
}

void func_0CF480(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001F3974->column_count;
    Rect rect;

    func_0B4418(&D_00319B58, D_001F3978, 0x20800, 0);
    selected = 0;
    func_0A8ED8(0x1CD, &rect, 0.0f);
    func_0B4790(&D_00319B58, rect.x, rect.y, rect.width, rect.height);
    func_0B4778(&D_00319B58, 0x1D4, 0x1D3);
    func_0B4298(&D_00319B58, 0x40602020, 0xFFB07050);
    func_0B4378(&D_00319B58, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_00319B30; row++) {
            unsigned int column;

            for (column = D_00209670 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_12C488(item)) {
                    int id = ((unsigned int (*)(Item *item))func_12C498)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_12C480)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_12C508)(D_001F3974, func_12C4B0(item), row))
                            selected = count;
                        func_0B4B40(&D_00319B58, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_00319B30; row++) {
            unsigned int column;

            for (column = D_00209670 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_12C488(item)) {
                    int id = ((unsigned int (*)(Item *item))func_12C498)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_12C480)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_12C510)(D_001F3974)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_12C508)(D_001F3974, func_12C4B0(item), row))
                                selected = count;
                        }
                        func_0B4B40(&D_00319B58, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00209670 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_12C498)(item);
            unsigned int levels = func_12C488(item);
            unsigned int row;

            for (row = 0; row < D_00319B30; row++) {
                if (row >= levels)
                    func_0B4B40(&D_00319B58, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_12C480)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_00319B58.flags |= 0x10;
    func_0B4510(&D_00319B58);
    {
        unsigned int column;

        for (column = D_00209670 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_12C488(item);
            unsigned int row;

            for (row = 0; row < D_00319B30; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_12C480)(item, row)) {
                        func_0B41A0(&D_00319B58, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B4100(&D_00319B58, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B42A8(&D_00319B58, selected);
}
