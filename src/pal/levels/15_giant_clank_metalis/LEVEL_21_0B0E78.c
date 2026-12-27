/* RAC5 role
 * Symbol: func_0B0E78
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
 * Evidence: func_0B8AF8 appends a line with name, price, count and slot,
 *   func_01E990 and func_01E9D8 return the record and the static data of a
 *   slot, and D_00148C2C holds the offered slots and the currency amount that
 *   is compared with every price. That func_09C378 returns the menu mode and
 *   the names of the modes are inferred.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0B1BB0
 */

/* LEVEL_21.REL:0x0B1BB0 */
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

extern int D_002441E0[];
extern char D_00158228[];
extern unsigned char D_00158118;
extern unsigned char D_0015811A;
extern unsigned char D_0015811B;
extern Game *D_00148C2C;

extern int func_0B8A60(int *list, unsigned int name);
extern int func_01F230(int slot, int bank);
extern int func_01F258(int slot, int bank);
extern int func_01F2E8(unsigned int id);
extern int func_01F370(unsigned int index);
extern int func_022148(void);
extern int func_09C378(void);
extern Record *func_01E990(int slot, int bank);
extern Info *func_01E9D8(unsigned int slot, int bank);
extern unsigned int func_13FF70(float input);
extern int func_0B8AF8(int *list, int name, int icon, int price, int count, int slot, int kind);
extern int func_0B8BC0(int *list);
extern int func_08EFD0(unsigned int id, Rect *out, float f);
extern void func_0B88C0(int *list, Rect *first, Rect *last);
extern void func_0B8938(int *list, Rect *r);
extern void func_0B8960(int *list, int v);
extern void func_0B8980(int *list, float value);

static inline unsigned int Min(unsigned int a, unsigned int b)
{
    return a < b ? a : b;
}

void func_0B0E78(void)
{
    Rect first;
    Rect last;
    unsigned int total;
    unsigned int i;

    total = 0;
    func_0B8A60(D_002441E0, (unsigned int)D_00158228);
    D_00158118 = 0;
    D_0015811A = 0;
    for (i = 0; i < 25; i++) {
        if (func_01F230(i, -1) && !func_01F258(i, -1) && i != 0) {
            Record *record = func_01E990(i, -1);
            Info *info = func_01E9D8(i, -1);

            if (record != 0 && info != 0 && record->ammo != info->ammoMax && !(func_09C378() == 18 && i == 7)) {
                unsigned int need = 0;
                unsigned int price;

                if (info->ammoMax > record->ammo)
                    need = info->ammoMax - record->ammo;
                price = info->ammoPrice;
                if (func_09C378() == 18)
                    price = func_13FF70(price * 5.0f);
                total += need * price;
            }
        }
    }
    if (total != 0) {
        func_0B8AF8(D_002441E0, 13, 12, total, 1, 0, 1);
        D_00158118 = 1;
        if (total <= D_00148C2C->bolts)
            D_0015811A = 1;
    }
    if (func_09C378() == 9) {
        for (i = 0; i < D_00148C2C->offerCount; i++) {
            int id = D_00148C2C->offers[i];

            if (id == 17 || id == 18 || id == 20 || id == 22)
                continue;
            if (func_01F2E8(id) && !func_01F230(id, -1) && D_0015811B) {
                func_0B8AF8(D_002441E0, func_01E9D8(id, -1)->name, 0, func_01E9D8(id, -1)->price, 0, id, 0);
                D_00158118 = 1;
                if (func_01E9D8(id, -1)->price <= D_00148C2C->bolts)
                    D_0015811A = 1;
            }
        }
        for (i = 2; i < 15; i++) {
            Record *record = func_01E990(i, -1);
            Info *info = func_01E9D8(i, -1);

            if (record->state == 3 && func_022148()) {
                func_0B8AF8(D_002441E0, info->name, 0, info->price, 0, i, 2);
                D_00158118 = 1;
                if (info->price <= D_00148C2C->bolts)
                    D_0015811A = 1;
            }
        }
    }
    for (i = 0; i < 25; i++) {
        if (func_01F230(i, -1) && !func_01F258(i, -1) && func_01F370(i)) {
            Record *record = func_01E990(i, -1);
            Info *info = func_01E9D8(i, -1);

            if (record != 0 && info != 0 && !(func_09C378() == 18 && i == 7) && record->ammo != info->ammoMax) {
                unsigned int need = info->ammoMax - record->ammo;
                float price = info->ammoPrice;
                unsigned int count;

                if (func_09C378() == 18)
                    price *= 5.0f;
                count = Min(need, func_13FF70(D_00148C2C->bolts / price));
                func_0B8AF8(D_002441E0, info->name, 12, func_13FF70(price), info->ammoPack, i, 1);
                D_00158118 = 1;
                if (count != 0)
                    D_0015811A = 1;
            }
        }
    }
    func_0B8BC0(D_002441E0);
    func_08EFD0(0x2BE, &first, 0.0f);
    func_08EFD0(0x2BF, &last, 0.0f);
    func_0B88C0(D_002441E0, &first, &last);
    func_08EFD0(0x2C0, &first, 0.0f);
    func_0B8938(D_002441E0, &first);
    func_0B8960(D_002441E0, 10);
    func_0B8980(D_002441E0, (8.0f * STEP));
}
