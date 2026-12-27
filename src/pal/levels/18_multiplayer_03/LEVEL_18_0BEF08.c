/* RAC5 role
 * Symbol: func_0BEF08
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
 * Evidence: func_021710 and func_021758 return the owned and the reference
 *   record of a weapon, whose fields at 0x40 and 0x38 are compared and whose
 *   field at 0x34 is multiplied by the difference. func_0C6B88 adds a list
 *   row, the word at 0x1C68 of the record D_001A2F34 is compared with every
 *   price and func_09BE08 reads the rectangles. The names of the game modes
 *   are not established.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0BFC60
 */

/* LEVEL_18.REL:0x0BFC60 */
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

extern char D_0027ADA0[];
extern char D_001B28D8[];
extern unsigned char D_001B27C8;
extern unsigned char D_001B27CA;
extern unsigned char D_001B27CB;
extern Shop *D_001A2F34;

extern int func_0C6AF0(void *list, void *title);
extern int func_021ED8(unsigned int row, int column);
extern int func_021F00(int row, int column);
extern int func_021FF8(unsigned int row);
extern int func_021F70(unsigned int id);
extern Weapon *func_021710(unsigned int row, int column);
extern Weapon *func_021758(unsigned int row, int column);
extern unsigned int func_0A9DF8(void);
extern int func_025410(void);
extern unsigned int func_1981B8(float value);
extern int func_0C6B88(void *list, int name, int icon, int price, int kind, int row, int type);
extern int func_0C6C50(void *list);
extern int func_09BE08(unsigned int id, Rect *out, float v);
extern void func_0C6950(void *list, Rect *x, Rect *y);
extern void func_0C69C8(void *list, Rect *x);
extern void func_0C69F0(void *list, int value);
extern void func_0C6A10(void *list, float value);

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0BEF08(void)
{
    Rect a;
    Rect b;
    unsigned int total;
    unsigned int i;

    func_0C6AF0(D_0027ADA0, D_001B28D8);
    D_001B27C8 = 0;
    D_001B27CA = 0;
    total = 0;
    for (i = 0; i < 25; i++) {
        Weapon *owned;
        Weapon *info;

        if (!func_021ED8(i, -1) || func_021F00(i, -1) || i == 0)
            continue;
        owned = func_021710(i, -1);
        info = func_021758(i, -1);
        if (owned != 0 && info != 0 && owned->ammo != info->ammoMax) {
            unsigned int missing;
            unsigned int price;

            if (func_0A9DF8() == 18 && i == 7)
                continue;
            missing = 0;
            if (owned->ammo < info->ammoMax)
                missing = info->ammoMax - owned->ammo;
            price = info->ammoPrice;
            if (func_0A9DF8() == 18)
                price = func_1981B8((float)price * 5.0f);
            total += missing * price;
        }
    }
    if (total != 0) {
        func_0C6B88(D_0027ADA0, 13, 12, total, 1, 0, 1);
        D_001B27C8 = 1;
        if (D_001A2F34->money >= total)
            D_001B27CA = 1;
    }
    if (func_0A9DF8() == 9) {
        for (i = 0; i < D_001A2F34->stockCount; i++) {
            int id = D_001A2F34->stock[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_021F70(id) && !func_021ED8(id, -1) && D_001B27CB) {
                func_0C6B88(D_0027ADA0, func_021758(id, -1)->name, 0, func_021758(id, -1)->price, 0, id, 0);
                D_001B27C8 = 1;
                if (func_021758(id, -1)->price <= D_001A2F34->money)
                    D_001B27CA = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Weapon *owned;
            Weapon *info;

            owned = func_021710(i, -1);
            info = func_021758(i, -1);
            if (owned->kind == 2 && func_025410()) {
                func_0C6B88(D_0027ADA0, info->name, 0, info->price, 0, i, 2);
                D_001B27C8 = 1;
                if (info->price <= D_001A2F34->money)
                    D_001B27CA = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        Weapon *owned;
        Weapon *info;

        if (!func_021ED8(i, -1) || func_021F00(i, -1) || !func_021FF8(i))
            continue;
        owned = func_021710(i, -1);
        info = func_021758(i, -1);
        if (owned != 0 && info != 0) {
            if (func_0A9DF8() == 18 && i == 7)
                continue;
            if (owned->ammo != info->ammoMax) {
                unsigned int missing = info->ammoMax - owned->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0A9DF8() == 18)
                    price *= 5.0f;
                count = Min(missing, func_1981B8((float)D_001A2F34->money / price));
                func_0C6B88(D_0027ADA0, info->name, 12, func_1981B8(price), info->kind, i, 1);
                D_001B27C8 = 1;
                if (count != 0)
                    D_001B27CA = 1;
            }
        }
    }
    func_0C6C50(D_0027ADA0);
    func_09BE08(0x2BE, &a, 0.0f);
    func_09BE08(0x2BF, &b, 0.0f);
    func_0C6950(D_0027ADA0, &a, &b);
    func_09BE08(0x2C0, &a, 0.0f);
    func_0C69C8(D_0027ADA0, &a);
    func_0C69F0(D_0027ADA0, 10);
    func_0C6A10(D_0027ADA0, (8.0f * STEP));
}
