/* RAC5 role
 * Symbol: func_0DFB38
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_0037C058 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00264470 is 24.
 * Evidence: func_154790, func_1547F0 and func_153FF8 read one item (level
 *   count, first index and a value for one row) and func_0C5130 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_0037C030
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0DFB38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0DFB38 */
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

extern Host *D_0024D934;
extern int D_0024D938;
extern Grid D_0037C058;
extern const unsigned int D_0037C030;
extern const int D_00264470;

extern int func_0B9040(int id, Rect *rect, float f);
extern int func_0C46F0(Grid *grid, unsigned int index, int slot, int value);
extern int func_0C4790(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0C4888(Grid *grid, unsigned int a, unsigned int b);
extern int func_0C4898(Grid *grid, unsigned int index);
extern int func_0C4968(Grid *grid, int a, int b);
extern int func_0C4A08(Grid *grid, int a, int b, int c);
extern int func_0C4B00(Grid *grid);
extern int func_0C4D68(Grid *grid, int a, int b);
extern int func_0C4D80(Grid *grid, short x, short y, short width, short height);
extern int func_0C5130(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_153FF8(Item *item, unsigned int row);
extern unsigned int func_154790(Item *item);
extern unsigned int func_1547F0(Item *item);
extern int func_154970(Item *item);
extern long long func_16C2C8(Host *host, unsigned char column, unsigned char row);
extern int func_16C2B8(Host *host);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_0024D934, column);
}

void func_0DFB38(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_0024D934->column_count;
    Rect rect;

    func_0C4A08(&D_0037C058, D_0024D938, 0x20800, 0);
    selected = 0;
    func_0B9040(0x1CD, &rect, 0.0f);
    func_0C4D80(&D_0037C058, rect.x, rect.y, rect.width, rect.height);
    func_0C4D68(&D_0037C058, 0x1D4, 0x1D3);
    func_0C4888(&D_0037C058, 0x40602020, 0xFFB07050);
    func_0C4968(&D_0037C058, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_0037C030; row++) {
            unsigned int column;

            for (column = D_00264470 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_154790(item)) {
                    int id = func_1547F0(item) + row;

                    if (!func_153FF8(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_16C2C8)(D_0024D934, func_154970(item), row))
                            selected = count;
                        func_0C5130(&D_0037C058, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_0037C030; row++) {
            unsigned int column;

            for (column = D_00264470 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_154790(item)) {
                    int id = func_1547F0(item) + row;
                    int locked = func_153FF8(item, row);

                    if (locked) {
                        if (func_16C2B8(D_0024D934)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_16C2C8)(D_0024D934, func_154970(item), row))
                                selected = count;
                        }
                        func_0C5130(&D_0037C058, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00264470 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = func_1547F0(item);
            unsigned int levels = func_154790(item);
            unsigned int row;

            for (row = 0; row < D_0037C030; row++) {
                if (row >= levels)
                    func_0C5130(&D_0037C058, id + row, row, item, 0, func_153FF8(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_0037C058.flags |= 0x10;
    func_0C4B00(&D_0037C058);
    {
        unsigned int column;

        for (column = D_00264470 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_154790(item);
            unsigned int row;

            for (row = 0; row < D_0037C030; row++) {
                if (row >= levels) {
                    if (!func_153FF8(item, row)) {
                        func_0C4790(&D_0037C058, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0C46F0(&D_0037C058, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0C4898(&D_0037C058, selected);
}
