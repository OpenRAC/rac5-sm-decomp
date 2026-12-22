/* RAC5 role
 * Symbol: func_0CE4D0
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_002F8C98 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_001EB570 is 24.
 * Evidence: func_138DC8, func_138E28 and func_138630 read one item (level
 *   count, first index and a value for one row) and func_0B3AD0 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_002F8C70
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0CE4D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0CE4D0 */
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

extern Host *D_001D56F4;
extern int D_001D56F8;
extern Grid D_002F8C98;
extern const unsigned int D_002F8C70;
extern const int D_001EB570;

extern int func_0A7F80(int id, Rect *rect, float f);
extern int func_0B3090(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B3130(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B3228(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B3238(Grid *grid, unsigned int index);
extern int func_0B3308(Grid *grid, int a, int b);
extern int func_0B33A8(Grid *grid, int a, int b, int c);
extern int func_0B34A0(Grid *grid);
extern int func_0B3708(Grid *grid, int a, int b);
extern int func_0B3720(Grid *grid, short x, short y, short width, short height);
extern int func_0B3AD0(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_138630(Item *item, unsigned int row);
extern unsigned int func_138DC8(Item *item);
extern unsigned int func_138E28(Item *item);
extern int func_138FA8(Item *item);
extern long long func_14D2B8(Host *host, unsigned char column, unsigned char row);
extern int func_14D2A8(Host *host);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_001D56F4, column);
}

void func_0CE4D0(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_001D56F4->column_count;
    Rect rect;

    func_0B33A8(&D_002F8C98, D_001D56F8, 0x20800, 0);
    selected = 0;
    func_0A7F80(0x1CD, &rect, 0.0f);
    func_0B3720(&D_002F8C98, rect.x, rect.y, rect.width, rect.height);
    func_0B3708(&D_002F8C98, 0x1D4, 0x1D3);
    func_0B3228(&D_002F8C98, 0x40602020, 0xFFB07050);
    func_0B3308(&D_002F8C98, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_002F8C70; row++) {
            unsigned int column;

            for (column = D_001EB570 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_138DC8(item)) {
                    int id = func_138E28(item) + row;

                    if (!func_138630(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_14D2B8)(D_001D56F4, func_138FA8(item), row))
                            selected = count;
                        func_0B3AD0(&D_002F8C98, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_002F8C70; row++) {
            unsigned int column;

            for (column = D_001EB570 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_138DC8(item)) {
                    int id = func_138E28(item) + row;
                    int locked = func_138630(item, row);

                    if (locked) {
                        if (func_14D2A8(D_001D56F4)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_14D2B8)(D_001D56F4, func_138FA8(item), row))
                                selected = count;
                        }
                        func_0B3AD0(&D_002F8C98, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_001EB570 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = func_138E28(item);
            unsigned int levels = func_138DC8(item);
            unsigned int row;

            for (row = 0; row < D_002F8C70; row++) {
                if (row >= levels)
                    func_0B3AD0(&D_002F8C98, id + row, row, item, 0, func_138630(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_002F8C98.flags |= 0x10;
    func_0B34A0(&D_002F8C98);
    {
        unsigned int column;

        for (column = D_001EB570 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_138DC8(item);
            unsigned int row;

            for (row = 0; row < D_002F8C70; row++) {
                if (row >= levels) {
                    if (!func_138630(item, row)) {
                        func_0B3130(&D_002F8C98, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B3090(&D_002F8C98, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B3238(&D_002F8C98, selected);
}
