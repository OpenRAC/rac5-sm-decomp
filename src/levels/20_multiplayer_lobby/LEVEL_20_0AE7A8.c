/* RAC5 role
 * Symbol: func_0AE7A8
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_0019E698 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00131510 is 24.
 * Evidence: func_0F78F8, func_0F7908 and func_0F78F0 read one item (level
 *   count, first index and a value for one row) and func_0937C0 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_0019E670
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0AE7A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0AE7A8 */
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

extern Host *D_00115004;
extern int D_00115008;
extern Grid D_0019E698;
extern const unsigned int D_0019E670;
extern const int D_00131510;

extern int func_0874F0(int id, Rect *rect, float f);
extern int func_092D80(Grid *grid, unsigned int index, int slot, int value);
extern int func_092E20(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_092F18(Grid *grid, unsigned int a, unsigned int b);
extern int func_092F28(Grid *grid, unsigned int index);
extern int func_092FF8(Grid *grid, int a, int b);
extern int func_093098(Grid *grid, int a, int b, int c);
extern int func_093190(Grid *grid);
extern int func_0933F8(Grid *grid, int a, int b);
extern int func_093410(Grid *grid, short x, short y, short width, short height);
extern int func_0937C0(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_0F78F0(void);
extern unsigned int func_0F78F8(Item *item);
extern unsigned int func_0F7908(void);
extern int func_0F7920(Item *item);
extern int func_0F7970(void);
extern int func_0F7978(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_00115004, column);
}

void func_0AE7A8(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_00115004->column_count;
    Rect rect;

    func_093098(&D_0019E698, D_00115008, 0x20800, 0);
    selected = 0;
    func_0874F0(0x1CD, &rect, 0.0f);
    func_093410(&D_0019E698, rect.x, rect.y, rect.width, rect.height);
    func_0933F8(&D_0019E698, 0x1D4, 0x1D3);
    func_092F18(&D_0019E698, 0x40602020, 0xFFB07050);
    func_092FF8(&D_0019E698, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_0019E670; row++) {
            unsigned int column;

            for (column = D_00131510 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_0F78F8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_0F7908)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_0F78F0)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_0F7970)(D_00115004, func_0F7920(item), row))
                            selected = count;
                        func_0937C0(&D_0019E698, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_0019E670; row++) {
            unsigned int column;

            for (column = D_00131510 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_0F78F8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_0F7908)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_0F78F0)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_0F7978)(D_00115004)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_0F7970)(D_00115004, func_0F7920(item), row))
                                selected = count;
                        }
                        func_0937C0(&D_0019E698, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00131510 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_0F7908)(item);
            unsigned int levels = func_0F78F8(item);
            unsigned int row;

            for (row = 0; row < D_0019E670; row++) {
                if (row >= levels)
                    func_0937C0(&D_0019E698, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_0F78F0)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_0019E698.flags |= 0x10;
    func_093190(&D_0019E698);
    {
        unsigned int column;

        for (column = D_00131510 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_0F78F8(item);
            unsigned int row;

            for (row = 0; row < D_0019E670; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_0F78F0)(item, row)) {
                        func_092E20(&D_0019E698, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_092D80(&D_0019E698, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_092F28(&D_0019E698, selected);
}
