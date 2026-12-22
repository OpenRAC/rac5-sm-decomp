/* RAC5 role
 * Symbol: func_0D4B80
 * Name: FillLevelGrid
 * Kind: descriptive
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Fills the menu grid at D_0032CDD8 with the levels of every
 *   column of the menu host. It lays out the area, then adds the open levels
 *   row by row, then the levels up to one past the last that carry a lock
 *   value, then the empty cells of every column. Cells past the end that have
 *   no lock value are drawn gray and disabled. The entry that matches the
 *   host's current column and row becomes the selected one. The first two
 *   columns are skipped when D_0021A7F0 is 24.
 * Evidence: func_135DB8, func_135DC8 and func_135DB0 read one item (level
 *   count, first index and a value for one row) and func_0BA240 adds a grid
 *   entry. Another accepted function of the menu sets the row count D_0032CDB0
 *   to 4 or 5 from the same test against 24. The meaning of the lock value is
 *   inferred only from the disabled entries.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0D4B80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0D4B80 */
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

extern Host *D_00204A74;
extern int D_00204A78;
extern Grid D_0032CDD8;
extern const unsigned int D_0032CDB0;
extern const int D_0021A7F0;

extern int func_0AE708(int id, Rect *rect, float f);
extern int func_0B9800(Grid *grid, unsigned int index, int slot, int value);
extern int func_0B98A0(Grid *grid, int index, int slot, unsigned int a, unsigned int b, unsigned int c, int d);
extern int func_0B9998(Grid *grid, unsigned int a, unsigned int b);
extern int func_0B99A8(Grid *grid, unsigned int index);
extern int func_0B9A78(Grid *grid, int a, int b);
extern int func_0B9B18(Grid *grid, int a, int b, int c);
extern int func_0B9C10(Grid *grid);
extern int func_0B9E78(Grid *grid, int a, int b);
extern int func_0B9E90(Grid *grid, short x, short y, short width, short height);
extern int func_0BA240(Grid *grid, int id, int row, Item *item, int enabled, int locked, int c, int d, unsigned int e);
extern int func_135DB0(void);
extern unsigned int func_135DB8(Item *item);
extern unsigned int func_135DC8(void);
extern int func_135DE0(Item *item);
extern int func_135E40(void);
extern int func_135E48(void);

static __inline__ Item **ItemAt(Host *host, int index)
{
    return &host->items[index];
}

static __inline__ Item *GetItem(unsigned int column)
{
    return *ItemAt(D_00204A74, column);
}

void func_0D4B80(void)
{
    int selected;
    int count = 0;
    unsigned int columns = D_00204A74->column_count;
    Rect rect;

    func_0B9B18(&D_0032CDD8, D_00204A78, 0x20800, 0);
    selected = 0;
    func_0AE708(0x1CD, &rect, 0.0f);
    func_0B9E90(&D_0032CDD8, rect.x, rect.y, rect.width, rect.height);
    func_0B9E78(&D_0032CDD8, 0x1D4, 0x1D3);
    func_0B9998(&D_0032CDD8, 0x40602020, 0xFFB07050);
    func_0B9A78(&D_0032CDD8, 1, 1);
    {
        unsigned int row;

        for (row = 0; row < D_0032CDB0; row++) {
            unsigned int column;

            for (column = D_0021A7F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row < func_135DB8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_135DC8)(item) + row;

                    if (!((int (*)(Item *item, unsigned int row))func_135DB0)(item, row)) {
                        if (((int (*)(Host *host, unsigned char column, unsigned char row))func_135E40)(D_00204A74, func_135DE0(item), row))
                            selected = count;
                        func_0BA240(&D_0032CDD8, id, row, item, 1, 0, 0, 0, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int row;

        for (row = 0; row < D_0032CDB0; row++) {
            unsigned int column;

            for (column = D_0021A7F0 == 24 ? 2 : 0; column < columns; column++) {
                Item *item = GetItem(column);

                if (row <= func_135DB8(item)) {
                    int id = ((unsigned int (*)(Item *item))func_135DC8)(item) + row;
                    int locked = ((int (*)(Item *item, unsigned int row))func_135DB0)(item, row);

                    if (locked) {
                        if (((int (*)(Host *host))func_135E48)(D_00204A74)) {
                            if (((int (*)(Host *host, unsigned char column, unsigned char row))func_135E40)(D_00204A74, func_135DE0(item), row))
                                selected = count;
                        }
                        func_0BA240(&D_0032CDD8, id, row, item, 1, locked, 0, 14, 0xFFFFFFFF);
                        count++;
                    }
                }
            }
        }
    }
    {
        unsigned int column;

        for (column = D_0021A7F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int id = ((unsigned int (*)(Item *item))func_135DC8)(item);
            unsigned int levels = func_135DB8(item);
            unsigned int row;

            for (row = 0; row < D_0032CDB0; row++) {
                if (row >= levels)
                    func_0BA240(&D_0032CDD8, id + row, row, item, 0, ((int (*)(Item *item, unsigned int row))func_135DB0)(item, row), 0, 0, 0xFFFFFFFF);
            }
        }
    }
    D_0032CDD8.flags |= 0x10;
    func_0B9C10(&D_0032CDD8);
    {
        unsigned int column;

        for (column = D_0021A7F0 == 24 ? 2 : 0; column < columns; column++) {
            Item *item = GetItem(column);
            unsigned int levels = func_135DB8(item);
            unsigned int row;

            for (row = 0; row < D_0032CDB0; row++) {
                if (row >= levels) {
                    if (!((int (*)(Item *item, unsigned int row))func_135DB0)(item, row)) {
                        func_0B98A0(&D_0032CDD8, count, 0, 0xFF808080, 0xFF808080, 0xFF808080, 0);
                        func_0B9800(&D_0032CDD8, count, 0, 1);
                    }
                    count++;
                }
            }
        }
    }
    func_0B99A8(&D_0032CDD8, selected);
}
