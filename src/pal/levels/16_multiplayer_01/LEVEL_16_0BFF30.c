/* RAC5 role
 * Symbol: func_0BFF30
 * Name: BuildVendorList
 * Kind: descriptive
 * Subsystem: Interface / Weapon vendor
 * Confidence: high
 * Behavior: Fills the list of the weapon vendor. It first adds up the price
 *   of all missing ammunition of the owned weapons and adds one entry that
 *   fills everything. In game mode 9 it then adds the weapons for sale and the
 *   available upgrades, and in every mode one refill entry for each owned
 *   weapon that is not full. Two flags record whether the list has any entry
 *   and whether the player can pay for at least one. Mode 18 multiplies the
 *   ammunition price by five. Finally it reads three layout rectangles and
 *   sets the font values of the list.
 * Evidence: func_0220C8 and func_022110 return the owned and the reference
 *   record of a weapon, whose fields at 0x40 and 0x38 are compared and whose
 *   field at 0x34 is multiplied by the difference. func_0C7BB0 adds a list
 *   row, the word at 0x1C68 of the record D_001A1AB4 is compared with every
 *   price and func_09CDF8 reads the rectangles. The names of the game modes
 *   are not established.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0C0C88
 */

/* LEVEL_16.REL:0x0C0C88 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad00[0x18];
    int name;
    unsigned int price;
    char pad20[0x14];
    unsigned int ammoPrice;
    unsigned int ammoMax;
    int kind;
    unsigned int ammo;
} Weapon;

typedef struct {
    char pad00[0x80];
    int stock[25];
    unsigned int stockCount;
    char padE8[0x1B80];
    unsigned int money;
} Shop;

typedef struct {
    int v[4];
} Rect;

extern char D_0027AA20[];
extern char D_001B1458[];
extern unsigned char D_001B1348;
extern unsigned char D_001B134A;
extern unsigned char D_001B134B;
extern Shop *D_001A1AB4;

extern int func_0C7B18(void *list, void *title);
extern int func_022890(unsigned int row, int column);
extern int func_0228B8(int row, int column);
extern int func_0229B0(unsigned int row);
extern int func_022928(unsigned int id);
extern Weapon *func_0220C8(unsigned int row, int column);
extern Weapon *func_022110(unsigned int row, int column);
extern unsigned int func_0AAE20(void);
extern int func_025E60(void);
extern unsigned int func_196D18(float value);
extern int func_0C7BB0(void *list, int name, int icon, int price, int kind, int row, int type);
extern int func_0C7C78(void *list);
extern int func_09CDF8(unsigned int id, Rect *out, float v);
extern void func_0C7978(void *list, Rect *x, Rect *y);
extern void func_0C79F0(void *list, Rect *x);
extern void func_0C7A18(void *list, int value);
extern void func_0C7A38(void *list, float value);

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0BFF30(void)
{
    Rect a;
    Rect b;
    unsigned int total;
    unsigned int i;

    func_0C7B18(D_0027AA20, D_001B1458);
    D_001B1348 = 0;
    D_001B134A = 0;
    total = 0;
    for (i = 0; i < 25; i++) {
        Weapon *owned;
        Weapon *info;

        if (!func_022890(i, -1) || func_0228B8(i, -1) || i == 0)
            continue;
        owned = func_0220C8(i, -1);
        info = func_022110(i, -1);
        if (owned != 0 && info != 0 && owned->ammo != info->ammoMax) {
            unsigned int missing;
            unsigned int price;

            if (func_0AAE20() == 18 && i == 7)
                continue;
            missing = 0;
            if (owned->ammo < info->ammoMax)
                missing = info->ammoMax - owned->ammo;
            price = info->ammoPrice;
            if (func_0AAE20() == 18)
                price = func_196D18((float)price * 5.0f);
            total += missing * price;
        }
    }
    if (total != 0) {
        func_0C7BB0(D_0027AA20, 13, 12, total, 1, 0, 1);
        D_001B1348 = 1;
        if (D_001A1AB4->money >= total)
            D_001B134A = 1;
    }
    if (func_0AAE20() == 9) {
        for (i = 0; i < D_001A1AB4->stockCount; i++) {
            int id = D_001A1AB4->stock[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_022928(id) && !func_022890(id, -1) && D_001B134B) {
                func_0C7BB0(D_0027AA20, func_022110(id, -1)->name, 0, func_022110(id, -1)->price, 0, id, 0);
                D_001B1348 = 1;
                if (func_022110(id, -1)->price <= D_001A1AB4->money)
                    D_001B134A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Weapon *owned;
            Weapon *info;

            owned = func_0220C8(i, -1);
            info = func_022110(i, -1);
            if (owned->kind == 2 && func_025E60()) {
                func_0C7BB0(D_0027AA20, info->name, 0, info->price, 0, i, 2);
                D_001B1348 = 1;
                if (info->price <= D_001A1AB4->money)
                    D_001B134A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        Weapon *owned;
        Weapon *info;

        if (!func_022890(i, -1) || func_0228B8(i, -1) || !func_0229B0(i))
            continue;
        owned = func_0220C8(i, -1);
        info = func_022110(i, -1);
        if (owned != 0 && info != 0) {
            if (func_0AAE20() == 18 && i == 7)
                continue;
            if (owned->ammo != info->ammoMax) {
                unsigned int missing = info->ammoMax - owned->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0AAE20() == 18)
                    price *= 5.0f;
                count = Min(missing, func_196D18((float)D_001A1AB4->money / price));
                func_0C7BB0(D_0027AA20, info->name, 12, func_196D18(price), info->kind, i, 1);
                D_001B1348 = 1;
                if (count != 0)
                    D_001B134A = 1;
            }
        }
    }
    func_0C7C78(D_0027AA20);
    func_09CDF8(0x2BE, &a, 0.0f);
    func_09CDF8(0x2BF, &b, 0.0f);
    func_0C7978(D_0027AA20, &a, &b);
    func_09CDF8(0x2C0, &a, 0.0f);
    func_0C79F0(D_0027AA20, &a);
    func_0C7A18(D_0027AA20, 10);
    func_0C7A38(D_0027AA20, (8.0f * STEP));
}
