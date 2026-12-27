/* RAC5 role
 * Symbol: func_0BED78
 * Name: FillVendorList
 * Kind: descriptive
 * Subsystem: Menus / Vendor
 * Confidence: high
 * Behavior: Rebuilds the item list of the vendor menu. The first line
 *   refills the ammunition of all owned weapons for the summed price. In mode
 *   9 it adds the offered items that are not owned yet and the slots 2 to 14
 *   whose record is in state 3. Then it adds one ammunition line per owned
 *   weapon that is not full. In mode 18 ammunition costs five times as much
 *   and slot 7 is left out. Two flags tell whether there is any line and
 *   whether at least one is affordable. Last it sets the layout rectangles of
 *   the list.
 * Evidence: func_0C69F8 appends a line with name, price, count and slot,
 *   func_01F460 and func_01F4A8 return the record and the static data of a
 *   slot, and D_0015332C holds the offered slots and the currency amount that
 *   is compared with every price. That func_0AA1D8 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0BFAF0
 */

/* LEVEL_22.REL:0x0BFAF0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Rect {
    int left, top, right, bottom;
} Rect;

typedef struct Info {
    char pad00[0x18];
    int name;
    unsigned int price;
    char pad20[0x14];
    unsigned int ammoPrice;
    unsigned int ammoMax;
    int ammoPack;
} Info;

typedef struct Record {
    char pad00[0x3C];
    int state;
    unsigned int ammo;
} Record;

typedef struct Game {
    char pad00[0x80];
    int offers[25];
    unsigned int offerCount;
    char padE8[0x1C68 - 0xE8];
    unsigned int bolts;
} Game;

extern int D_00282560[];
extern char D_00162928[];
extern unsigned char D_00162818;
extern unsigned char D_0016281A;
extern unsigned char D_0016281B;
extern Game *D_0015332C;

extern int func_0C6960(int *list, unsigned int name);
extern int func_01FD00(int slot, int bank);
extern int func_01FD28(int slot, int bank);
extern int func_01FDB8(unsigned int id);
extern int func_01FE40(unsigned int index);
extern int func_022B28(void);
extern int func_0AA1D8(void);
extern Record *func_01F460(int slot, int bank);
extern Info *func_01F4A8(unsigned int slot, int bank);
extern unsigned int func_14A630(float input);
extern int func_0C69F8(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0C6AC0(int *list);
extern int func_09CD18(unsigned int id, Rect *out, float f);
extern void func_0C67C0(int *list, Rect *first, Rect *last);
extern void func_0C6838(int *list, Rect *r);
extern void func_0C6860(int *list, int v);
extern void func_0C6880(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0BED78(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0C6960(D_00282560, (unsigned int)D_00162928);
    D_00162818 = 0;
    D_0016281A = 0;
    for (i = 0; i < 25; i++) {
        if (func_01FD00(i, -1) && !func_01FD28(i, -1) && i != 0) {
            Record *record = func_01F460(i, -1);
            Info *info = func_01F4A8(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_0AA1D8() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_0AA1D8() == 18)
                    price = func_14A630(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0C69F8(D_00282560, 13, 12, total, 1, 0, 1);
        D_00162818 = 1;
        if (total <= D_0015332C->bolts)
            D_0016281A = 1;
    }
    if (func_0AA1D8() == 9) {
        for (i = 0; i < D_0015332C->offerCount; i++) {
            int id = D_0015332C->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_01FDB8(id) && !func_01FD00(id, -1) && D_0016281B) {
                func_0C69F8(D_00282560, func_01F4A8(id, -1)->name, 0, func_01F4A8(id, -1)->price, 0, id, 0);
                D_00162818 = 1;
                if (func_01F4A8(id, -1)->price <= D_0015332C->bolts)
                    D_0016281A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_01F460(i, -1);
            Info *info = func_01F4A8(i, -1);

            if (record->state == 3 && func_022B28()) {
                func_0C69F8(D_00282560, info->name, 0, info->price, 0, i, 2);
                D_00162818 = 1;
                if (info->price <= D_0015332C->bolts)
                    D_0016281A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_01FD00(i, -1) && !func_01FD28(i, -1) && func_01FE40(i)) {
            Record *record = func_01F460(i, -1);
            Info *info = func_01F4A8(i, -1);

            if (record != 0 && info != 0 && !(func_0AA1D8() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0AA1D8() == 18)
                    price *= 5.0f;
                count = Min(need, func_14A630(D_0015332C->bolts / price));
                func_0C69F8(D_00282560, info->name, 12, func_14A630(price), info->ammoPack, i, 1);
                D_00162818 = 1;
                if (count != 0)
                    D_0016281A = 1;
            }
        }
    }
    func_0C6AC0(D_00282560);
    func_09CD18(0x2BE, &first, 0.0f);
    func_09CD18(0x2BF, &last, 0.0f);
    func_0C67C0(D_00282560, &first, &last);
    func_09CD18(0x2C0, &first, 0.0f);
    func_0C6838(D_00282560, &first);
    func_0C6860(D_00282560, 10);
    func_0C6880(D_00282560, (8.0f * STEP));
}
