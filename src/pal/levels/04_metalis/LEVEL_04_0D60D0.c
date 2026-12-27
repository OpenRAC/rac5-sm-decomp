/* RAC5 role
 * Symbol: func_0D60D0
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
 * Evidence: func_0DDD78 appends a line with name, price, count and slot,
 *   func_0242A8 and func_0242F0 return the record and the static data of a
 *   slot, and D_0020D12C holds the offered slots and the currency amount that
 *   is compared with every price. That func_0C1540 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0D6EB8
 */

/* LEVEL_04.REL:0x0D6EB8 */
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

extern int D_003471A0[];
extern char D_0021CA68[];
extern unsigned char D_0021C958;
extern unsigned char D_0021C95A;
extern unsigned char D_0021C95B;
extern Game *D_0020D12C;

extern int func_0DDCE0(int *list, unsigned int name);
extern int func_024B48(int slot, int bank);
extern int func_024B70(int slot, int bank);
extern int func_024C00(unsigned int id);
extern int func_024C88(unsigned int index);
extern int func_027EF8(void);
extern int func_0C1540(void);
extern Record *func_0242A8(int slot, int bank);
extern Info *func_0242F0(unsigned int slot, int bank);
extern unsigned int func_204438(float input);
extern int func_0DDD78(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0DDE40(int *list);
extern int func_0B3958(unsigned int id, Rect *out, float f);
extern void func_0DDB40(int *list, Rect *first, Rect *last);
extern void func_0DDBB8(int *list, Rect *r);
extern void func_0DDBE0(int *list, int v);
extern void func_0DDC00(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0D60D0(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0DDCE0(D_003471A0, (unsigned int)D_0021CA68);
    D_0021C958 = 0;
    D_0021C95A = 0;
    for (i = 0; i < 25; i++) {
        if (func_024B48(i, -1) && !func_024B70(i, -1) && i != 0) {
            Record *record = func_0242A8(i, -1);
            Info *info = func_0242F0(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_0C1540() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_0C1540() == 18)
                    price = func_204438(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0DDD78(D_003471A0, 13, 12, total, 1, 0, 1);
        D_0021C958 = 1;
        if (total <= D_0020D12C->bolts)
            D_0021C95A = 1;
    }
    if (func_0C1540() == 9) {
        for (i = 0; i < D_0020D12C->offerCount; i++) {
            int id = D_0020D12C->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_024C00(id) && !func_024B48(id, -1) && D_0021C95B) {
                func_0DDD78(D_003471A0, func_0242F0(id, -1)->name, 0, func_0242F0(id, -1)->price, 0, id, 0);
                D_0021C958 = 1;
                if (func_0242F0(id, -1)->price <= D_0020D12C->bolts)
                    D_0021C95A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_0242A8(i, -1);
            Info *info = func_0242F0(i, -1);

            if (record->state == 3 && func_027EF8()) {
                func_0DDD78(D_003471A0, info->name, 0, info->price, 0, i, 2);
                D_0021C958 = 1;
                if (info->price <= D_0020D12C->bolts)
                    D_0021C95A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_024B48(i, -1) && !func_024B70(i, -1) && func_024C88(i)) {
            Record *record = func_0242A8(i, -1);
            Info *info = func_0242F0(i, -1);

            if (record != 0 && info != 0 && !(func_0C1540() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0C1540() == 18)
                    price *= 5.0f;
                count = Min(need, func_204438(D_0020D12C->bolts / price));
                func_0DDD78(D_003471A0, info->name, 12, func_204438(price), info->ammoPack, i, 1);
                D_0021C958 = 1;
                if (count != 0)
                    D_0021C95A = 1;
            }
        }
    }
    func_0DDE40(D_003471A0);
    func_0B3958(0x2BE, &first, 0.0f);
    func_0B3958(0x2BF, &last, 0.0f);
    func_0DDB40(D_003471A0, &first, &last);
    func_0B3958(0x2C0, &first, 0.0f);
    func_0DDBB8(D_003471A0, &first);
    func_0DDBE0(D_003471A0, 10);
    func_0DDC00(D_003471A0, (8.0f * STEP));
}
