/* RAC5 role
 * Symbol: func_0D0838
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
 * Evidence: func_0D84B8 appends a line with name, price, count and slot,
 *   func_024628 and func_024670 return the record and the static data of a
 *   slot, and D_001F3FAC holds the offered slots and the currency amount that
 *   is compared with every price. That func_0BBD30 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0D1620
 */

/* LEVEL_01.REL:0x0D1620 */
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

extern int D_0032C9A0[];
extern char D_002035A8[];
extern unsigned char D_00203498;
extern unsigned char D_0020349A;
extern unsigned char D_0020349B;
extern Game *D_001F3FAC;

extern int func_0D8420(int *list, unsigned int name);
extern int func_024EC8(int slot, int bank);
extern int func_024EF0(int slot, int bank);
extern int func_024F80(unsigned int id);
extern int func_025008(unsigned int index);
extern int func_028290(void);
extern int func_0BBD30(void);
extern Record *func_024628(int slot, int bank);
extern Info *func_024670(unsigned int slot, int bank);
extern unsigned int func_1EB278(float input);
extern int func_0D84B8(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0D8580(int *list);
extern int func_0AE708(unsigned int id, Rect *out, float f);
extern void func_0D8280(int *list, Rect *first, Rect *last);
extern void func_0D82F8(int *list, Rect *r);
extern void func_0D8320(int *list, int v);
extern void func_0D8340(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0D0838(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0D8420(D_0032C9A0, (unsigned int)D_002035A8);
    D_00203498 = 0;
    D_0020349A = 0;
    for (i = 0; i < 25; i++) {
        if (func_024EC8(i, -1) && !func_024EF0(i, -1) && i != 0) {
            Record *record = func_024628(i, -1);
            Info *info = func_024670(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_0BBD30() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_0BBD30() == 18)
                    price = func_1EB278(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0D84B8(D_0032C9A0, 13, 12, total, 1, 0, 1);
        D_00203498 = 1;
        if (total <= D_001F3FAC->bolts)
            D_0020349A = 1;
    }
    if (func_0BBD30() == 9) {
        for (i = 0; i < D_001F3FAC->offerCount; i++) {
            int id = D_001F3FAC->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_024F80(id) && !func_024EC8(id, -1) && D_0020349B) {
                func_0D84B8(D_0032C9A0, func_024670(id, -1)->name, 0, func_024670(id, -1)->price, 0, id, 0);
                D_00203498 = 1;
                if (func_024670(id, -1)->price <= D_001F3FAC->bolts)
                    D_0020349A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_024628(i, -1);
            Info *info = func_024670(i, -1);

            if (record->state == 3 && func_028290()) {
                func_0D84B8(D_0032C9A0, info->name, 0, info->price, 0, i, 2);
                D_00203498 = 1;
                if (info->price <= D_001F3FAC->bolts)
                    D_0020349A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_024EC8(i, -1) && !func_024EF0(i, -1) && func_025008(i)) {
            Record *record = func_024628(i, -1);
            Info *info = func_024670(i, -1);

            if (record != 0 && info != 0 && !(func_0BBD30() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_0BBD30() == 18)
                    price *= 5.0f;
                count = Min(need, func_1EB278(D_001F3FAC->bolts / price));
                func_0D84B8(D_0032C9A0, info->name, 12, func_1EB278(price), info->ammoPack, i, 1);
                D_00203498 = 1;
                if (count != 0)
                    D_0020349A = 1;
            }
        }
    }
    func_0D8580(D_0032C9A0);
    func_0AE708(0x2BE, &first, 0.0f);
    func_0AE708(0x2BF, &last, 0.0f);
    func_0D8280(D_0032C9A0, &first, &last);
    func_0AE708(0x2C0, &first, 0.0f);
    func_0D82F8(D_0032C9A0, &first);
    func_0D8320(D_0032C9A0, 10);
    func_0D8340(D_0032C9A0, (8.0f * STEP));
}
