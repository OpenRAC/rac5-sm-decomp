/* RAC5 role
 * Symbol: func_022838
 * Name: AddGadgetPoints
 * Kind: descriptive
 * Subsystem: Gadgets / Upgrades
 * Confidence: medium
 * Behavior: Returns 0 when the gadget record cannot advance. Otherwise adds
 *   the given amount to the points field of the record; when the record is not
 *   a weapon at upgrade level 4 or more, the amount is first multiplied by a
 *   scale of at least 1 and capped at a third of the limit of the current
 *   level. When the total passes the limit, subtracts it, runs the upgrade
 *   call and returns 1.
 * Evidence: func_0226C8 returns the 0x58-byte gadget record, func_022770 its
 *   stat block, func_0227C8 checks that the next level exists and func_022560
 *   raises the level. The meaning of the record field at 0x48 and of
 *   D_001ED970 is not settled.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x022838; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x022838 */
typedef struct Rec {
    char pad_00[0x3C];
    int level;
    char pad_40[4];
    unsigned int points;
    int bonus;
} Rec;

typedef struct Stats {
    char pad_00[0x20];
    unsigned int limit;
} Stats;

extern int D_001ED970;

extern long long func_0227C8(int mode, int field);
extern int func_0226C8(int slot, int bank);
extern int func_023320(int slot, int bank);
extern void *func_022770(int slot, int entry, int table);
extern int func_022600(int slot, int step);
extern int func_025FC0(void);
extern int func_1BE6B8(float value);
extern void func_022560(int slot, int bank);

static __inline__ int *MaxRef(int *a, int *b)
{
    return *a > *b ? a : b;
}

static __inline__ int BaseLevel(void)
{
    if (func_025FC0() != 0)
        return D_001ED970 + 10;
    return D_001ED970;
}

static __inline__ int PointScale(Rec *rec)
{
    int base;
    int diff;
    int one;

    base = BaseLevel();
    if (rec->bonus != 0) {
        diff = base - rec->bonus - rec->level;
        one = 1;
        return *MaxRef(&diff, &one);
    }
    return 1;
}

int func_022838(int slot, unsigned int amount, int bank)
{
    Rec *rec;
    unsigned int limit;
    unsigned int scaled;
    unsigned int cap;

    if (func_0227C8(slot, bank) == 0)
        return 0;
    rec = (Rec *)func_0226C8(slot, bank);
    limit = ((Stats *)func_022770(slot, func_023320(slot, bank), -1))->limit;
    if (func_022600(slot, -1) == 0) {
        scaled = amount * PointScale(rec);
        amount = scaled;
        cap = func_1BE6B8((float)limit * 0.33333298563957214f);
        if (cap < scaled)
            amount = cap;
    }
    rec->points += amount;
    if (limit < rec->points) {
        rec->points -= limit;
        func_022560(slot, bank);
        return 1;
    }
    return 0;
}
