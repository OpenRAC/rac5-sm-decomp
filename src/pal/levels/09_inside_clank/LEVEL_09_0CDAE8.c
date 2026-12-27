/* RAC5 role
 * Symbol: func_0CDAE8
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
 * Evidence: func_0D5768 appends a line with name, price, count and slot,
 *   func_023920 and func_023968 return the record and the static data of a
 *   slot, and D_001DDDAC holds the offered slots and the currency amount that
 *   is compared with every price. That func_0B8FE0 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0CE8D0
 */

/* LEVEL_09.REL:0x0CE8D0 */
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

extern int D_00314120[];
extern char D_001ED3A8[];
extern unsigned char D_001ED298;
extern unsigned char D_001ED29A;
extern unsigned char D_001ED29B;
extern Game *D_001DDDAC;

extern int func_0D56D0(int *list, unsigned int name);
extern int func_0241C0(int slot, int bank);
extern int func_0241E8(int slot, int bank);
extern int func_024278(unsigned int id);
extern int func_024300(unsigned int index);
extern int func_027298(void);
extern int func_0B8FE0(void);
extern Record *func_023920(int slot, int bank);
extern Info *func_023968(unsigned int slot, int bank);
extern unsigned int func_1D50E0(float input);
extern int func_0D5768(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0D5830(int *list);
extern int func_0AB9B8(unsigned int id, Rect *out, float f);
extern void func_0D5530(int *list, Rect *first, Rect *last);
extern void func_0D55A8(int *list, Rect *r);
extern void func_0D55D0(int *list, int v);
extern void func_0D55F0(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0CDAE8(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0D56D0(D_00314120, (unsigned int)D_001ED3A8);
    D_001ED298 = 0;
    D_001ED29A = 0;
    for (i = 0; i < 25; i++) {
        if (func_0241C0(i, -1) && !func_0241E8(i, -1) && i != 0) {
            Record *record = func_023920(i, -1);
            Info *info = func_023968(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_0B8FE0() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_0B8FE0() == 18)
                    price = func_1D50E0(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0D5768(D_00314120, 13, 12, total, 1, 0, 1);
        D_001ED298 = 1;
        if (total <= D_001DDDAC->bolts)
            D_001ED29A = 1;
    }
    if (func_0B8FE0() == 9) {
        for (i = 0; i < D_001DDDAC->offerCount; i++) {
            int id = D_001DDDAC->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_024278(id) && !func_0241C0(id, -1) && D_001ED29B) {
                func_0D5768(D_00314120, func_023968(id, -1)->name, 0, func_023968(id, -1)->price, 0, id, 0);
                D_001ED298 = 1;
                if (func_023968(id, -1)->price <= D_001DDDAC->bolts)
                    D_001ED29A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_023920(i, -1);
            Info *info = func_023968(i, -1);

            if (record->state == 3 && func_027298()) {
                func_0D5768(D_00314120, info->name, 0, info->price, 0, i, 2);
                D_001ED298 = 1;
                if (info->price <= D_001DDDAC->bolts)
                    D_001ED29A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_0241C0(i, -1) && !func_0241E8(i, -1) && func_024300(i)) {
            Record *record = func_023920(i, -1);
            Info *info = func_023968(i, -1);

            if (record != 0 && info != 0 && !(func_0B8FE0() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0B8FE0() == 18)
                    price *= 5.0f;
                count = Min(need, func_1D50E0(D_001DDDAC->bolts / price));
                func_0D5768(D_00314120, info->name, 12, func_1D50E0(price), info->ammoPack, i, 1);
                D_001ED298 = 1;
                if (count != 0)
                    D_001ED29A = 1;
            }
        }
    }
    func_0D5830(D_00314120);
    func_0AB9B8(0x2BE, &first, 0.0f);
    func_0AB9B8(0x2BF, &last, 0.0f);
    func_0D5530(D_00314120, &first, &last);
    func_0AB9B8(0x2C0, &first, 0.0f);
    func_0D55A8(D_00314120, &first);
    func_0D55D0(D_00314120, 10);
    func_0D55F0(D_00314120, (8.0f * STEP));
}
