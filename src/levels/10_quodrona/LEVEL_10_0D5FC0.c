/* RAC5 role
 * Symbol: func_0D5FC0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_003361D8 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_00223780 is 24.
 * Evidence: func_133C38, func_133C48 and func_133C30 read one item (level
 *   count, first index and a value for one row) and func_0BB588 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_003361B0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0D5FC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0D5FC0 */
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

extern Host *D_0020DA74;
extern int D_0020DA78;
extern Grid D_003361D8;
extern const unsigned int D_003361B0;
extern const int D_00223780;

extern int func_0AF820(int id, Rect *rect, float f);
extern int func_0BAB48(Grid *grid, unsigned int index, int slot, int value);
extern int func_0BABE8(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0BACE0(Grid *grid, unsigned int a, unsigned int b);
extern int func_0BACF0(Grid *grid, unsigned int index);
extern int func_0BADC0(Grid *grid, int a, int b);
extern int func_0BAE60(Grid *grid, int a, int b, int c);
extern int func_0BAF58(Grid *grid);
extern int func_0BB1C0(Grid *grid, int a, int b);
extern int func_0BB1D8(Grid *grid, short x, short y, short width, short height);
extern int func_0BB588(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_133C30(void);
extern unsigned int func_133C38(Item *item);
extern unsigned int func_133C48(void);
extern int func_133C60(Item *item);
extern int func_133CB0(void);
extern int func_133CB8(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_0020DA74, column);
}

void func_0D5FC0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_0020DA74->column_count;
    Rect rect;

    func_0BAE60(&D_003361D8, D_0020DA78, 0x20800, 0);
    selected = 0;
    func_0AF820(0x1CD, &rect, 0.0f);
    func_0BB1D8(&D_003361D8, rect.x, rect.y, rect.width, rect.height);
    func_0BB1C0(&D_003361D8, 0x1D4, 0x1D3);
    func_0BACE0(&D_003361D8, 0x40602020, 0xFFB07050);
    func_0BADC0(&D_003361D8, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_003361B0; row++) {
            unsigned int column;

            for (column = D_00223780 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_133C38(item)) {
                    int id = ((unsigned int (*)(Item *item))func_133C48)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_133C30)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_133CB0)(D_0020DA74, func_133C60(item), row))
                            selected = count;
                        func_0BB588(&D_003361D8, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_003361B0; row++) {
            unsigned int column;

            for (column = D_00223780 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_133C38(item)) {
                    int id = ((unsigned int (*)(Item *item))func_133C48)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_133C30)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_133CB8)(D_0020DA74)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_133CB0)(D_0020DA74, func_133C60(item), row))
                                selected = count;
                        }
                        func_0BB588(&D_003361D8, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_00223780 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_133C48)(item);
            unsigned int levels = func_133C38(item);
            unsigned int row;

            for (row = 0; row < D_003361B0; row++) {
                if (row >= levels)
                    func_0BB588(&D_003361D8, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_133C30)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_003361D8.flags |= 0x10;
    func_0BAF58(&D_003361D8);
    {
        unsigned int column;

        for (column = D_00223780 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_133C38(item);
            unsigned int row;

            for (row = 0; row < D_003361B0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_133C30)(item, row)) {
                        func_0BABE8(&D_003361D8, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0BAB48(&D_003361D8, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0BACF0(&D_003361D8, selected);
}
