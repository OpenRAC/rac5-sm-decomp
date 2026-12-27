/* RAC5 role
 * Symbol: func_0DB7E0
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
 * Evidence: func_0E3488 appends a line with name, price, count and slot,
 *   func_024EA8 and func_024EF0 return the record and the static data of a
 *   slot, and D_0023CB2C holds the offered slots and the currency amount that
 *   is compared with every price. That func_0C6C50 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0DC5C8
 */

/* LEVEL_08.REL:0x0DC5C8 */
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

extern int D_0037BC20[];
extern char D_0024C468[];
extern unsigned char D_0024C358;
extern unsigned char D_0024C35A;
extern unsigned char D_0024C35B;
extern Game *D_0023CB2C;

extern int func_0E33F0(int *list, unsigned int name);
extern int func_025748(int slot, int bank);
extern int func_025770(int slot, int bank);
extern int func_025800(unsigned int id);
extern int func_025888(unsigned int index);
extern int func_0288B8(void);
extern int func_0C6C50(void);
extern Record *func_024EA8(int slot, int bank);
extern Info *func_024EF0(unsigned int slot, int bank);
extern unsigned int func_233E00(float input);
extern int func_0E3488(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0E3550(int *list);
extern int func_0B9040(unsigned int id, Rect *out, float f);
extern void func_0E3250(int *list, Rect *first, Rect *last);
extern void func_0E32C8(int *list, Rect *r);
extern void func_0E32F0(int *list, int v);
extern void func_0E3310(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0DB7E0(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0E33F0(D_0037BC20, (unsigned int)D_0024C468);
    D_0024C358 = 0;
    D_0024C35A = 0;
    for (i = 0; i < 25; i++) {
        if (func_025748(i, -1) && !func_025770(i, -1) && i != 0) {
            Record *record = func_024EA8(i, -1);
            Info *info = func_024EF0(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_0C6C50() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_0C6C50() == 18)
                    price = func_233E00(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0E3488(D_0037BC20, 13, 12, total, 1, 0, 1);
        D_0024C358 = 1;
        if (total <= D_0023CB2C->bolts)
            D_0024C35A = 1;
    }
    if (func_0C6C50() == 9) {
        for (i = 0; i < D_0023CB2C->offerCount; i++) {
            int id = D_0023CB2C->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_025800(id) && !func_025748(id, -1) && D_0024C35B) {
                func_0E3488(D_0037BC20, func_024EF0(id, -1)->name, 0, func_024EF0(id, -1)->price, 0, id, 0);
                D_0024C358 = 1;
                if (func_024EF0(id, -1)->price <= D_0023CB2C->bolts)
                    D_0024C35A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_024EA8(i, -1);
            Info *info = func_024EF0(i, -1);

            if (record->state == 3 && func_0288B8()) {
                func_0E3488(D_0037BC20, info->name, 0, info->price, 0, i, 2);
                D_0024C358 = 1;
                if (info->price <= D_0023CB2C->bolts)
                    D_0024C35A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_025748(i, -1) && !func_025770(i, -1) && func_025888(i)) {
            Record *record = func_024EA8(i, -1);
            Info *info = func_024EF0(i, -1);

            if (record != 0 && info != 0 && !(func_0C6C50() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0C6C50() == 18)
                    price *= 5.0f;
                count = Min(need, func_233E00(D_0023CB2C->bolts / price));
                func_0E3488(D_0037BC20, info->name, 12, func_233E00(price), info->ammoPack, i, 1);
                D_0024C358 = 1;
                if (count != 0)
                    D_0024C35A = 1;
            }
        }
    }
    func_0E3550(D_0037BC20);
    func_0B9040(0x2BE, &first, 0.0f);
    func_0B9040(0x2BF, &last, 0.0f);
    func_0E3250(D_0037BC20, &first, &last);
    func_0B9040(0x2C0, &first, 0.0f);
    func_0E32C8(D_0037BC20, &first);
    func_0E32F0(D_0037BC20, 10);
    func_0E3310(D_0037BC20, (8.0f * STEP));
}
