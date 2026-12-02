/* USA LEVEL_01.REL:0x0D0838. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1420 bytes against 1432.
 * First differing word at +0x14 in the linked body.
 * Reopen when the offer-kind selection and the corresponding module-local data
 * and call bindings are reviewed.
 */
typedef struct {
    unsigned char bytes[0x3c];
    int kind;
    unsigned int level;
} InventoryEntry;

typedef struct {
    unsigned char pad00[0x18];
    int label;
    unsigned int price;
    unsigned char pad20[0x14];
    unsigned int upgrade_price;
    unsigned int max_level;
    int upgrade_kind;
} Offer;

typedef struct {
    float f[4];
} Vec16;

typedef struct {
    char pad000[0x2c];
    Vec16 a;
    Vec16 b;
} Block;

typedef struct {
    float x, y, z, w;
} Vec4;

struct Ctx;
struct Rec;

typedef struct {
    unsigned char pad00[0x80];
    int unlocked[25];
    unsigned int unlocked_count;
    unsigned char padE8[0x1c68 - 0xe8];
    unsigned int currency;
} SaveState;

extern struct Ctx D_0032C9A0;
extern unsigned char D_002035A8[];
extern unsigned char D_00203498, D_0020349A, D_0020349B;
extern SaveState *D_001F3FAC;

extern int func_0D8420(int *, unsigned int);
extern int func_024EC8(int, int);
extern int func_024EF0(int, int);
extern int func_024628(int, int);
extern char *func_024670(unsigned int, int);
extern int func_0BBD30(void);
extern unsigned int func_1EB278(float);
extern int func_0D84B8(struct Ctx *, int, int, int, int, int, int);
extern int func_024F80(unsigned int);
extern int func_028290(void);
extern int func_025008(unsigned int);
extern int func_0D8580(void *);
extern int func_0AE708(int, void *, float);
extern void func_0D8280(Block *, Vec16 *, Vec16 *);
extern void func_0D82F8(unsigned char *, Vec4 *);
extern void func_0D8320(struct Rec *, int);
extern void func_0D8340(float *, float);

void func_0D0838(void)
{
    unsigned int total = 0;
    unsigned int i;
    unsigned int missing;
    unsigned int cost;
    unsigned int affordable;
    int id;
    InventoryEntry *owned;
    Offer *offer;
    float upgrade_price;
    union {
        Vec16 bounds;
        Vec4 vector;
    } layout;
    Vec16 alternate;

    func_0D8420((int *)&D_0032C9A0, (unsigned int)D_002035A8);
    D_00203498 = 0;
    D_0020349A = 0;

    for (i = 0; i < 25; i++) {
        if (!func_024EC8(i, -1) || func_024EF0(i, -1) || !i)
            continue;
        owned = (InventoryEntry *)func_024628(i, -1);
        offer = (Offer *)func_024670(i, -1);
        if (!owned || !offer || owned->level == offer->max_level)
            continue;
        if (func_0BBD30() == 0x12 && i == 7)
            continue;
        cost = offer->upgrade_price;
        missing = 0;
        if (owned->level < offer->max_level)
            missing = offer->max_level - owned->level;
        if (func_0BBD30() == 0x12)
            cost = func_1EB278((float)cost * 5.0f);
        total += missing * cost;
    }
    if (total != 0) {
        func_0D84B8(&D_0032C9A0, 13, 12, total, 1, 0, 1);
        D_00203498 = 1;
        if (total <= D_001F3FAC->currency)
            D_0020349A = 1;
    }

    if (func_0BBD30() == 9) {
        for (i = 0; i < D_001F3FAC->unlocked_count; i++) {
            id = D_001F3FAC->unlocked[i];
            if ((unsigned int)id - 0x11 <= 1 || id == 0x14 || id == 0x16)
                continue;
            if (!func_024F80(id) || func_024EC8(id, -1) || !D_0020349B)
                continue;
            offer = (Offer *)func_024670(id, -1);
            cost = ((Offer *)func_024670(id, -1))->price;
            func_0D84B8(&D_0032C9A0, offer->label, 0, cost, 0, id, 0);
            D_00203498 = 1;
            offer = (Offer *)func_024670(id, -1);
            if (offer->price <= D_001F3FAC->currency)
                D_0020349A = 1;
        }

        for (i = 2; i < 15; i++) {
            owned = (InventoryEntry *)func_024628(i, -1);
            offer = (Offer *)func_024670(i, -1);
            if (owned->kind == 3 && func_028290()) {
                func_0D84B8(&D_0032C9A0, offer->label, 0, offer->price, 0, i, 2);
                D_00203498 = 1;
                if (offer->price <= D_001F3FAC->currency)
                    D_0020349A = 1;
            }
        }
    }

    for (i = 0; i < 25; i++) {
        if (!func_024EC8(i, -1) || func_024EF0(i, -1) || !func_025008(i))
            continue;
        owned = (InventoryEntry *)func_024628(i, -1);
        offer = (Offer *)func_024670(i, -1);
        if (!owned || !offer)
            continue;
        if (func_0BBD30() == 0x12 && i == 7)
            continue;
        if (owned->level != offer->max_level) {
            missing = offer->max_level - owned->level;
            upgrade_price = (float)offer->upgrade_price;
            if (func_0BBD30() == 0x12)
                upgrade_price *= 5.0f;
            affordable = func_1EB278((float)D_001F3FAC->currency / upgrade_price);
            if (missing < affordable)
                affordable = missing;
            cost = func_1EB278(upgrade_price);
            func_0D84B8(&D_0032C9A0, offer->label, 12, cost, offer->upgrade_kind, i, 1);
            D_00203498 = 1;
            if (affordable)
                D_0020349A = 1;
        }
    }

    func_0D8580(&D_0032C9A0);
    func_0AE708(0x2be, &layout.bounds, 0.0f);
    func_0AE708(0x2bf, &alternate, 0.0f);
    func_0D8280((Block *)&D_0032C9A0, &layout.bounds, &alternate);
    func_0AE708(0x2c0, &layout.vector, 0.0f);
    func_0D82F8((unsigned char *)&D_0032C9A0, &layout.vector);
    func_0D8320((struct Rec *)&D_0032C9A0, 10);
    func_0D8340((float *)&D_0032C9A0, 8.0f);
}
