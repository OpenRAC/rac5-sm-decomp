/* RAC5 role
 * Symbol: func_0C30C0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_00282998 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00177C70 is 24.
 * Evidence: func_10D290, func_10D2A0 and func_10D288 read one item (level
 *   count, first index and a value for one row) and func_0A86E8 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_00282970
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0C30C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0C30C0 */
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

extern Host *D_00163DF4;
extern int D_00163DF8;
extern Grid D_00282998;
extern const unsigned int D_00282970;
extern const int D_00177C70;

extern int func_09CD18(int id, Rect *rect, float f);
extern int func_0A7CA8(Grid *grid, unsigned int index, int slot, int value);
extern int func_0A7D48(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0A7E40(Grid *grid, unsigned int a, unsigned int b);
extern int func_0A7E50(Grid *grid, unsigned int index);
extern int func_0A7F20(Grid *grid, int a, int b);
extern int func_0A7FC0(Grid *grid, int a, int b, int c);
extern int func_0A80B8(Grid *grid);
extern int func_0A8320(Grid *grid, int a, int b);
extern int func_0A8338(Grid *grid, short x, short y, short width, short height);
extern int func_0A86E8(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_10D288(void);
extern unsigned int func_10D290(Item *item);
extern unsigned int func_10D2A0(void);
extern int func_10D2B8(Item *item);
extern int func_10D320(void);
extern int func_10D328(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_00163DF4, column);
}

void func_0C30C0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_00163DF4->column_count;
    Rect rect;

    func_0A7FC0(&D_00282998, D_00163DF8, 0x20800, 0);
    selected = 0;
    func_09CD18(0x1CD, &rect, 0.0f);
    func_0A8338(&D_00282998, rect.x, rect.y, rect.width, rect.height);
    func_0A8320(&D_00282998, 0x1D4, 0x1D3);
    func_0A7E40(&D_00282998, 0x40602020, 0xFFB07050);
    func_0A7F20(&D_00282998, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_00282970; row++) {
            unsigned int column;

            for (column = D_00177C70 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_10D290(item)) {
                    int id = ((unsigned int (*)(Item *item))func_10D2A0)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_10D288)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_10D320)(D_00163DF4, func_10D2B8(item), row))
                            selected = count;
                        func_0A86E8(&D_00282998, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_00282970; row++) {
            unsigned int column;

            for (column = D_00177C70 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_10D290(item)) {
                    int id = ((unsigned int (*)(Item *item))func_10D2A0)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_10D288)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_10D328)(D_00163DF4)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_10D320)(D_00163DF4, func_10D2B8(item), row))
                                selected = count;
                        }
                        func_0A86E8(&D_00282998, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00177C70 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_10D2A0)(item);
            unsigned int levels = func_10D290(item);
            unsigned int row;

            for (row = 0; row < D_00282970; row++) {
                if (row >= levels)
                    func_0A86E8(&D_00282998, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_10D288)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_00282998.flags |= 0x10;
    func_0A80B8(&D_00282998);
    {
        unsigned int column;

        for (column = D_00177C70 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_10D290(item);
            unsigned int row;

            for (row = 0; row < D_00282970; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_10D288)(item, row)) {
                        func_0A7D48(&D_00282998, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0A7CA8(&D_00282998, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0A7E50(&D_00282998, selected);
}
