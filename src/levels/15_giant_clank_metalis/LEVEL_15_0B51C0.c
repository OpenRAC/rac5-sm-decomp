/* RAC5 role
 * Symbol: func_0B51C0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_00244618 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_0016EF70 is 24.
 * Evidence: func_0F4C88, func_0F4C98 and func_0F4C80 read one item (level
 *   count, first index and a value for one row) and func_09A888 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_002445F0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0B51C0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0B51C0 */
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

extern Host *D_001596F4;
extern int D_001596F8;
extern Grid D_00244618;
extern const unsigned int D_002445F0;
extern const int D_0016EF70;

extern int func_08EFD0(int id, Rect *rect, float f);
extern int func_099E48(Grid *grid, unsigned int index, int slot, int value);
extern int func_099EE8(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_099FE0(Grid *grid, unsigned int a, unsigned int b);
extern int func_099FF0(Grid *grid, unsigned int index);
extern int func_09A0C0(Grid *grid, int a, int b);
extern int func_09A160(Grid *grid, int a, int b, int c);
extern int func_09A258(Grid *grid);
extern int func_09A4C0(Grid *grid, int a, int b);
extern int func_09A4D8(Grid *grid, short x, short y, short width, short height);
extern int func_09A888(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_0F4C80(void);
extern unsigned int func_0F4C88(Item *item);
extern unsigned int func_0F4C98(void);
extern int func_0F4CB0(Item *item);
extern int func_0F4D10(void);
extern int func_0F4D18(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001596F4, column);
}

void func_0B51C0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001596F4->column_count;
    Rect rect;

    func_09A160(&D_00244618, D_001596F8, 0x20800, 0);
    selected = 0;
    func_08EFD0(0x1CD, &rect, 0.0f);
    func_09A4D8(&D_00244618, rect.x, rect.y, rect.width, rect.height);
    func_09A4C0(&D_00244618, 0x1D4, 0x1D3);
    func_099FE0(&D_00244618, 0x40602020, 0xFFB07050);
    func_09A0C0(&D_00244618, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_002445F0; row++) {
            unsigned int column;

            for (column = D_0016EF70 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_0F4C88(item)) {
                    int id = ((unsigned int (*)(Item *item))func_0F4C98)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_0F4C80)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_0F4D10)(D_001596F4, func_0F4CB0(item), row))
                            selected = count;
                        func_09A888(&D_00244618, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_002445F0; row++) {
            unsigned int column;

            for (column = D_0016EF70 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_0F4C88(item)) {
                    int id = ((unsigned int (*)(Item *item))func_0F4C98)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_0F4C80)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_0F4D18)(D_001596F4)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_0F4D10)(D_001596F4, func_0F4CB0(item), row))
                                selected = count;
                        }
                        func_09A888(&D_00244618, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_0016EF70 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_0F4C98)(item);
            unsigned int levels = func_0F4C88(item);
            unsigned int row;

            for (row = 0; row < D_002445F0; row++) {
                if (row >= levels)
                    func_09A888(&D_00244618, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_0F4C80)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_00244618.flags |= 0x10;
    func_09A258(&D_00244618);
    {
        unsigned int column;

        for (column = D_0016EF70 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_0F4C88(item);
            unsigned int row;

            for (row = 0; row < D_002445F0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_0F4C80)(item, row)) {
                        func_099EE8(&D_00244618, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_099E48(&D_00244618, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_099FF0(&D_00244618, selected);
}
