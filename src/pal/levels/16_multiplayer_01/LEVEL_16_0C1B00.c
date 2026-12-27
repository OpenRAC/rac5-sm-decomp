/* RAC5 role
 * Symbol: func_0C1B00
 * Name: BuildModShopPanel
 * Kind: inferred
 * Subsystem: Frontend / Shop
 * Confidence: medium
 * Behavior: Resets the panel D_0027AB98 and two flags, then visits every
 *   owned entry of the save data. For each valid one it tests the 43 items
 *   against its three slots, collects item number, price and name of those not
 *   yet installed, and appends one panel record when any was found; it notes
 *   whether anything is offered and whether the player's currency covers one
 *   of the prices. Finally it reads the panel rectangles from the layout table
 *   and passes them to the panel.
 * Evidence: func_0224D0 matches an item to a gadget slot, func_022660 tests
 *   an installed slot, func_022400 returns an item record and func_0C89F0
 *   appends a 64-byte record to the panel. The compared save field at 0x1C68
 *   is taken to be the currency because prices are compared with it; the names
 *   of the items are unknown.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C2858
 */

/* LEVEL_16.REL:0x0C2858 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    int x, y, right, bottom;
} Rect;

typedef struct {
    int values[3];
} Triple;

typedef struct {
    char pad00[0x14];
    int name;
    int price;
} ItemInfo;

typedef struct {
    char pad00[0x18];
    int label;
} WeaponInfo;

typedef struct {
    char pad0000[0x80];
    int owned[25];
    unsigned int ownedCount;
    char pad00E8[0x1C68 - 0xE8];
    unsigned int bolts;
} SaveData;

typedef struct {
    char bytes[4];
} Panel;

extern unsigned int D_001B25A8;
extern Panel D_0027AB98;
extern unsigned char D_001B2498;
extern unsigned char D_001B249A;
extern SaveData *D_001A1AB4[1];
extern Triple D_001C93E0;

extern void *memset(void *destination, int value, unsigned int size);
extern int func_0C8940(Panel *panel, unsigned int flags);
extern int func_022890(int category, int selector);
extern int func_0224D0(int first, int second, unsigned int index, int fourth);
extern unsigned int func_0226F0(int item);
extern int func_022660(int category, int index, int selector);
extern ItemInfo *func_022400(int index);
extern WeaponInfo *func_022110(int index, int level);
extern int func_0C89F0(Panel *panel, int label, int icon0, int icon1, int icon2, unsigned int color, int name0, int name1, int name2, int category, int item0, int item1, int item2, int price0, int price1, int price2);
extern int func_0C8B80(Panel *panel);
extern int func_09CDF8(unsigned int id, Rect *out, float value);
extern void func_0C8608(Panel *panel, Rect *a, Rect *b, Rect *c, Rect *d, Rect *e, Rect *f, Rect *g, Rect *h, Rect *i);
extern void func_0C8818(Panel *panel, Rect *rect);
extern int func_096D70(Rect *rect);
extern void func_0C8840(Panel *panel, int width, int margin);
extern void func_0C8860(Panel *panel, float spacing);

void func_0C1B00(void)
{
    unsigned int i;

    func_0C8940(&D_0027AB98, D_001B25A8);
    D_001B2498 = 0;
    D_001B249A = 0;
    for (i = 0; i < D_001A1AB4[0]->ownedCount; i++) {
        int category = D_001A1AB4[0]->owned[i];

        if (func_022890(category, -1)) {
            char items[3];
            int prices[3];
            Triple names;
            int found = 0;

            memset(items, 0, sizeof(items));
            memset(prices, 0, sizeof(prices));
            names = D_001C93E0;
            {
                unsigned int item;

                for (item = 0; item < 43; item++) {
                    unsigned int slot;

                    for (slot = 0; slot < 3; slot++) {
                        if (func_0224D0(category, item, slot, -1) && func_0226F0(item) && !func_022660(category, item, -1)) {
                            items[slot] = item;
                            prices[slot] = func_022400((char)item)->price;
                            names.values[slot] = func_022400(items[slot])->name;
                            if (D_001A1AB4[0]->bolts >= (unsigned int)prices[slot])
                                D_001B249A = 1;
                            D_001B2498 = 1;
                            found = 1;
                        }
                    }
                }
            }
            if (found) {
                func_0C89F0(&D_0027AB98, func_022110(category, -1)->label, items[0] ? 0x3B : 0, items[1] ? 0x3C : 0, items[2] ? 0x3D : 0, 0xFFFFFFFF,
                            names.values[0], names.values[1], names.values[2], category, items[0], items[1], items[2], prices[0], prices[1], prices[2]);
            }
        }
    }
    func_0C8B80(&D_0027AB98);
    {
        Rect a, b, c, d, e, f, g, h, k;

        func_09CDF8(0x227, &a, 0.0f);
        func_09CDF8(0x228, &b, 0.0f);
        func_09CDF8(0x22B, &c, 0.0f);
        func_09CDF8(0x22C, &d, 0.0f);
        func_09CDF8(0x22D, &e, 0.0f);
        func_09CDF8(0x226, &f, 0.0f);
        func_09CDF8(0x22B, &g, 0.0f);
        func_09CDF8(0x22C, &h, 0.0f);
        func_09CDF8(0x22D, &k, 0.0f);
        func_0C8608(&D_0027AB98, &a, &b, &c, &d, &e, &f, &g, &h, &k);
        func_09CDF8(0x229, &a, 0.0f);
        func_0C8818(&D_0027AB98, &a);
        func_09CDF8(0x226, &a, 0.0f);
        func_0C8840(&D_0027AB98, func_096D70(&a), 0x10);
        func_0C8860(&D_0027AB98, (8.0f * STEP));
    }
}
