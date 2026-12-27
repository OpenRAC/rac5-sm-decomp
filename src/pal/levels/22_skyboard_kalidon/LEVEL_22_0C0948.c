/* RAC5 role
 * Symbol: func_0C0948
 * Name: BuildModShopPanel
 * Kind: inferred
 * Subsystem: Frontend / Shop
 * Confidence: medium
 * Behavior: Resets the panel D_002826D8 and two flags, then visits every
 *   owned entry of the save data. For each valid one it tests the 43 items
 *   against its three slots, collects item number, price and name of those not
 *   yet installed, and appends one panel record when any was found; it notes
 *   whether anything is offered and whether the player's currency covers one
 *   of the prices. Finally it reads the panel rectangles from the layout table
 *   and passes them to the panel.
 * Evidence: func_01F940 matches an item to a gadget slot, func_01FAD0 tests
 *   an installed slot, func_01F870 returns an item record and func_0C7838
 *   appends a 64-byte record to the panel. The compared save field at 0x1C68
 *   is taken to be the currency because prices are compared with it; the names
 *   of the items are unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0C16C0
 */

/* LEVEL_22.REL:0x0C16C0 */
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

extern unsigned int D_00163A78;
extern Panel D_002826D8;
extern unsigned char D_00163968;
extern unsigned char D_0016396A;
extern SaveData *D_0015332C[1];
extern Triple D_001719A0;

extern void *memset(void *destination, int value, unsigned int size);
extern int func_0C7788(Panel *panel, unsigned int flags);
extern int func_01FD00(int category, int selector);
extern int func_01F940(int first, int second, unsigned int index, int fourth);
extern unsigned int func_01FB60(int item);
extern int func_01FAD0(int category, int index, int selector);
extern ItemInfo *func_01F870(int index);
extern WeaponInfo *func_01F4A8(int index, int level);
extern int func_0C7838(Panel *panel, int label, int icon0, int icon1, int icon2, unsigned int color, int name0, int name1, int name2, int category, int item0, int item1, int item2, int price0, int price1, int price2);
extern int func_0C79C8(Panel *panel);
extern int func_09CD18(unsigned int id, Rect *out, float value);
extern void func_0C7450(Panel *panel, Rect *a, Rect *b, Rect *c, Rect *d, Rect *e, Rect *f, Rect *g, Rect *h, Rect *i);
extern void func_0C7660(Panel *panel, Rect *rect);
extern int func_096CF0(Rect *rect);
extern void func_0C7688(Panel *panel, int width, int margin);
extern void func_0C76A8(Panel *panel, float spacing);

void func_0C0948(void)
{
    unsigned int i;

    func_0C7788(&D_002826D8, D_00163A78);
    D_00163968 = 0;
    D_0016396A = 0;
    for (i = 0; i < D_0015332C[0]->ownedCount; i++) {
        int category = D_0015332C[0]->owned[i];

        if (func_01FD00(category, -1)) {
            char items[3];
            int prices[3];
            Triple names;
            int found = 0;

            memset(items, 0, sizeof(items));
            memset(prices, 0, sizeof(prices));
            names = D_001719A0;
            {
                unsigned int item;

                for (item = 0; item < 43; item++) {
                    unsigned int slot;

                    for (slot = 0; slot < 3; slot++) {
                        if (func_01F940(category, item, slot, -1) && func_01FB60(item) && !func_01FAD0(category, item, -1)) {
                            items[slot] = item;
                            prices[slot] = func_01F870((char)item)->price;
                            names.values[slot] = func_01F870(items[slot])->name;
                            if (D_0015332C[0]->bolts >= (unsigned int)prices[slot])
                                D_0016396A = 1;
                            D_00163968 = 1;
                            found = 1;
                        }
                    }
                }
            }
            if (found) {
                func_0C7838(&D_002826D8, func_01F4A8(category, -1)->label, items[0] ? 0x3B : 0, items[1] ? 0x3C : 0, items[2] ? 0x3D : 0, 0xFFFFFFFF,
                            names.values[0], names.values[1], names.values[2], category, items[0], items[1], items[2], prices[0], prices[1], prices[2]);
            }
        }
    }
    func_0C79C8(&D_002826D8);
    {
        Rect a, b, c, d, e, f, g, h, k;

        func_09CD18(0x227, &a, 0.0f);
        func_09CD18(0x228, &b, 0.0f);
        func_09CD18(0x22B, &c, 0.0f);
        func_09CD18(0x22C, &d, 0.0f);
        func_09CD18(0x22D, &e, 0.0f);
        func_09CD18(0x226, &f, 0.0f);
        func_09CD18(0x22B, &g, 0.0f);
        func_09CD18(0x22C, &h, 0.0f);
        func_09CD18(0x22D, &k, 0.0f);
        func_0C7450(&D_002826D8, &a, &b, &c, &d, &e, &f, &g, &h, &k);
        func_09CD18(0x229, &a, 0.0f);
        func_0C7660(&D_002826D8, &a);
        func_09CD18(0x226, &a, 0.0f);
        func_0C7688(&D_002826D8, func_096CF0(&a), 0x10);
        func_0C76A8(&D_002826D8, (8.0f * STEP));
    }
}
