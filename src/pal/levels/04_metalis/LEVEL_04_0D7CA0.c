/* RAC5 role
 * Symbol: func_0D7CA0
 * Name: BuildModShopPanel
 * Kind: inferred
 * Subsystem: Frontend / Shop
 * Confidence: medium
 * Behavior: Resets the panel D_00347318 and two flags, then visits every
 *   owned entry of the save data. For each valid one it tests the 43 items
 *   against its three slots, collects item number, price and name of those not
 *   yet installed, and appends one panel record when any was found; it notes
 *   whether anything is offered and whether the player's currency covers one
 *   of the prices. Finally it reads the panel rectangles from the layout table
 *   and passes them to the panel.
 * Evidence: func_024788 matches an item to a gadget slot, func_024918 tests
 *   an installed slot, func_0246B8 returns an item record and func_0DEBB8
 *   appends a 64-byte record to the panel. The compared save field at 0x1C68
 *   is taken to be the currency because prices are compared with it; the names
 *   of the items are unknown.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D8A88
 */

/* LEVEL_04.REL:0x0D8A88 */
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

extern unsigned int D_0021DBB8;
extern Panel D_00347318;
extern unsigned char D_0021DAA8;
extern unsigned char D_0021DAAA;
extern SaveData *D_0020D12C[1];
extern Triple D_0022DEA0;

extern void *memset(void *destination, int value, unsigned int size);
extern int func_0DEB08(Panel *panel, unsigned int flags);
extern int func_024B48(int category, int selector);
extern int func_024788(int first, int second, unsigned int index, int fourth);
extern unsigned int func_0249A8(int item);
extern int func_024918(int category, int index, int selector);
extern ItemInfo *func_0246B8(int index);
extern WeaponInfo *func_0242F0(int index, int level);
extern int func_0DEBB8(Panel *panel, int label, int icon0, int icon1, int icon2, unsigned int color, int name0, int name1, int name2, int category, int item0, int item1, int item2, int price0, int price1, int price2);
extern int func_0DED48(Panel *panel);
extern int func_0B3958(unsigned int id, Rect *out, float value);
extern void func_0DE7D0(Panel *panel, Rect *a, Rect *b, Rect *c, Rect *d, Rect *e, Rect *f, Rect *g, Rect *h, Rect *i);
extern void func_0DE9E0(Panel *panel, Rect *rect);
extern int func_0AD8F0(Rect *rect);
extern void func_0DEA08(Panel *panel, int width, int margin);
extern void func_0DEA28(Panel *panel, float spacing);

void func_0D7CA0(void)
{
    unsigned int i;

    func_0DEB08(&D_00347318, D_0021DBB8);
    D_0021DAA8 = 0;
    D_0021DAAA = 0;
    for (i = 0; i < D_0020D12C[0]->ownedCount; i++) {
        int category = D_0020D12C[0]->owned[i];

        if (func_024B48(category, -1)) {
            char items[3];
            int prices[3];
            Triple names;
            int found = 0;

            memset(items, 0, sizeof(items));
            memset(prices, 0, sizeof(prices));
            names = D_0022DEA0;
            {
                unsigned int item;

                for (item = 0; item < 43; item++) {
                    unsigned int slot;

                    for (slot = 0; slot < 3; slot++) {
                        if (func_024788(category, item, slot, -1) && func_0249A8(item) && !func_024918(category, item, -1)) {
                            items[slot] = item;
                            prices[slot] = func_0246B8((char)item)->price;
                            names.values[slot] = func_0246B8(items[slot])->name;
                            if (D_0020D12C[0]->bolts >= (unsigned int)prices[slot])
                                D_0021DAAA = 1;
                            D_0021DAA8 = 1;
                            found = 1;
                        }
                    }
                }
            }
            if (found) {
                func_0DEBB8(&D_00347318, func_0242F0(category, -1)->label, items[0] ? 0x3B : 0, items[1] ? 0x3C : 0, items[2] ? 0x3D : 0, 0xFFFFFFFF,
                            names.values[0], names.values[1], names.values[2], category, items[0], items[1], items[2], prices[0], prices[1], prices[2]);
            }
        }
    }
    func_0DED48(&D_00347318);
    {
        Rect a, b, c, d, e, f, g, h, k;

        func_0B3958(0x227, &a, 0.0f);
        func_0B3958(0x228, &b, 0.0f);
        func_0B3958(0x22B, &c, 0.0f);
        func_0B3958(0x22C, &d, 0.0f);
        func_0B3958(0x22D, &e, 0.0f);
        func_0B3958(0x226, &f, 0.0f);
        func_0B3958(0x22B, &g, 0.0f);
        func_0B3958(0x22C, &h, 0.0f);
        func_0B3958(0x22D, &k, 0.0f);
        func_0DE7D0(&D_00347318, &a, &b, &c, &d, &e, &f, &g, &h, &k);
        func_0B3958(0x229, &a, 0.0f);
        func_0DE9E0(&D_00347318, &a);
        func_0B3958(0x226, &a, 0.0f);
        func_0DEA08(&D_00347318, func_0AD8F0(&a), 0x10);
        func_0DEA28(&D_00347318, (8.0f * STEP));
    }
}
