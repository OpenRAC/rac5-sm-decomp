/*
 * Rebuilds the item list and its display geometry for the current mode.
 *
 * 1424 of 1432 bytes with 322 different words at the level 16 link, first
 * at +0x18. Revisit the lifetimes of the mode and accumulation values in the
 * entry loops. The single-player counterpart also changes the cell kind
 * tested by the second loop of mode 9.
 */
typedef struct {
    char leading[0x3c];
    int kind;
    unsigned int owned;
    char remainder[0x10];
} Cell;

typedef struct {
    char leading[0x18];
    int label;
    unsigned int value;
    char middle[0x14];
    unsigned int scale;
    unsigned int limit;
    int flags;
} Item;

typedef struct {
    char leading[0x80];
    unsigned int ids[25];
    unsigned int count;
    char middle[0x1b80];
    unsigned int balance;
} ItemData;

typedef struct {
    float values[4];
} LayoutVector;

extern ItemData *D_001A1AB4;
extern unsigned char D_001B1348;
extern unsigned char D_001B134A;
extern unsigned char D_001B134B;
extern unsigned char D_001B1458[];
extern int D_0027AA20[];

extern int func_0C7B18(int *list, unsigned int flags);
extern int func_0C7BB0(int *list, int label, int type, int value,
                       int flags, int index, int group);
extern int func_022890(unsigned int id, int column);
extern int func_0228B8(int id, int column);
extern Cell *func_0220C8(unsigned int id, int column);
extern int func_022110(unsigned int id, int column);
extern int func_022928(unsigned int id);
extern int func_0229B0(unsigned int id);
extern int func_025E60(void);
extern int func_0AAE20(void);
extern unsigned int func_196D18(float value);
extern int func_0C7C78(void *list);
extern void func_09CDF8(int id, void *out, float offset);
extern void func_0C7978(void *list, LayoutVector *first, LayoutVector *second);
extern void func_0C79F0(void *list, LayoutVector *vector);
extern void func_0C7A18(void *list, int size);
extern void func_0C7A38(float *list, float scale);

void func_0BFF30(void)
{
    unsigned int total = 0;
    unsigned int id;
    Cell *cell;
    Item *item;
    LayoutVector first;
    LayoutVector second;

    func_0C7B18(D_0027AA20, (unsigned int)D_001B1458);
    D_001B1348 = 0;
    D_001B134A = 0;

    for (id = 0; id < 25; ++id) {
        unsigned int deficit;
        unsigned int scale;

        if (!func_022890(id, -1) || func_0228B8(id, -1) || id == 0)
            continue;
        cell = func_0220C8(id, -1);
        item = (Item *)func_022110(id, -1);
        if (!cell || !item || cell->owned == item->limit)
            continue;
        if (func_0AAE20() == 0x12 && id == 7)
            continue;

        deficit = cell->owned < item->limit ? item->limit - cell->owned : 0;
        scale = item->scale;
        if (func_0AAE20() == 0x12)
            scale = func_196D18((float)scale * 5.0f);
        total += deficit * scale;
    }
    if (total != 0) {
        func_0C7BB0(D_0027AA20, 13, 12, total, 1, 0, 1);
        D_001B1348 = 1;
        if (D_001A1AB4->balance >= total)
            D_001B134A = 1;
    }

    if (func_0AAE20() == 9) {
        unsigned int row;

        for (row = 0; row < D_001A1AB4->count; ++row) {
            int label;
            unsigned int value;

            id = D_001A1AB4->ids[row];
            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (!func_022928(id) || func_022890(id, -1) || !D_001B134B)
                continue;
            item = (Item *)func_022110(id, -1);
            value = ((Item *)func_022110(id, -1))->value;
            label = item->label;
            func_0C7BB0(D_0027AA20, label, 0, value, 0, id, 0);
            D_001B1348 = 1;
            item = (Item *)func_022110(id, -1);
            if (D_001A1AB4->balance >= item->value)
                D_001B134A = 1;
        }

        for (id = 2; id < 15; ++id) {
            cell = func_0220C8(id, -1);
            item = (Item *)func_022110(id, -1);
            if (cell->kind == 2 && func_025E60()) {
                func_0C7BB0(D_0027AA20, item->label, 0, item->value, 0, id, 2);
                D_001B1348 = 1;
                if (D_001A1AB4->balance >= item->value)
                    D_001B134A = 1;
            }
        }
    }

    for (id = 0; id < 25; ++id) {
        unsigned int deficit;
        unsigned int capacity;
        float scale;

        if (!func_022890(id, -1) || func_0228B8(id, -1) || !func_0229B0(id))
            continue;
        cell = func_0220C8(id, -1);
        item = (Item *)func_022110(id, -1);
        if (!cell || !item)
            continue;
        if (func_0AAE20() == 0x12 && id == 7)
            continue;
        if (cell->owned == item->limit)
            continue;

        deficit = item->limit - cell->owned;
        scale = (float)item->scale;
        if (func_0AAE20() == 0x12)
            scale *= 5.0f;
        capacity = func_196D18((float)D_001A1AB4->balance / scale);
        if (deficit < capacity)
            capacity = deficit;
        func_0C7BB0(D_0027AA20, item->label, 12, func_196D18(scale),
                    item->flags, id, 1);
        D_001B1348 = 1;
        if (capacity != 0)
            D_001B134A = 1;
    }

    func_0C7C78(D_0027AA20);
    func_09CDF8(0x2be, &first, 0.0f);
    func_09CDF8(0x2bf, &second, 0.0f);
    func_0C7978(D_0027AA20, &first, &second);
    func_09CDF8(0x2c0, &first, 0.0f);
    func_0C79F0(D_0027AA20, &first);
    func_0C7A18(D_0027AA20, 10);
    func_0C7A38((float *)D_0027AA20, 8.0f);
}
